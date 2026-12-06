---
name: porting-audit
description: >-
  Use this skill when migrating code from an older project, porting drivers across
  MCU families (e.g. STM32F1/F4 to H7 or domestic MCUs), or adapting similar reference
  code. Prevents lazy copy-paste bugs by enforcing a mandatory hardware/timing
  assumption diff audit before rewriting.
---

# 跨平台平替与旧模块迁移防偷懒工作流 (Porting Audit)

参考旧项目模块或跨芯片平替时，为防止“95% 编译能过、5% 隐蔽物理假设埋雷”，**严禁直接复制旧文件做表面替换**。严格执行以下四步：

## Step 1: 捂住旧代码，先确认新平台基线
先读取新项目的 `docs/HARDWARE_PROFILE.md` 与目标模块需求（若尚未建立，先要求补齐新芯片的主频、RAM 分区、中断分组与外设差异），独立明确新平台目标。

## Step 2: 旧代码“隐式假设与坏味道”审讯清单
读取待参考的旧模块文件（及 `E:/ai-hub/kb/` 下相关迁移核查卡），向用户输出一份结构化的**《平替差异与风险审计表》**，逐项盘点：
1. **时钟与分频隐含假设**：旧代码中的波特率、定时器预分频（`PSC`/`ARR`）、软件延时循环是否硬编码绑定了旧主频？
2. **内存与总线架构差异**：旧代码缓冲区在新型号上是否会落入不支持 DMA 的内存段？是否新增了 D-Cache 一致性要求？结构体对齐或大小端是否有变？
3. **外设版本与中断差异**：如旧版 `bxCAN` 升新版 `FDCAN`、Flash 按页擦除变按大扇区擦除、ADC 校准流程差异、中断标志清除方式差异。
4. **旧项目历史技术债**：旧代码中是否存在散乱全局变量、阻塞式 `HAL_Delay`、无超时死等轮询？借本次迁移一并剥离至 `User/app` + `User/bsp` 分层结构！

## Step 3: 优先迁移并扩充测试用例
暂停业务实现，先将旧模块的测试场景（若旧项目无单测，则根据旧代码期望行为补齐关键边界测试）迁入新项目 `Tests/`。

## Step 4: 基于新契约干净重写
经用户确认《差异与风险审计表》后，按新项目的 `User/hal_if` 与 `User/bsp` 规范干净编写实现，并通过命令行编译与目标板核查单逐项销账。
