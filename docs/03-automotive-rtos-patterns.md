# 车载 MCU / TBOX / 诊断 RTOS 模式

## 任务划分建议

- `CommRxTask`: 接收协议数据，负责帧解析。
- `DiagTask`: UDS/诊断服务调度。
- `TboxTask`: 云端连接、心跳、事件上报。
- `CanTask`: CAN RX/TX 分发。
- `StorageTask`: NVM/Flash 写入串行化。
- `HealthTask`: 任务心跳、看门狗喂狗、资源水位监控。

## 诊断通信模型

接收链路：

```text
ISR/DMA -> RX Buffer -> Parser Task -> Protocol Router -> Diagnostic Service
```

发送链路：

```text
Diagnostic Service -> TX Queue -> Driver Task/ISR -> Peripheral
```

## 看门狗策略

不要在单一高优先级任务里无条件喂狗。建议：

- 每个关键任务周期性上报 heartbeat。
- HealthTask 检查任务心跳、队列水位、栈水位。
- 只有系统健康时才喂狗。

## 队列水位与故障观测

车载场景要保留关键计数：

- RX queue overflow。
- parser checksum error。
- parser timeout。
- diagnostic unsupported service。
- event upload retry count。
- watchdog near-miss。

这些计数应可以通过诊断 DID、shell 或 debug log 读取。

