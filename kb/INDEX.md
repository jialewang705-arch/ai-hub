# 跨项目经验卡片库总索引 (`E:\ai-hub\kb\INDEX.md`)

> **检索规则**：AI 在立项设计或排障时先浏览本索引表，**仅按需读取与当前硬件/场景强匹配的 1~2 张卡片**，无匹配则直接跳过（保持零冗余上下文）。
> **状态说明**：`verified`（根因明确且经实测根治）| `workaround`（权宜绕过，待深究）| `deprecated`（旧版问题，新环境已无需使用）

## 1. STM32 & CubeMX 实战与排坑 (`stm32-cubemx/`)
| 卡片路径 | 标签 (`tags`) | 状态 | 一句话核心摘要 |
| :--- | :--- | :--- | :--- |
| [stm32-cubemx/cubemx-decouple-and-callback.md](stm32-cubemx/cubemx-decouple-and-callback.md) | `stm32, cubemx, uart, dma, idle, ore` | `verified` | CubeMX 单行入口解耦、串口不定长 `ReceiveToIdle_DMA` 接收及 ORE 溢出锁死恢复标准范式 |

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
| *(待项目拆车提纯，仅存 <=60 行的状态转换图与接口契约，禁止整包塞入旧工程源码)* | - | - | - |
