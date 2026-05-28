# FreeRTOS 内核机制笔记

## Cortex-M7 上的调度路径

典型 FreeRTOS Cortex-M 移植会使用：

- `SVC`: 启动第一个任务。
- `SysTick`: 产生系统 tick，驱动时间片、延时和超时。
- `PendSV`: 执行上下文切换。

设计重点：

- `PendSV` 通常设置为最低优先级，避免打断高优先级中断。
- 调用 `xxxFromISR()` API 后，如果唤醒了更高优先级任务，需要请求一次上下文切换。
- 中断优先级必须满足 `configMAX_SYSCALL_INTERRUPT_PRIORITY` 约束，否则不能调用 FreeRTOS API。

## 任务状态

- Running: 当前正在执行。
- Ready: 可运行，等待调度器选择。
- Blocked: 等待时间、队列、信号量、事件等。
- Suspended: 被显式挂起。
- Deleted: 等待 idle task 回收资源。

## 优先级反转

当低优先级任务持有共享资源，高优先级任务等待该资源，同时中优先级任务持续运行时，会出现优先级反转。

应对策略：

- 共享资源用 Mutex，不用 Binary Semaphore。
- 持锁区尽量短。
- 不在持锁状态下做阻塞 IO、复杂解析或等待其他事件。

## 中断与 RTOS API

ISR 中只允许使用带 `FromISR` 后缀的 API，例如：

- `xQueueSendFromISR`
- `xSemaphoreGiveFromISR`
- `xTaskNotifyFromISR`
- `xEventGroupSetBitsFromISR`

ISR 不应执行：

- 动态内存申请。
- 长循环和复杂协议解析。
- 阻塞等待。
- 大量日志格式化。

## Tick 与低功耗

学习阶段先保持普通 tick。后续进入低功耗时，再引入 tickless idle，需要重新审视：

- 唤醒源。
- 定时器精度。
- 任务超时。
- 外设时钟门控。

