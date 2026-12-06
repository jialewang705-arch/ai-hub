---
name: spec-and-design
description: >-
  Use this skill when starting a new embedded feature, peripheral module, control
  algorithm, communication protocol, or refactoring software architecture. Guides
  KB lookup, reverse-interview alignment, module Spec creation, and header-first
  interface design before writing any implementation code.
---

# 需求对齐与模块契约设计工作流 (Spec & Design)

在动手编写任何 `.c` 实现代码前，严格执行以下四步，从源头消灭盲目脑补与返工：

## Step 1: 读取项目基线与按需检索经验库
1. 读取当前工程的 `docs/HARDWARE_PROFILE.md` 与 `docs/ARCHITECTURE.md`，确认芯片资源、DMA 限制、中断优先级矩阵及分层边界。
2. 浏览 `E:/ai-hub/kb/INDEX.md`（及 `E:/ai-hub/common-libs/` 目录名）：
   - 若存在与当前芯片/外设/架构高度匹配的经验卡片，**仅打开最相关的 1~2 张卡片**吸收关键约束；无匹配则直接跳过。
   - 若 `common-libs/` 已有现成通用组件（如环形缓冲），优先规划直接复用，禁止重复造轮子。

## Step 2: 反向提问对齐（禁止盲猜）
针对以下**嵌入式与软件工程高频盲区**向用户提出 3~5 个精炼问题，等待确认：
- **时序与触发**：采样/控制周期是多少？允许的最大延迟或通信超时时间是多少？
- **并发与数据通路**：数据由哪个中断回调/DMA 产生？哪个主循环/任务消费？缓冲区满时“丢弃最新”还是“覆盖最旧”？
- **边界与量纲**：物理量单位是什么（如 `mV`、`0.01 deg/s`、定点数还是 `float`）？输入合法范围与限幅阈值是多少？
- **故障安全态（Fail-Safe）**：外设断线、CRC 校验失败或超时后，输出应归零（如电机急停）、保持上一拍值还是上报锁存故障？

## Step 3: 生成活跃模块 Spec
用户确认后，基于 `docs/specs/TEMPLATE_SPEC.md` 在 `docs/specs/active/<module>.md` 生成规范契约，明确 **Non-Goals** 与单会话粒度的 **Atomic Tasks**，并同步更新 `docs/specs/active/HANDOFF.md`。

## Step 4: 头文件接口先行（停步等待审批）
仅编写 `User/hal_if/` 或 `User/app/` 下的 `.h` 头文件（含状态枚举、数据结构、错误码及调用上下文注释），**暂停并请用户审阅接口**。获批后再进入 `implement-embedded-module` 编写源码。
