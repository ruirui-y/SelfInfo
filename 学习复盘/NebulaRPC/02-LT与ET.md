# LT 和 ET 为什么会在下一次 epoll_wait 表现不同？

2026-12-16 · [学习索引](../00-学习索引.md) · [上一讲：从 Socket 到业务回调](01-epoll通知链路.md)

> LT 会把已经通知过的监听项重新放回就绪链表，给下一次 epoll_wait 留下重新检查的机会。ET 不主动留下这个重新检查的机会，因此应用程序需要自己负责充分处理当前的就绪状态。

**先记时间顺序。** 内核交付事件时就决定是否挂回。等 `epoll_wait()` 返回，应用才开始读 Socket。内核做决定时，根本不知道应用这次会读多少。

## 为什么已经在链表里，还要重新挂回去？

如果把 `epoll_wait()` 想成“把整个就绪链表复制给用户”，就会觉得原来的节点一直还在，挂回去是多余的。漏掉的一步是**内核把这一批候选项转到临时链表，逐个摘下、复查，再交付事件**。

| 位置 | 里面放什么 | 谁来处理 |
|---|---|---|
| Socket 接收缓冲区 | 网络字节 | 应用用 `recv`、`read` 或 `readv` 读取 |
| 就绪链表 `rdllist` | 需要检查的监听项 | 内核收集候选项 |
| 临时链表 `txlist` | 本轮要扫描的那批监听项 | 内核逐个摘下并检查 |
| 用户数组 `events[]` | 实际就绪的事件标志和注册时附带的值 | NebulaRPC 从中取回 `Channel*` |

这里沿用课堂假设，连接编号和数据量都用于推演。假定连接正常，只关注普通读事件，不用 `EPOLLONESHOT`，扫描期间没有并发新通知。

```text
Socket 888 有数据 → ep_poll_callback 找到对应 epitem
                  → 记入 rdllist，有等待线程时唤醒它

                         rdllist                txlist
扫描前                   [888] → [666] → [555]   空
ep_start_scan 转走本批    空                     [888] → [666] → [555]
摘下 888 开始检查         空                     [666] → [555]
          │
          ▼
   888 现在还可读吗？
          ├─ 否 → 跳过它，用户数组里没有这次读事件
          └─ 是 → 向用户数组写入 EPOLLIN 和注册时附带的值
                         │
               ┌─────────┴─────────┐
               ▼                   ▼
           普通 LT                 ET
        888 回到 rdllist      本次交付不主动挂回
               └─────────┬─────────┘
                         ▼
           继续本批扫描，收尾后返回用户态
                         ▼
                应用这时才读 Socket
```

转走这一批后，原链表暂时为空，监听关系始终在红黑树里。临时链表让内核可以在扫描期间接收新的通知，避免一直持有就绪链表的自旋锁。收尾时还要合并扫描期间到来的通知和本批没来得及处理的项。

**为什么还要复查？** 入队到交付之间，数据可能已经被其他读者取走。就绪链表只记录谁值得检查，最终能返回什么事件取决于检查时的状态。

## 同样剩下 6 KB，下一次等待为什么不一样？

```text
                 Socket 收到 10 KB
                         │
              取出 888，复查后交付事件
                 ┌───────┴────────┐
                 ▼                ▼
          LT 水平触发          ET 边缘触发
          挂回 [888]           不主动挂回
                 │                │
          返回后读 4 KB        返回后读 4 KB
                 │                │
          剩 6 KB              剩 6 KB
          候选项 [888]         候选项为空
                 │                │
          下次检查仍可读        没有新通知时
          再次报告 EPOLLIN     可能阻塞等待
```

**换成一次读完 10 KB 呢？** LT 下，888 可能仍在链表里。下一次检查时发现已经读空，就不再报告这次可读事件，也不因它再次挂回。这样就解释了为什么“链表里有 888”和“下次一定能读到数据”是两回事。

**ET 剩下 6 KB，又到 2 KB 呢？** 新数据可能再触发通知，即使旧数据还在。多个通知也可能合并。对端如果正在等响应，就可能一直没有下一批数据。因此常用非阻塞读持续处理到 `EAGAIN`，表明眼下已经没有更多数据可读。

**线程正在忙，没人睡在 epoll_wait 里呢？** 内核仍能记录就绪项。下一次等待可以直接检查它。记录谁有事和唤醒谁是两个独立动作。

## NebulaRPC 在哪里选择 LT？

触发模式跟着这条 epoll 注册关系走。Linux 默认使用 LT（Level Triggered），显式加入 `EPOLLET` 才开启 ET（Edge Triggered）。项目的 TCP 读路径没有加这个标志。

```text
TcpConnection 建立连接 → Channel::EnableReading()
  → events_ 加入 EPOLLIN | EPOLLPRI | EPOLLRDHUP
  → EPollPoller::Update 将 Channel 的事件掩码交给 epoll_ctl
  → 同时通过 event.data.ptr 保存 Channel 指针值
  → epoll_wait 返回后，FillActiveChannels 取回指针并设置实际就绪事件
  → EventLoop 分发 → HandleRead → Buffer::ReadFd → readv
```

沿这条路径看 [tcp_connection.cpp:189](../../../../NebulaRPC/nebula/net/tcp_connection.cpp#L189)、[channel.cpp:10–11](../../../../NebulaRPC/nebula/net/channel.cpp#L10-L11)、[channel.cpp:72–75](../../../../NebulaRPC/nebula/net/channel.cpp#L72-L75) 和 [epoll_poller.cpp:90–106](../../../../NebulaRPC/nebula/net/epoll_poller.cpp#L90-L106)。实际读取见 [tcp_connection.cpp:211–220](../../../../NebulaRPC/nebula/net/tcp_connection.cpp#L211-L220) 和 [buffer.h:147](../../../../NebulaRPC/nebula/net/buffer.h#L147)。当初选择 LT 的动机和性能对照没有记录。

内核图采用 Linux 的简化实现路径。对照 [epoll(7)](https://man7.org/linux/man-pages/man7/epoll.7.html) 和 [Linux eventpoll.c](https://github.com/torvalds/linux/blob/master/fs/eventpoll.c) 中的 `ep_poll_callback`、`ep_start_scan`、`ep_send_events`、`ep_done_scan`。临时链表是实现细节，应用依赖的是 LT/ET 的接口语义。

## 闭卷自测

画出 888 从就绪链表进入临时链表、被摘下、复查、交付的过程。在图上标出应用第一次读数据的位置，再解释为什么 LT 下已经读空的连接还能暂时留在就绪链表里。
