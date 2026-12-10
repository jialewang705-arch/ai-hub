# Project Agent Guidelines (Root Index)

> **上下文预算红线**：本文件为全局常驻规则，**严格限制在 120 行以内**。严禁在此堆积具体外设报错流水账；跨项目通用流程与经验卡位于只读中心仓 `E:/ai-hub/`。

## 1. 项目技术基线与目录边界
- **项目名称**：`[TODO: 填写项目名称，如智能车底盘控制 / 传感器采集节点]`
- **硬件与中断红线**：详见 [docs/HARDWARE_PROFILE.md](docs/HARDWARE_PROFILE.md)（涉及时钟、RAM/DMA、中断优先级前**必读**）
- **软件分层契约**：详见 [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)
- **多项目断点状态**：恢复开发或暂停前请读写 [docs/specs/active/HANDOFF.md](docs/specs/active/HANDOFF.md)
- **CubeMX 隔离铁律**：`Core/`、`Drivers/`、`MDK-ARM/` 为 CubeMX 自动生成区，**默认只读**（仅允许在 `Core/Src/main.c` 的 `USER CODE` 块维护 `app_entry()` 单行入口）；所有业务与驱动封装一律写在 `User/` 下！

## 2. 全局嵌入式安全与软件工程红线（Always-On）
1. **单向依赖守卫**：`User/app/`（纯业务逻辑与状态机）仅允许依赖 `User/hal_if/` 与标准库 `<stdint.h>`/`<stdbool.h>`，**严禁** `#include "main.h"` 或 `stm32xx_hal.h`。
2. **静态确定性内存**：初始化完成后**严禁**使用 `malloc`/`free`；队列、环形缓冲与任务栈必须静态分配并显式定义容量宏。
3. **有界等待与显式错误**：严禁无超时的死循环轮询寄存器；所有跨层驱动接口必须返回 `hal_err_t`（见 `User/hal_if/hal_status.h`）。
4. **中心仓只读保护**：日常开发中 `E:/ai-hub/` 仅作只读参考；仅在运行 `workflow-retrospective` 复盘并获用户批准后才允许修改中心仓。

## 3. 命令行自动编译与验证闭环（双轨按需选用）
- **轨道 A - Keil 静默命令行编译（默认）**：
  `powershell -ExecutionPolicy Bypass -File E:/ai-hub/toolkits/scripts/keil_build.ps1 -UvprojxPath "[TODO: MDK-ARM/xxx.uvprojx]"`
- **轨道 B - CMake 目标板交叉编译**：`cmake --build build/target`
- **宿主机单元测试（PC 秒测 `User/app/`）**：`cmake -B build/host -S Tests ; cmake --build build/host ; ctest --test-dir build/host --output-on-failure`
- **架构违规依赖与内存占用检查**：
  `python E:/ai-hub/toolkits/scripts/check_arch_deps.py User/app`
  `python E:/ai-hub/toolkits/scripts/analyze_map_size.py "[TODO: MDK-ARM/xxx/xxx.map 或 build/target/xxx.map]"`
- **SWD 烧录校验（可选，仅在用户明确授权烧录时手动或指令调用）**：`powershell -ExecutionPolicy Bypass -File E:/ai-hub/toolkits/scripts/stm32_flash.ps1 -ElfPath "[TODO: build/Debug/xxx.elf]"`

## 4. 渐进式上下文路由表（按需触发，勿全量预载）
| 当前任务阶段 | 激活工作流 / 查阅索引 |
| :--- | :--- |
| 查阅新芯片/传感器 PDF 手册与寄存器时序 | 激活技能 `datasheet-digest` |
| 新模块立项、反向提问澄清、设计 `.h` 接口 | 激活技能 `spec-and-design` + 检索 `E:/ai-hub/kb/INDEX.md` |
| 编写 `User/app` 单测、`User/bsp` 驱动与编译自检 | 激活技能 `implement-embedded-module`（复用 `E:/ai-hub/common-libs/`） |
| 排查 HardFault、死机、DMA 全零、丢包与时序毛刺 | 激活技能 `hardware-fault-triage` + 检索 `E:/ai-hub/kb/INDEX.md` |
| 换芯移植、国产化平替或参考旧项目代码迁移 | 激活技能 `porting-audit` |
| 阶段踩坑随手记 / 模块结项复盘提纯 | 平时追加至 `docs/specs/friction_log.md`；结项激活 `workflow-retrospective` |
