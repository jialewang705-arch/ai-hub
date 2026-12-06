---
name: workflow-retrospective
description: >-
  Use this skill when completing a module milestone, wrapping up a project, or
  distilling execution feedback from docs/specs/friction_log.md and git history
  into E:/ai-hub. Enforces the 4-way anti-bloat triage, diff approval before writing
  to the hub, and strict file line-count caps.
---

# 执行反馈复盘与中心仓防膨胀演进工作流 (Workflow Retrospective)

每当一个重要模块上板验收通过或项目结项时激活本工作流，实现**“经验自动沉淀进 `E:/ai-hub`，同时工作流永不臃肿”**：

## Step 1: 项目内清理与经验采集
1. 将已验收的 `docs/specs/active/<module>.md` 归档移入 `docs/specs/archive/`，并更新 `docs/specs/active/HANDOFF.md`。
2. 读取本项目的 `docs/specs/friction_log.md` 以及近期返工集中的 `git log` 记录，提取最具复用价值的 1~3 个执行反馈点。

## Step 2: 按“四向分流判据”拟定升级提案（严禁未批先改 `E:/ai-hub`！）
读取 [references/triage-rubric.md](references/triage-rubric.md)，对每条经验按优先级分流，向用户展示清晰的 **Diff 修改提案**：
1. **优先级 1 — 工具与代码资产化（0 Token）**：
   - 能用脚本/编译参数自动拦截的 → 提议更新 `E:/ai-hub/toolkits/`；
   - 通用无硬件依赖的成熟小模块 → 脱敏剥离所有业务宏，提议合入 `E:/ai-hub/common-libs/`。
2. **优先级 2 — 经验卡片入库（平时 0 Token，按需检索）**：
   - 具体芯片/外设排坑解法、成功的状态机架构蓝图 → 按 `E:/ai-hub/kb/TEMPLATE_CARD.md` 拟定独立短卡片，并同步追加 1 行至 `E:/ai-hub/kb/INDEX.md`。
3. **优先级 3 — 工作流检查项微调（定长瘦身）**：
   - 仅当发现“做事步骤或反向提问维度缺失”时，才提议在 `E:/ai-hub/skills/` 对应步骤中**合并或浓缩 1 句话检查动作**（严禁写入具体芯片报错细节！）。
4. **优先级 4 — 项目模板升级**：若属新项目开局共性改进，提议同步更新 `E:/ai-hub/templates/stm32-cubemx-template/`。

## Step 3: 人工审批、行数审计与 Git 同步
1. **等待用户明确批准提案**后，再将变更写入 `E:/ai-hub/`，并清空业务项目的临时 `friction_log.md`。
2. **强制瘦身审计**：确保模板根 `AGENTS.md <= 120 行`、单个 `SKILL.md <= 90 行`；超标时必须合并冗余项或拆入 `references/`。
3. 在 `E:/ai-hub` 目录执行 `git status` / `git diff` 供用户确认，按用户指示完成 `git commit`（及 `git push`）。
