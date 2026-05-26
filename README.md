# 于京京

男 | 年龄：23岁 | 19232090422 | 3265868153@qq.com

1年工作经验 | 求职意向：C/C++ | 期望薪资：12-15K | 期望城市：广州

## 教育背景

广东工业大学 | 人工智能 | 硕士 | 2024 - 2027

巢湖学院 | 应用化学 | 本科 | 2020 - 2024

## 个人优势

**1. C++ 与 Qt 全栈开发能力**

精通 C++11/14/17 核心特性，熟练运用 RAII 机制与智能指针进行资源生命周期管理。具备基于 Qt 框架的前后端全栈开发经验：前端能运用 `.ui` 文件管理布局、QSS 样式表集中管理全部视觉特效（圆角、渐变、阴影、动画均由 QSS 实现，不依赖图片资源）、`.cpp` 专注交互逻辑，实现 UI 与业务 100% 分离；后端能基于 Qt 信号槽机制与多线程架构构建高并发服务端。对 Qt 事件循环有深入理解，能清晰判断每个函数在哪个线程的事件循环中执行，擅长利用 `QueuedConnection` 实现跨线程异步通信，避免不必要的锁竞争。

**2. 业务场景驱动的服务端架构能力**

具备跳出 CRUD 的独立系统架构能力，熟悉面向服务（SOA）的架构设计。实战经验涵盖：自研微服务后端框架搭建（从 socket 层向上构建轻量 RPC）、全局事件分发器设计（IO 线程与业务线程彻底解耦）、支付中台对接闭环开发、数据库连接池与线程池异步查询方案设计。能根据具体业务场景（影院管理、设备互联、打卡系统等）灵活设计技术方案，注重实用与可维护性，不堆砌花哨技术。

**3. 多线程与并发编程**

熟练使用线程池处理文件上传/下载、数据库异步查询、串口通信等耗时任务，确保 IO 线程与业务线程严格分离。掌握 `eventfd` 无锁跨线程唤醒、`std::shared_ptr` / `weak_ptr` 配合管理网络连接生命周期等技巧。所有涉及 MySQL 的场景均采用异步查询方案：通过线程池实现 SQL 操作异步化，每个工作线程持有独立的数据库连接，配合 ConnectionPool 管理连接复用。

**4. 持续技术沉淀**

热爱开源分享与底层源码剖析，在 GitHub 上维护 5 个独立项目，涵盖高性能网络库、微服务后端、Qt 客户端、AI 集成、软硬协同等多个方向。通过个人技术博客定期输出 C++/Qt 实战经验与问题排查记录。

## 专业技能

### 编程语言与框架

- 熟练掌握 C++11/14/17，深刻理解面向对象编程、RAII 资源管理、智能指针生命周期控制，具备利用 `weak_ptr` 阻断跨线程循环引用的实战经验
- 熟悉 **Qt 5/6** 框架，精通信号槽机制、事件循环底层原理、QSS 样式表集中管理、自定义 Widget 与 QPainter 图形绘制
- 熟悉 **Protocol Buffers** 序列化协议，能独立编写 `.proto` 文件并生成 C++ 代码，具备自定义应用层二进制协议的定制经验
- 熟悉 **CMake** 构建系统与 **GDB** 调试，具备 Linux 环境下 C++ 项目的开发与部署经验

### 网络编程与服务端开发

- 深入理解 TCP/UDP 协议栈底层运行逻辑，掌握 Epoll 边缘触发机制（ET），能处理网络编程中的粘包/半包问题
- 掌握 Reactor 模式，具备从零手写多线程网络引擎的能力，已通过 MyMuduo 项目完整落地 One Loop Per Thread 模型
- 具备微服务后端开发经验：服务拆分、自研 RPC 通信框架设计、全局 MsgDispatcher 事件分发、连接生命周期管理

### 数据库

- 熟悉 MySQL，掌握多表关联查询与事务处理，具备数据库连接池设计与异步查询实践经验
- 了解 SQLite 本地持久化方案

### AI 集成

- 了解 ONNX Runtime C++ API，具备将 AI 模型（PyTorch → ONNX → 本地推理）集成进传统桌面软件的全流程经验

## 项目经验

### RailCineControl —— 轨道影院中控系统

**GitHub**：https://github.com/ruirui-y/RailCineControl.git

**项目描述**：全栈式影院终端控制与数字资产管理系统，包含 Qt 桌面客户端与 SOA 微服务后端。系统支持影片资源下发、局域网游戏串流分发、用户数字钱包管理、微信扫码支付中台对接以及播放行为数据埋点。

**技术栈**：C++17, Qt 5.14+, Protobuf, MySQL, 微信支付 API

**个人贡献**：

- 完成客户端与服务端的全栈开发。客户端采用多线程架构，UI 与逻辑严格分离——`.ui` 文件管理界面布局，QSS 样式表（`stylesheet.qss`）集中管理全部视觉特效（按钮渐变、卡片圆角、悬停动画等），`.cpp` 仅保留交互逻辑与信号槽连接
- 封装 `CinemaTableWidget`、`CinemaPayDialog`、`TitleBar`、`CinemaMessageBox`、`StateWidget`、`TipWidget` 等多个 Qt 自定义组件，支持中英文国际化切换（`.ts/.qm`）
- 将服务端从单体架构重构为八大独立 Service（Auth、FileTransfer、MovieResource、PlayRecord、Wallet、Payment、OrderManagement、GameResource）+ 全局 MsgDispatcher 的 SOA 模式
- TcpServer 仅管理 ClientSession 的连接生命周期（创建、心跳检测、断线清理），不直接处理任何业务逻辑；MsgDispatcher 单例根据消息 ID 将请求跨线程投递至对应 Service，实现网络 IO 线程与业务处理线程彻底解耦
- 设计数据库异步查询方案：通过 ThreadPool + WorkerThread 实现 SQL 操作异步化，每个 Worker 线程持有独立数据库连接，ConnectionPool 管理连接复用与限流保护
- 完成微信支付闭环开发：HttpServerMgr 监听 Webhook 回调作为快速通道，MidPlatformManager 主动轮询交易流水作为兜底，PaymentService 统一消化两路结果，通过 ConnectionPool 保障钱包扣款、流水生成、订单更新的跨表事务一致性

### MyMuduo —— 高性能 C++17 网络库

**GitHub**：https://github.com/ruirui-y/MyMuduo.git

**项目描述**：基于 Reactor 模式的现代 C++ 高性能网络库，参考 muduo 核心思想，采用 C++17 重构，完全剔除 Boost 依赖，仅使用 C++ 标准库实现。已部署于影院管理系统生产环境。

**技术栈**：C++17, epoll, Reactor, 事件循环, 智能指针, 四级异步日志

**个人贡献**：

- 实现 One Loop Per Thread 模型：MainReactor 通过 Acceptor 监听端口接收新连接，SubReactor 线程池通过 Round-Robin 策略分派处理已建立连接的 I/O 事件，利用 `eventfd` 实现跨线程异步唤醒，避免忙等待
- 使用 `shared_ptr` / `weak_ptr` 管理网络连接对象的生命周期：TcpConnection 通过 `enable_shared_from_this` 延长自身生命周期以确保回调执行期间对象存活，定时器回调中使用 `weak_ptr.lock()` 检查连接对象是否存活，避免操作已释放的悬垂指针
- 实现自适应 Buffer 设计：头部预留 8 字节 Prepend 区，便于在消息前添加长度头等信息而无需内存搬移；利用 `readv` 分散读将数据同时读入 Buffer 的 writable 区域与栈上临时缓冲区，减少系统调用次数
- 构建四级异步日志系统：前端多块 FixedBuffer 构成环形缓冲池，业务线程无锁写入当前 Buffer；后端专用落盘线程负责将满 Buffer 交换并写入磁盘，双缓冲机制确保磁盘 I/O 延迟不影响业务线程
- 这是迈向 Linux 服务端开发的第一个项目，通过从 `socket()` → `bind()` → `listen()` → `epoll_create()` 逐行复刻，加深了对 epoll 事件循环、智能指针生命周期、Reactor 模式等基础技术的理解

### OmniBox —— 跨平台设备互联与文件管理系统

**GitHub**：https://github.com/ruirui-y/OmniBox.git

**项目描述**：基于 C++ Qt 客户端与自研微服务后端的跨平台设备互联工具。客户端负责交互呈现，服务端通过自研 RPC 框架解耦为多个独立服务，实现设备自动发现、用户认证、文件元数据管理与高速传输。

**技术栈**：Qt 6, C++17, Protobuf, 自研 RPC, MySQL

**个人贡献**：

- 设计并实现全自研 RPC 框架（rpc_core），支持 TCP/HTTP 双通道异步 RPC 调用，从 socket 层开始构建，完全不依赖任何第三方网络库（无 libevent、无 gRPC），配合连接池与 Protobuf 序列化，专为 OmniBox 的场景深度定制
- 服务端采用 Client/Microservices 架构，将业务拆分为 gateway、login、meta、transfer 四个独立服务：gateway 作为统一 HTTP/TCP 入口进行流量路由与转发，login 负责用户认证与心跳保活，meta 管理文件元数据与目录浏览，transfer 处理文件上传/下载的实际数据传输
- 各服务通过自研 RPC 进行内部通信，服务间无强依赖，可独立开发、测试与部署
- 客户端基于 Qt 6 构建，ControHub 作为核心调度层统一管理各模块状态；TCPMgr 封装长连接管理与 Protobuf 数据交换（处理粘包/拆包），UdpManager 基于 UDP 广播实现局域网内 OmniBox 节点的零配置自动发现
- 数据库使用 MySQL 存储用户信息与文件元数据，同样采用线程池异步查询方案避免阻塞

### DailyCheckIn —— 极客敏捷人生管理系统

**GitHub**：https://github.com/ruirui-y/DailyCheckIn.git

**项目描述**：面向开发者的全生命周期管理体系，集成 AI 导师决策中枢、技能树拓扑图、任务追踪状态机与薪资曲线模拟器，基于 C++/Qt 构建的本地"个人操作系统"。

**技术栈**：C++17, Qt 6.x, ONNX Runtime, MySQL

**个人贡献**：

- 集成 ONNX Runtime 本地推理引擎，完成 PyTorch → ONNX → C++ API 加载的完整流程；AI 导师模块根据用户输入的情绪水位参数与昨日评分反馈，动态生成非确定性任务推荐列表
- 基于 QGraphicsView 自绘技能树拓扑图，实现自定义 GraphicsItem——技能节点 SkillNodeItem（含进度环、点亮状态、悬浮 Tooltip）与带权重的连接线 SkillEdgeItem（线条粗细反映掌握深度）；配合 QPainter 绘制的五维竞争力雷达图，从后端/算法/底层/软硬协同/架构五个维度实时评估开发者能力分布
- 设计轻量级任务状态机，支持待办 → 进行中 → 已完成/已归档的原子级切换；内置"技术债提醒"机制——当任务在队列中积压超过设定阈值时，系统发出温和提示
- 实现薪资曲线模拟器，基于用户每日打卡数据与成长速率指数，将抽象进步转化为可视化财务趋势曲线
- 数据库使用 MySQL 进行持久化存储，采用线程池异步查询方案，避免数据库操作阻塞 UI 线程

### SNK —— 综合性游戏自动化与硬件控制系统

**GitHub**：https://github.com/ruirui-y/SNK.git

**项目描述**：面向街机/格斗游戏的综合性自动化与硬件控制系统，覆盖串口通信、屏幕截取与 OCR 识别、待机动画播放、软件加密保护等全套方案。入行首个 Qt 项目。

**技术栈**：C++, Qt 5, 串口通信（Modbus-RTU）, ViKey 加密

**个人贡献**：

- 搭建完整 Qt 桌面应用框架，包含投币管理（toubiWidget）、账单统计（zhangdanWidget）、调试控制（tiaoshiWidget）、多媒体展示（VideoWidget 播放待机动画）等多个业务界面
- 实现串口通信底层驱动：SerialPort 类配合 SerialThread 在独立线程中处理投币器、实体按键等外设的高频 I/O 通信，避免阻塞 UI 主线程
- 集成 GlobaScreenShot 屏幕截取与 TextRecognition OCR 文字识别模块，实现游戏状态自动监测——截取游戏画面后通过 OCR 识别当前界面状态（选人界面、对战结算），触发相应的自动化逻辑
- 设计按键信号模拟系统：KeyPress 负责按键映射与发送，SignalSend / SignalRelay 负责底层信号中继下发，支持 DllKof.dll 等外部动态库实现特定游戏的定制化逻辑注入与进程切换（SwitchGame）
- 集成 ViKey 商用加密狗，保护核心商业逻辑
- 通过优化截屏算法（减少不必要的全屏捕获）与线程池任务分发，成功降低街机设备的硬件门槛；项目中 SignalSend / SignalRelay 信号中继机制的设计，为后续项目中 MsgDispatcher 事件分发器的构思积累了实践经验

## 自我评价

- 1 年 C++ 后端开发经验，独立负责从架构设计到落地部署的完整项目周期
- 深度参与 5 个开源项目，涵盖高性能网络库、微服务后端、Qt 客户端、AI 集成、软硬协同等多个方向
- 业务场景覆盖影院管理、设备互联、游戏自动化、打卡系统等，具备快速理解业务需求并转化为技术方案的能力
- 热爱底层源码剖析与技术博客分享，持续积累技术深度