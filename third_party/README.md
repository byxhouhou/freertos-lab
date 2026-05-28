# Third Party Dependencies

Large vendor packages are intentionally not committed.

Expected local dependencies:

- MCUXpresso SDK for MIMXRT1050 / EVKB-MIMXRT1050
- FreeRTOS Kernel

Pass paths through CMake:

```powershell
cmake -S firmware -B build `
  -DMCUX_SDK_PATH="D:\SDKs\SDK_2_x_MIMXRT1052" `
  -DFREERTOS_KERNEL_PATH="D:\SDKs\FreeRTOS-Kernel"
```

