# BSP & STM32 HAL Adapter Guidelines (`User/bsp/`)

> 本目录是唯一允许包含 `main.h` 与 `stm32xx_hal.h` 的适配层。修改前请核对 `docs/HARDWARE_PROFILE.md`。

1. **接管 HAL 弱回调而非侵入 `stm32xx_it.c`**：外设中断逻辑通过重写 `HAL_UARTEx_RxEventCallback`、`HAL_TIM_PeriodElapsedCallback`、`HAL_GPIO_EXTI_Callback` 等实现，并在内部判断实例句柄（如 `if (huart->Instance == USART1)`）。
2. **ISR 短平快铁律**：中断回调内严禁 `printf`、`HAL_Delay`（会因 SysTick 抢占优先级低导致永久卡死！）或长耗时运算；收到数据推入 `spsc_ringbuf` 或置通知标志后立即退出。
3. **DMA 与内存安全**：绝不将局部栈变量传给 `HAL_xxx_Transmit_DMA` / `_IT`；F4 的 `CCMRAM` 与 H7 的 `DTCM` 严禁放通用 DMA 缓冲区；H7 开启 D-Cache 时必须对齐 32 字节并执行 Clean/Invalidate。
4. **外设错误恢复**：必须重写对应 `ErrorCallback`（如 `HAL_UART_ErrorCallback`），清除 ORE/FE 等错误标志并重启 DMA/IT 接收，防止单次干扰后串口永久失聪。
