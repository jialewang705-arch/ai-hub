---
tags: [c, fixed-point, rounding, hysteresis, calibration, fail-safe]
status: verified
verified_on: 2026-12-14 (C11, ARM-GCC 14.2.1 & Host GCC -Werror)
summary: 禁用浮点时的纯整数定点数缩放（uint64_t 奇偶通用半值舍入、双向对称、INT32_MIN 防 UB）与 calibrated 门控 + 施密特滞回监控标准范式
---
# 无浮点定点数双向舍入缩放与滞回监控范式

## 1. 适用场景 / 触发症状
- `User/app` 禁用浮点下将 ADC 原始码/毫伏换算为物理量：易出现 `32` 位乘法溢出、负数向零截断不对称、`INT32_MIN` 取反 UB，及边界 `1~2 LSB` 噪声导致故障标志频繁抖动。

## 2. 根本原因 / 架构原理
- `(prod + den / 2) / den` 在大数场景可能加爆且对负数舍入不对称；单阈值比较无法免疫 ADC 末位噪声。

## 3. 标准解法 / 最小参考范式
```c
static inline int32_t scale_round_sym_i32(int32_t diff, uint32_t gain_num, uint32_t den) {
    if (den == 0U) { return 0; }
    bool is_neg = (diff < 0);
    uint64_t mag = is_neg ? (uint64_t)(-(int64_t)diff) : (uint64_t)diff; /* int32 升 int64 取反零 UB */
    uint64_t prod = mag * (uint64_t)gain_num;
    uint64_t quot = prod / den, rem = prod % den;
    if (rem >= (den / 2U) + (den & 1U)) { quot += 1U; } /* 奇偶分母统一半值进位 */
    if (is_neg) { return (quot > (uint64_t)INT32_MAX) ? INT32_MIN : -(int32_t)quot; }
    return (quot > (uint64_t)INT32_MAX) ? INT32_MAX : (int32_t)quot;
}
```
- **开关门控与滞回**：`!calibrated || !zero_ready` 锁死 `UNCAL` 输出 0；`val > th` 进告警，须回落至 `<= th - hyst` 方恢复 `OK`。

## 4. 核查要点 (Checklist)
- [ ] 调用前须检查 `gain_num > 0`、`den > 0` 与 `oc > hyst`；若需无符号输出需单独按 `UINT32_MAX` 饱和
