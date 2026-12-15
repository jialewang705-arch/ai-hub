---
tags: [foc, motor-id, rl-identification, imc, square-wave, phase-bin, atanh]
status: verified
verified_on: 2026-12-15 (STM32G431RB + STSPIN830 + 2804 电机 20 kHz FOC)
summary: 在线辨识电感须用多周期相位分箱同步平均消除 PWM/ADC 拍延迟与噪声，并用精确 atanh 反演与母线电压归一化 IMC 整定电流环
---

# 高频方波相位分箱在线 R/L 辨识与 IMC 电流环整定

## 1. 适用场景 / 触发症状
- 静止 d 轴高频方波测电机相电感 `L_s` 时，若按单拍固定点采样或用线性 `V/(di/dt)` 近似，受 1~2 拍 PWM 影子寄存器延迟与大相阻压降影响，测值偏差 >30%。

## 2. 根本原因 / 架构原理
- RL 回路在方波 `V_inj` 激励下稳态峰峰值满足 `I_pp/2 = (V_inj/R_s) * tanh(R_s * T_half / (2 * L_s))`；当 `R_s * T_half / (2 * L_s)` 不可忽略时线性斜率法严重偏大。
- 对周期 `N` 拍（如 `N=8`, 2.5 kHz @ 20 kHz）做 `M` 周期相位分箱累加，对任意整数拍管线延迟均具移不变性，直接取 `max(bin)-min(bin)` 得精确 `I_pp` 且降噪 `sqrt(M)` 倍。

## 3. 标准解法 / 最小参考范式
```c
/* 1. 20 kHz ISR 内：先预热 40 周期，再连续 256 周期按相位 phase = tick & 7 分箱累加 */
bin_sum[tick & 7U] += (int64_t)id_meas_ma;  bin_cnt[tick & 7U]++;
/* 2. 结算（仅在采集结束单次执行）：8 桶均值极差 -> x = I_pp*R_s/(2*V_inj) -> 32 点 Q12 atanh 查表反解 L_s */
uint64_t den = (uint64_t)vinj_mv * 1000ULL;
x_q12 = (uint32_t)(((uint64_t)ipp_ma * rs_mohm * 2048ULL + den / 2ULL) / den);
u_q12 = atanh_q12_lut(x_q12);
ls_uh = ((uint64_t)rs_mohm * T_half_us * 4096ULL + u_q12 * 1000ULL) / (u_q12 * 2000ULL);
/* 3. IMC 极点对消整定（区分连续与离散 Ts，防漏乘 Ts 爆环）：Kp = 2*pi*fc*Ls, Ki_step = 2*pi*fc*Rs*Ts */
```

## 4. 核查要点 (Checklist)
- [ ] 辨识 `R_s` 必须用两档直流电流差分 `Delta_V / Delta_I` 抵消死区与管压降，且仅在 d 轴锁相静止完成。
- [ ] 电流环输出叠加实时 `V_bus_nom / V_bus_meas` 前馈补偿，保障电池/电源跌压时 IMC 带宽不变。