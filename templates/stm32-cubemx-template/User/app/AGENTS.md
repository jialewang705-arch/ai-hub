# Application Domain Guidelines (`User/app/`)

1. **零芯片耦合**：本目录严禁 `#include "main.h"`、`stm32*.h` 或 CMSIS 头文件；硬件操作一律经由 `User/hal_if/` 接口回调，确保本目录全部 `.c` 文件可在 PC 端直接编译单测。
2. **非阻塞时序推进**：禁止调用 `HAL_Delay()` 等死等函数；状态机统一接收当前毫秒时间戳 `now_ms`（注意使用 `(uint32_t)(now_ms - start_ms) >= timeout_ms` 安全处理 49.7 天溢出回绕）。
3. **输入防御钳位**：对传感器采样值、串口控制指令与参数配置执行合法性校验与上下限钳位（Clamp），异常时切入安全降级态。
