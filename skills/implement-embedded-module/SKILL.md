---
name: implement-embedded-module
description: >-
  Use this skill when implementing an approved spec from docs/specs/active/ or
  writing embedded C/C++ code across User/app, User/hal_if, User/bsp, and Tests.
  Enforces atomic task execution, host unit testing, architecture boundary checks,
  and automated CLI builds via Keil UV4 or CMake.
---

# 嵌入式模块分步实现与自动编译闭环工作流 (Implement Module)

基于已获批的 `docs/specs/active/<module>.md` 编码时，每次会话**仅推进 1 个 Atomic Task**，并由 AI 自主完成编译与脚本验证闭环：

## Step 1: 核查可复用组件与接口契约
- 检查 `E:/ai-hub/common-libs/` 是否有可复用的标准件（如 `spsc_ringbuf`），避免重复编写底层数据结构。
- 确认 `User/hal_if/` 接口头已锁定，业务层使用 `hal_err_t` 统一状态码。

## Step 2: 业务层实现与宿主机秒级单测（`User/app/` + `Tests/`）
1. 在 `User/app/` 编写纯 C 状态机、控制律或帧解析逻辑（严格遵守 `User/app/AGENTS.md`）。
2. 运行架构守卫脚本自检零违规：
   `python E:/ai-hub/toolkits/scripts/check_arch_deps.py User/app`
3. 若工程已配置 PC 宿主机单测环境，在 `Tests/` 编写覆盖“正常流转 + 超时/CRC错注入 + 边界满缓冲 + 时间回绕”的 Unity 单测并运行通过。

## Step 3: CubeMX 板级适配实现（`User/bsp/`）
1. 在 `User/bsp/` 封装 STM32 HAL 调用与弱中断回调（严格遵守 `User/bsp/AGENTS.md`：检查 DMA 内存区禁区、栈变量生命周期、ISR 非阻塞及 `ErrorCallback` 错误恢复）。
2. 保持 `Core/` 与 `Drivers/` 纯净（提醒或协助检查新增 `.c` 是否已注册进 Keil `.uvprojx` 或 `CMakeLists.txt`）。

## Step 4: 命令行自动编译与内存审计（禁止未经编译直接交付）
1. 自动调用当前工程配置的构建命令（Keil `keil_build.ps1` 或 `cmake --build`），读取编译日志自行修复所有 Error 与 Warning，直到零警告通过。
2. 若涉及较大数组或缓冲区改动，运行 `analyze_map_size.py` 检查 `.map` 中 RAM/Flash 增量是否符合 Spec 预算。
3. 勾选 Spec 任务进度，更新 `docs/specs/active/HANDOFF.md`，并列出需要用户在真实开发板上配合验证的最小检查项。
