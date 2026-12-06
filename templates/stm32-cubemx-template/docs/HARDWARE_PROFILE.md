# 硬件平台与资源约束档案 (Hardware Profile)

> **作用**：硬件约束“单一事实来源”，防止 AI 生成超出 RAM/Flash 预算、违反中断优先级或放错 DMA 内存区的代码。

## 1. 主控与存储资源预算
| 项目 | 当前工程规格 | 软件安全上限 | 关键硬件限制说明 |
| :--- | :--- | :--- | :--- |
| **MCU 型号** | `[TODO: 如 STM32F407VET6 / STM32H743VIT6]` | - | 内核与主频：`[TODO: 如 Cortex-M4F @ 168MHz]` |
| **编译器与构建** | `[TODO: Keil AC6 / CMake + arm-none-eabi-gcc]` | 零 Warning 策略 | 语言标准：`C11` |
| **Flash 容量** | `[TODO: 如 512 KB]` | `<= 75%` | 是否预留 Bootloader / Flash 参数扇区：`[TODO]` |
| **SRAM 分区** | `[TODO: 如 128KB SRAM + 64KB CCMRAM]` | 静态占用 `<= 80%` | **DMA 禁区警告**：`[如 F4 的 CCMRAM / H7 的 DTCM 不支持通用 DMA！]` |
| **栈空间预算** | `Stack_Size`: `[TODO: 如 0x1000 (4KB)]` | 保留 `>= 25%` 余量 | 严禁在函数栈上定义大数组（`> 256B` 移入静态区） |

## 2. 中断优先级与 RTOS 边界矩阵
- **运行模式**：`[TODO: 裸机前后台 (Super-loop + Tick) / FreeRTOS]`
- **RTOS 系统调用阈值**（若启用 FreeRTOS）：`configMAX_SYSCALL_INTERRUPT_PRIORITY = [TODO: 如 5]`（抢占优先级数值 `< 5` 的中断**严禁**调用任何 `FromISR` API！）

| 抢占优先级 | 中断源 / 外设 | 允许调 RTOS API? | ISR 执行耗时红线 |
| :--- | :--- | :--- | :--- |
| `0 ~ 2`（硬实时） | `[TODO: 如电机控制定时器 / 编码器 / 急停外部中断]` | **严禁** | `< 5 us` |
| `5 ~ 10`（通信DMA） | `[TODO: 如 USART1 IDLE+DMA / CAN RX / SPI DMA]` | 允许 | `< 20 us` |
| `11 ~ 15`（低速滴答） | `[TODO: 如辅助定时器 / 按键 EXTI / SysTick(15)]` | 允许 | `< 50 us` |

## 3. 外设引脚与 DMA 分配账本（与 CubeMX `.ioc` 对齐）
| 业务用途 | CubeMX 句柄 | 引脚分配 | DMA / 中断模式 | 所属 BSP 封装文件 |
| :--- | :--- | :--- | :--- | :--- |
| 调试/上位机串口 | `[TODO: huart1]` | `PA9 / PA10` | `RX DMA + IDLE 空闲中断` | `User/bsp/bsp_uart.c` |
| 控制周期基准 | `[TODO: htim6]` | 内部时钟 | `1kHz 更新中断` | `User/bsp/bsp_tim.c` |

## 4. 本板已知硬件勘误与接线注意事项
- `[TODO: 记录真实板级特例，如：LED 为低电平点亮；某传感器上电需等待 20ms 后再初始化 I2C]`
