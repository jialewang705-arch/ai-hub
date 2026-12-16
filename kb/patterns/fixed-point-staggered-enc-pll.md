---
tags: [c, fixed-point, pll, observer, encoder, staggered-isr, foc]
status: verified
verified_on: 2026-12-16 (STM32G431RB @ 170 MHz + AS5047P C=4000, 20 kHz / 2 kHz FOC)
summary: 用零除法二阶临界阻尼离散跟踪型 PLL (z=(r,r) 辛欧拉) 替代低速 M 法测速，并在 20 kHz ISR 内与 200 Hz 外环错峰执行避免推高 WCET
---

# 纯整数二阶临界阻尼编码器 PLL 与多速率错峰调度范式

## 1. 适用场景 / 触发症状
- 低速下 `200 Hz (5 ms)` M 法差分单脉冲量化步长高达 `3.0 RPM`（`C=4000`），叠加强 IIR 滤平滑又引入 `>10 ms` 测速滞后，引发速度阶跃过冲与电流环抖动。

## 2. 根本原因 / 架构原理
- 二阶 Type-II 跟踪型 PLL 以位置误差闭环积分速度，稳态测速滞后为 0；取重实极点 `z = (r, r), r = exp(-2*pi*bw/fs)` 配辛欧拉更新，解得 `Kp = 1 - r^2, Ki = (1 - r)^2`。
- 若把 `2 kHz` 观测器与 `200 Hz` 外环放在同拍执行会叠加最坏中断耗时；将两者错开相位（如 `sub_tick % 10 == 5` vs `sub_tick == 100`）可实现零峰值碰撞。

## 3. 标准解法 / 最小参考范式
```c
/* 1. 20 kHz ISR 前置自增错峰（1..100 严格百拍：PLL 在 5,15,..,95 等距 10 拍；外环在 100 拍） */
sub_tick++;
if ((sub_tick % 10U) == 5U) { enc_pll_step_2khz(&pll, pos_cnt); }
else if (sub_tick >= 100U)  { sub_tick = 0U; outer_loop_200hz(); }
/* 2. Q16 零除法辛欧拉（乘法替左移防负数 UB；err 先钳位 +-4 圈；Kp/Ki 由 5 阶 Q20 泰勒预算） */
int64_t err_q16 = clamp_i64(pos_cnt * 65536LL - theta_hat_q16, -max_err, max_err);
int32_t d_vel   = rshift_sym_i64_to_i32(err_q16 * (int64_t)ki_q16, 16U);
vel_hat_q16     = add_sat_i32(vel_hat_q16, d_vel);
int32_t p_trm   = rshift_sym_i64_to_i32(err_q16 * (int64_t)kp_q16, 16U);
theta_hat_q16  += (int64_t)vel_hat_q16 + (int64_t)p_trm;
```

## 4. 核查要点 (Checklist)
- [ ] 状态切入 `ALIGN/STOP/FAULT` 时必调 `pll_sync(pos_cnt, reset_vel)` 瞬间对齐相位，防阶跃尖峰。
- [ ] 宽带 PLL（如 `40 Hz`）会如实还原电机齿槽脉动，需配合匹配的电流/速度环阻尼或按工况下调 `bw`。
- [ ] 确认硬实时控制 ISR 抢占优先级高于 `SysTick`（防 `1 ms` 滴答抢占拉高 `DWT` 单次 WCET 峰）。