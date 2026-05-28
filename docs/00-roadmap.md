# FreeRTOS 学习路线

## Phase 0: 环境和工程认知

- 熟悉 `MIMXRT1052DVL5B`、Cortex-M7、NVIC、SysTick、DTCM/OCRAM/Flash。
- 从 MCUXpresso SDK 跑通一个裸机 UART 示例。
- 从官方 SDK 跑通一个 FreeRTOS hello/task 示例。
- 明确启动文件、链接脚本、clock/pinmux、heap 区域来自哪里。

输出物：

- 能下载和调试固件。
- 能在串口看到日志。
- 能解释工程从 Reset_Handler 到 `main()` 的路径。

## Phase 1: FreeRTOS 内核机制

- Task Control Block 和任务状态。
- 优先级调度、时间片、阻塞与唤醒。
- Tick interrupt、PendSV、SVC 在 Cortex-M 上的分工。
- 临界区、关中断粒度、FromISR API。
- heap_4/heap_5 内存模型。

输出物：

- `docs/01-kernel-mechanisms.md` 的笔记持续补齐。
- 用两个不同优先级任务验证抢占。

## Phase 2: 常用 RTOS 对象

- Task: 周期任务、事件驱动任务、任务通知。
- Queue: ISR 到 Task、Task 到 Task。
- Semaphore: Binary/Counting 信号量。
- Mutex: 互斥和优先级继承。
- Timer: 软件定时器回调约束。
- EventGroup: 多事件同步、状态位管理。

输出物：

- `firmware/app/rtos_objects_demo.c` 中每种对象都有可运行示例。

## Phase 3: UART ISR + Parser Task

- UART RX IRQ 只负责搬运字节和投递。
- Parser Task 负责帧同步、长度、校验、超时。
- 溢出和错误路径必须可观测。
- 后续可替换为 DMA + IDLE IRQ + StreamBuffer。

输出物：

- `firmware/app/uart_rx_service.c`
- `firmware/app/parser_task.c`

## Phase 4: 可复用模板

- BSP 与应用分离。
- 平台抽象接口集中在 `firmware/include/platform/`。
- 应用服务模块不直接依赖芯片寄存器。
- 配置集中在 `firmware/include/app_config.h`。

## Phase 5: 车载 / TBOX / 诊断场景

- UDS/DoIP/CAN 诊断请求分发。
- TBOX 心跳、重连、事件上报。
- 看门狗喂狗策略和任务健康监控。
- OTA 状态机和掉电保护。
- 故障码、环形日志、关键事件快照。

