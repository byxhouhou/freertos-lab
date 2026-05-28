# i.MX RT1052 移植要点

## 芯片关注点

`MIMXRT1052DVL5B` 属于 i.MX RT1050 系列，核心是 Cortex-M7。移植 FreeRTOS 时重点关注：

- FPU 配置。
- Cache 与 DMA 一致性。
- ITCM/DTCM/OCRAM/External Flash 链接布局。
- NVIC 优先级分组和 FreeRTOS syscall interrupt priority。
- LPUART 中断优先级。

## 推荐移植顺序

1. 从 MCUXpresso SDK 生成或复制官方 FreeRTOS 示例。
2. 保留官方 startup、system、clock、pin_mux、链接脚本。
3. 将本仓库 `firmware/app` 和 `firmware/include` 的应用层逐步接入。
4. 在 `bsp/board_init.c` 中封装 board 初始化。
5. 在 `platform/imxrt1052_uart_port.c` 中对接 LPUART driver。

## 中断优先级

所有调用 FreeRTOS `FromISR` API 的中断，其优先级必须不高于 FreeRTOS 允许的 syscall 优先级。

需要核对：

- `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY`
- `configMAX_SYSCALL_INTERRUPT_PRIORITY`
- `NVIC_SetPriority(LPUARTx_IRQn, priority)`

## Cache 与 DMA

如果后续 UART 改成 DMA：

- DMA buffer 放到 non-cacheable section，或显式 clean/invalidate cache。
- buffer 对齐 cache line。
- Parser Task 不直接持有 DMA 正在写入的区域。

## Flash 与 RAM

i.MX RT 通常从外部 flash XIP 启动。学习阶段建议先：

- 使用 SDK 默认链接脚本。
- stack/heap 使用 SDK 默认布局。
- FreeRTOS heap 先用 `heap_4.c`。

后续再引入：

- heap_5 多内存区。
- 关键 ISR/热路径放 ITCM。
- 高频数据放 DTCM。

