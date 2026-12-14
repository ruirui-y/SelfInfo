# 01 · NebulaRPC —— Linux C++20 网络与 RPC 底座

> 写给 AI 读：这一页是"面试时怎么讲这个项目"的全部底账。凡是有数字的地方都标了口径，凡是没测过的都写"未测"。
> 更新：2026-12-14　仓库：`H:\YJJ\NebulaRPC`（git，**135 次提交**，最后提交 2026-12-12）

## 一、一句话定位

从 socket 手写到业务协程的完整异步底座：epoll Reactor + 四级时间轮 + C++20 协程 + protobuf RPC，**13 轮性能优化留下火焰图与 CSV 原始数据**（1,071,660 → 2,476,400 qps）。

## 二、规模与技术栈

| 项 | 值 |
|---|---|
| 语言/标准 | C++20（Linux only，`CMakeLists.txt:3`） |
| core 规模 | 约 8.3k 行：net 4166 / rpc 3648 / coro 434 / base 36 |
| 依赖 | protobuf、spdlog、fmt、libpq（`nebula/db`，PG 异步层）、Threads |
| 构建 | CMake presets（linux-debug / linux-release）；`scripts/build_ubuntu.sh` 一键装依赖+编译 |
| 测试 | 12 项 CTest 登记（VM 上 9/12 通过，3 项老用例已知失败：timeout / cancel / coroutine） |
| 示例 | `examples/rpc_echo/`：echo 服务端/客户端（回调版 + 协程版）+ **固定在途压测端** |

## 三、关键实现（都能指到文件）

| 机制 | 文件 | 讲什么 |
|---|---|---|
| 一线程一事件循环 | `nebula/net/event_loop.cpp`（:36 / :118 / :147） | 构造时绑线程；同线程 `RunInLoop` 直接执行，跨线程入队 + eventfd 唤醒（**队列本身仍有 mutex，不能说"整个框架无锁"**） |
| epoll 分发 | `nebula/net/epoll_poller.cpp:29` | LT/ET、事件表管理 |
| 收发与缓冲 | `nebula/net/tcp_connection.cpp`（:198 读写、:274/:297 追加与发送） | 输入/输出缓冲、部分写续传（EPOLLOUT） |
| 三档水位（背压） | `tcp_connection.h` + `.cpp:209/:282` | 软水位（只通知一次）、硬上限（越线丢弃+断连）、输入残留上限（越线断连）——2026-12-11 已改名并加日志 |
| 四级时间轮 | `nebula/net/timer_queue.cpp`（:399 / :413 / :481） | 1/10/100/1000ms 四层，节点记前后下标可直接取消；超 10 秒用轮数继续等 |
| 协程内核 | `nebula/coro/task.h`（434 行，协程层唯一文件） | 三种 Task 形态、`TaskAwaiter` 对称转移、`DetachedTask` 两个 `suspend_never`、frame 生命周期 |
| RPC 客户端 | `nebula/rpc/rpc_channel.cpp`（:113 / :241 / :588 / :830 / :862） | 在途调用管理、request_id/trace_id、**完成权最多一次仲裁**、批量 Flush 排在协程恢复之后 |
| RPC 服务端 | `nebula/rpc/rpc_server.cpp`（:256 / :282 / :392） | 方法分发、长度帧解析、先把请求解析成拥有数据的 Message 再进协程（避免悬空 view） |
| 编解码 | `nebula/rpc/rpc_codec.cpp`（:58 / :105 / :125） | 先算最终长度、protobuf 直接序列化到最终 frame；解码用 `string_view` 引用 Buffer |
| 超时/取消 | `nebula/rpc/rpc_call.cpp:11`、`rpc_awaiter.h:38` | 状态原子切换一次；迟到响应找不到 PendingCall 就丢弃 |
| **PG 异步层** | `nebula/db/{db_connection,db_awaiter,db_executor}.h/.cpp` | libpq 非阻塞 + `PQconsumeInput/PQisBusy`；`Submit()` 会先跳回连接所属 loop（线程安全）；MiniWorld 的 mini_nebula 直接以库方式链接（`add_subdirectory`） |

## 四、实测数据（带口径，别混用）

### 4.1 13 轮优化（`notes/12_性能优化实录.md`，数字来自 `perf-profiles/*/client.csv` 的 success_qps）

| 口径 | 值 |
|---|---|
| 回调基线（`window512_callback_client_old_server_20261022_141230`） | 1,071,660 qps |
| 最终（`timing_wheel_20261028_110434`） | 2,476,400 qps（+131%） |
| 典型场景 | 单机 loopback、4 连接、每连接 window 512（总在途 2048）、128B payload |
| 单次最长记录 | 6000 万请求、26.3 秒、228 万 qps、P99 1.45ms、各失败项 0（`perf-profiles/timing_wheel_window512_20261028_111418/`） |

四类主要优化（每轮"动了什么 → 火焰图指向哪 → 前后数字 → 为什么"都在这篇里）：
1. 降线程数 → 减少 epoll/schedule 上下文切换
2. 批量 Flush → 降 `send` 系统调用频率（由 RPC 层决定批边界）
3. 协程替代回调 → 减少 allocator 压力（协程 vs 回调：吞吐 +8.26%、Client CPU/RPC −10.51%、P99 −10.43%、P999 −14.72%）
4. Timer Lazy Cancel → 消除高频 `timerfd_settime`（取消队首才重设 timerfd）

### 4.2 协程机制（`notes/13_协程机制复盘.md`）

关键行号：`task.h:19`（`TaskPromiseBase::initial_suspend` = `suspend_always`，Task 惰性）、`:96-112`（TaskAwaiter 对称转移）、`:403-436`（DetachedTask：两个 `suspend_never`、**没有 `operator co_await`**、`unhandled_exception` = `std::terminate()`）。

### 4.3 未测 / 不能说的

- 未测：大 payload、多机压测、真实业务负载、heaptrack、完整 sanitizer 回归
- bRPC 对照只到火焰图与同口径 CSV（`perf-profiles/brpc/`），**不能说"优于 bRPC"**
- 单机 loopback 数据不能当"生产吞吐"讲
- 没有 TLS/鉴权、没有服务发现/负载均衡；"恰好一次"只到客户端完成权仲裁（协议里没有 CANCEL 与 deadline 字段）

## 五、文档索引

| 位置 | 内容 |
|---|---|
| `notes/12_性能优化实录.md` | 13 轮优化时间线（**面试主材料**） |
| `notes/13_协程机制复盘.md` | 协程内核与 frame 生命周期 |
| `notes/00_Roadmap.md` | 工程路线与阶段记录 |
| `notes/04_Timeout_Exactly_Once.md`、`06_...实现细节.md` | 超时/取消"最多一次" |
| `notes/08_Backpressure_资源上限.md` | 三档水位与资源上限 |
| `drawio/` | 9 个图册：协程、性能的本质、TCP 连接、brpc 对照、流程梳理等 |
| `perf-profiles/` | 原始材料：perf 报告、火焰图 svg、client.csv、environment.txt |

## 六、被 MiniWorld 复用的方式（讲"库化"时用）

`MiniWorld/mini_nebula/CMakeLists.txt` 用 `add_subdirectory(${NEBULA_RPC_DIR})` 把 NebulaRPC 当库链进来，只编 `nebula_net` / `nebula_db` 两个目标；云上 25 秒编完，产物 `libnebula_net.a`、`libnebula_db.a`。
