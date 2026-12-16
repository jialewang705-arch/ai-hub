# 跨项目经验卡片库总索引 (`E:\ai-hub\kb\INDEX.md`)

> **检索规则**：AI 在立项设计或排障时先浏览本索引表，**仅按需读取与当前硬件/场景强匹配的 1~2 张卡片**，无匹配则直接跳过（保持零冗余上下文）。
> **状态说明**：`verified`（根因明确且经实测根治）| `workaround`（权宜绕过，待深究）| `deprecated`（旧版问题，新环境已无需使用）

## 1. STM32 & CubeMX 实战与排坑 (`stm32-cubemx/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| [stm32-cubemx/cubemx-decouple-and-callback.md](stm32-cubemx/cubemx-decouple-and-callback.md) | `stm32, cubemx, uart, dma, idle, ore` | `verified` | CubeMX 单行入口解耦、串口不定长 `ReceiveToIdle_DMA` 接收及 ORE 溢出锁死恢复标准范式 |
| [stm32-cubemx/g4-adc-clock-and-polling.md](stm32-cubemx/g4-adc-clock-and-polling.md) | `stm32g4, adc, clock, eoc, ovr, polling` | `verified` | STM32G4 170 MHz 下 `fADC<=60 MHz` 须用 `SYNC_PCLK_DIV4`，配合 `EOC_SINGLE_CONV`、`OVR` 清理与无条件 `HAL_ADC_Stop` 轮询多通道 |
| [stm32-cubemx/newlib-nano-64bit-printf.md](stm32-cubemx/newlib-nano-64bit-printf.md) | `stm32, arm-gcc, newlib-nano, printf, int64, lld` | `verified` | ARM-GCC `--specs=nano.specs` 裁剪了 `%lld/%llu` 支持，改用无 UB 纯 C 64 位整数转串函数避免静默乱码与 Flash 膨胀 |
| [stm32-cubemx/isr-hotpath-o2-and-no-64bit-div.md](stm32-cubemx/isr-hotpath-o2-and-no-64bit-div.md) | `stm32, cmake, arm-gcc, isr, performance, int64` | `verified` | 20 kHz 等高频 ISR 在 Debug(-O0) 下严禁调用 64 位软件除法，应改用 32 位移位/UDIV 并通过 CMake 单文件 -O2 编译热点 |
| [stm32-cubemx/g4-single-bank-flash-nvm-safety.md](stm32-cubemx/g4-single-bank-flash-nvm-safety.md) | `stm32g4, flash, nvm, single-bank, ecc, crc32, dcache` | `verified` | 单 Bank Flash 擦页会阻塞取指约 22 ms；须用双页 A/B 乒乓 + CRC32 + 停机低速联锁 + 链接符号末地址守护 + D-Cache 复位 |
| [stm32-cubemx/dwt-cyccnt-isr-wcet-profiling.md](stm32-cubemx/dwt-cyccnt-isr-wcet-profiling.md) | `cortex-m, stm32, dwt, cyccnt, isr, wcet, profiling` | `verified` | 用 Cortex-M 内置 DWT->CYCCNT 对高频 ISR 做单周期无侵入 WCET 剖析：ISR 内零除法累加，主循环仅屏蔽该路 IRQ 快照换算 |

## 2. 通信总线与协议 (`bus-protocols/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| *(待项目复盘沉淀，如 I2C 总线锁死 9 脉冲恢复、CAN Bus-Off 自动恢复等)* | - | - | - |

## 3. RTOS 与并发时序 (`rtos/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| *(待项目复盘沉淀，如 FreeRTOS 中断优先级阈值陷阱、栈水位调优等)* | - | - | - |

## 4. 顶层软件架构蓝图与迁移核查单 (`patterns/` & `checklists/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| [patterns/int64-exact-window-variance.md](patterns/int64-exact-window-variance.md) | `c, statistics, variance, uint64, isqrt, embedded` | `verified` | 用 `uint64_t` 纯整数恒等式 `(n*sumsq - sum^2) / n^2` 计算窗口方差，彻底避开均值截断与 `float` 大数吃小数坑 |
| [patterns/fixed-point-scale-and-hysteresis.md](patterns/fixed-point-scale-and-hysteresis.md) | `c, fixed-point, rounding, hysteresis, calibration, fail-safe` | `verified` | 禁用浮点时的纯整数无 UB 双向对称四舍五入缩放、calibrated 门控与施密特滞回故障监控标准范式 |
| [patterns/fixed-point-staggered-enc-pll.md](patterns/fixed-point-staggered-enc-pll.md) | `c, fixed-point, pll, observer, encoder, staggered-isr, foc` | `verified` | 用零除法二阶临界阻尼离散跟踪型 PLL (z=(r,r) 辛欧拉) 替代低速 M 法测速，并在 20 kHz ISR 内与 200 Hz 外环错峰执行避免推高 WCET |

## 5. 功率驱动与模拟硬件实战 (`hardware-power/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| [hardware-power/monolithic-bridge-shunt-bypass.md](hardware-power/monolithic-bridge-shunt-bypass.md) | `motor-driver, stspin830, shunt, calibration, bypass` | `verified` | 单片集成三相桥（如 STSPIN830）在 MOSFET 全关断、经外部端子强行灌流走体二极管时，GND/EPAD→OUTx 寄生衬底通路会分流 14%–36% 采样电阻电流；标定须直连 SENSE 节点或主动导通下管 |
| [hardware-power/tim1-center-aligned-lowside-shunt-sync.md](hardware-power/tim1-center-aligned-lowside-shunt-sync.md) | `stm32, tim1, center-aligned, lowside-shunt, adc, trgo` | `verified` | 中央对齐 PWM1 高有效低边采样时下管全导通窗中心在 CNT=ARR（非 0），须用内部 CH4(PWM2)->TRGO2 触发注入采样并主动对齐初值 CCR |
| [hardware-power/sync-square-wave-rl-id-and-imc.md](hardware-power/sync-square-wave-rl-id-and-imc.md) | `foc, motor-id, rl-identification, imc, square-wave, phase-bin, atanh` | `verified` | 在线辨识电感须用多周期相位分箱同步平均消除 PWM/ADC 拍延迟与噪声，并用精确 atanh 反演与母线电压归一化 IMC 整定电流环 |
