---
name: datasheet-digest
description: >-
  Use this skill before writing drivers for a new sensor, external IC, communication
  transceiver, or unfamiliar MCU peripheral from a PDF datasheet or reference manual.
  Extracts a verifiable hardware parameter and timing checklist to prevent register
  and timing hallucinations.
---

# 芯片手册与外设寄存器防幻觉提取工作流 (Datasheet Digest)

面对陌生的传感器/芯片手册或 Reference Manual 章节时，**严禁边读手册边直接生成驱动 `.c` 文件**。必须先提取一页《硬件通信与寄存器核对卡》供人工秒级核验：

## Step 1: 提取物理接口与电气时序契约
从用户提供的手册文档/截图中精准提取以下参数（**每一项必须标注手册对应页码或章节号，手册未提及处标明 `[待确认]`，严禁编造**）：
- **总线物理参数**：I2C（7位地址 `0xXX` vs 左移后8位地址、最高速率）/ SPI（**CPOL 与 CPHA 模式**、最高时钟频率、MSB/LSB 先行、CS 片选建立/保持时间）/ UART（波特率、校验位、停止位）。
- **关键等待时序**：上电复位到首次通信最小延时（Power-up time）、软复位恢复时间、单次转换/测量耗时。

## Step 2: 提取核心寄存器与位域核对表
整理本次功能所需的最小寄存器子集表格：
| 寄存器名 | 地址 (Hex) | 读写属性 (R/W/RC_W1) | 复位默认值 | 关键位域掩码与含义 | 多字节大小端顺序 |
| :--- | :--- | :--- | :--- | :--- | :--- |

- 必须标注**器件身份自检寄存器**（如 `WHO_AM_I` / `CHIP_ID` 地址及期望固定值），作为驱动初始化第一步硬件连通性验证手段！

## Step 3: 人工核对签字与沉淀
1. 将上述核对表展示给用户，请用户对照原手册花 1~2 分钟确认寄存器地址、SPI 极性与大小端无误。
2. 用户确认后，将该表精简存入项目 `docs/specs/active/<device>_regs.md`（若属高频通用器件，结项时可提纯至 `E:/ai-hub/kb/`），随后再调用 `implement-embedded-module` 编写零幻觉驱动。
