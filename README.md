# Embedded & Software Engineering AI Hub (`E:\ai-hub`)

这是你的**个人跨项目 AI 协同工程中心仓**（采用 **Context-as-Code** 理念管理）。
所有通用工作流、跨项目排坑卡片、零硬件依赖原子源码与自动化检查脚本均集中维护于此；各个具体业务项目通过 `.agents/skills.json` **零拷贝按需挂载**本仓库，并通过 Git 与你的私有 GitHub 仓库保持多端同步。

---

## 一、 五大核心资产目录总览

| 目录 | 定位 | 维护原则与上下文机制 |
| :--- | :--- | :--- |
| `templates/stm32-cubemx-template/` | **新项目启动空骨架** | 专为 `STM32CubeMX + Keil(MDK) / CMake` 双轨兼容设计，强制 `Core/`（生成区）与 `User/`（主战场）物理隔离 |
| `skills/` | **6 大标准工作流库** | 平时仅占极少描述 Token，触发对应阶段才按需加载步骤；**只沉淀做事流程与检查维度，绝不堆积具体芯片报错细节** |
| `kb/` | **跨项目经验卡片库** | 一题一卡 + 顶部 4 行标签 + `INDEX.md` 总索引；存放架构蓝图、特定芯片/协议排坑解法与迁移核查单（平时 0 Token，按需检索） |
| `common-libs/` | **零依赖 C11 原子组件库** | 剥离了具体硬件与业务宏的纯 C 标准件（如 `spsc_ringbuf`），配套 PC 宿主机单测，新项目直接复用源码或静态库 |
| `toolkits/` | **零 Token 确定性工具包** | 含 Keil 命令行静默编译脚本 `keil_build.ps1`、架构依赖守卫 `check_arch_deps.py`、`.map` 内存分析脚本及 `.clang-format` / `.clangd` 模板 |

---

## 二、 新开一个 STM32 / 嵌入式项目的 3 步标准流程

### Step 1: 生成底层并拷入工程骨架
1. 用 **STM32CubeMX** 配置时钟与外设，生成工程（`MDK-ARM` 推荐选 `ARM Compiler 6`，或直接选 `CMake`）。
2. 将 `E:\ai-hub\templates\stm32-cubemx-template\` 下的所有内容（`AGENTS.md`、`.agents/`、`docs/`、`User/`、`Tests/`）复制到你的新工程根目录。
3. 在 `Core/Src/main.c` 中仅做**唯一一处钩子接入**（详见 `kb/stm32-cubemx/cubemx-decouple-and-callback.md`）：
   - `/* USER CODE BEGIN Includes */` 中添加 `#include "app_entry.h"`
   - `/* USER CODE BEGIN 2 */` 中添加 `app_entry();`
4. 将 `User/app`、`User/bsp`、`User/hal_if` 加入 Keil 工程组与头文件路径（或 `CMakeLists.txt`）。

### Step 2: 设为当前工作区并完成 AI 基线访谈
在编辑器中将该新工程目录设为 **Active Workspace**（`.agents/skills.json` 会自动挂载 `E:/ai-hub/skills`），发送首条指令：
> *“我正在初始化一个新项目：[简述主控型号如 STM32F407/H743、是否用 FreeRTOS、编译方式是 Keil 还是 CMake、核心功能目标]。请读取 `AGENTS.md` 与 `docs/HARDWARE_PROFILE.md`，向我提问补齐 `[TODO]` 参数并完成项目基线配置。”*

### Step 3: 日常开发与阶段进化口令速查
- **消化新传感器/芯片手册**：*“我准备写 [器件名] 驱动，请按 `datasheet-digest` 工作流提取寄存器与时序核对表供我确认，先不要写 `.c` 代码。”*
- **新模块设计与立项**：*“我要开发 [模块名]，请按 `spec-and-design` 工作流反向提问对齐边界，生成 Spec 与 `.h` 头文件。”*
- **分步编码与自动编译**：*“请读取 `docs/specs/active/xxx.md`，按 `implement-embedded-module` 推进下一个子任务，并用命令行编译脚本自检零报错。”*
- **板级疑难排障**：*“上板出现 [现象/寄存器值]，请按 `hardware-fault-triage` 列出排他假设与最小验证探针，禁止盲猜大改。”*
- **换芯/老代码平替**：*“参考旧文件 `xxx.c` 迁移到当前平台，请按 `porting-audit` 先输出隐含假设与不兼容清单。”*
- **结项提纯与同步中心库**：*“当前模块已上板验收通过，请运行 `workflow-retrospective` 归档 Spec，并基于 `friction_log.md` 生成针对 `E:\ai-hub` 的升级 Diff 提案。”*

---

## 三、 多设备 GitHub 同步说明

首次绑定远端仓库（已关联 `https://github.com/jialewang705-arch/ai-hub.git`）：
```powershell
cd E:\ai-hub
git remote set-url origin https://github.com/jialewang705-arch/ai-hub.git
git branch -M main
git push -u origin main
```
**读写安全铁律**：日常在业务项目写代码时，`E:\ai-hub` 默认只读；仅在阶段复盘审阅通过 AI 提出的 Diff 提案后，才更新 `E:\ai-hub` 并执行 `git commit` & `git push`。
