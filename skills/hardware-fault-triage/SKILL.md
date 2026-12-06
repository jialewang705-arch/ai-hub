---
name: hardware-fault-triage
description: >-
  Use this skill when debugging embedded runtime failures including HardFault,
  MCU resets, peripheral hangs, UART/SPI/CAN packet loss, DMA all-zero/garbled data,
  RTOS deadlocks, or timing drift. Enforces evidence collection and hypothesis-driven
  minimal probing instead of blind code edits.
---

# 嵌入式疑难故障科学排障工作流 (Hardware Fault Triage)

当开发板出现死机、数据异常或偶发故障时，**严禁在未证实根因前凭感觉连改多处代码**。严格按以下四步收敛根因：

## Step 1: 检索历史故障卡与冻结异常现场
1. 先按症状关键词（如 `DMA`、`HardFault`、`IDLE`、`CCMRAM`、`I2C`）检索 `E:/ai-hub/kb/INDEX.md`，核对是否命中已知同类坑点。
2. 收集客观现场证据（若缺失，先指导用户在调试器或日志中提取）：
   - **死机/复位类**：Cortex-M 故障寄存器（`CFSR`、`HFSR`、`BFAR`）、压栈 `PC`/`LR` 地址，或复位源标志 `RCC->CSR`（看门狗复位还是掉电复位？）。
   - **通信/DMA 类**：外设 `ErrorCode`、DMA 剩余计数 `NDTR`、缓冲区实际物理地址（是否误入 `CCMRAM`/`DTCM` 或栈内存？）。
   - **变更溯源**：运行 `git diff` / `git log -n 5` 定位故障引入前后的差异。

## Step 2: 列出排他性根因假设（最多 Top 3）
按概率从高到低给出不超过 3 个可证伪假设，明确每个假设成立时**必然伴随的可观测现象**（区分是硬件接线/电平问题、BSP 时序/中断问题，还是上层状态机逻辑问题）。

## Step 3: 单变量最小探针验证
- 每次**仅设计 1 个**最小验证实验（如在宿主机单测复现畸形帧、翻转单个空闲 GPIO 测中断耗时、或在 Watch 窗口观察诊断计数器）。
- 根据用户反馈的实测结果逐一排除假设，锁定唯一根因后再清除临时探针代码。

## Step 4: 最小修复与记录反馈账
1. 实施最小化根因修复，运行命令行编译与回归验证。
2. 自动将本次故障的“现象 → 根因 → 修复要点”用 2 行追加记录到当前项目的 `docs/specs/friction_log.md`，供阶段复盘提纯。
