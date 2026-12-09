---
tags: [c, statistics, variance, uint64, isqrt, embedded]
status: verified
verified_on: 2026-12-09 (WinLibs GCC 16.1 + ARM-GCC 14.2.1)
summary: 用 uint64_t 纯整数恒等式 (n*sumsq - sum^2) / n^2 计算窗口方差，彻底避开均值截断与 float 大数吃小数坑。
---

# `uint64_t` 无浮点精确窗口方差范式

## 1. 适用场景 / 触发症状
- 嵌入式采样窗口需算标准差 `sigma`，用 `(sumsq - n*mean^2)/n` 因整数均值截断或 `float` 7 位精度丢失导致 `sigma` 虚高甚至负方差。

## 2. 根本原因 / 架构原理
- 1000 点 12-bit 采样平方和已达 `10^9 ~ 10^10` 量级，单精度 `float` 仅约 7 位有效数字，“大数吃小数”失真严重；先整除求 `mean` 亦会引入 `0.5^2` 截断误差。
- 改为 64 位精确恒等式 `sigma^2 = (n*sumsq - sum^2) / n^2 = q + r/n^2`，配合整数开方 `s = isqrt(q)` 与四舍五入判据 `(q - s^2) + r/n^2 >= s + 0.25`。

## 3. 标准解法 / 最小参考范式
```c
uint64_t num = (uint64_t)n * sumsq - (uint64_t)sum * (uint64_t)sum;
uint64_t den = (uint64_t)n * (uint64_t)n;
uint64_t q = num / den, r = num % den;
uint32_t s = isqrt_u32((uint32_t)q);
uint64_t dq = q - (uint64_t)s * (uint64_t)s;
if ((dq > s) || ((dq == s) && (r >= (den + 3ULL) / 4ULL))) { s++; }
```

## 4. 不溢出充要红线 (Checklist)
- [ ] **不溢出充要条件**：必须满足 `n * x_max <= UINT32_MAX`（且 `n^2 * x_max^2 <= UINT64_MAX`）：12-bit（`4095`）支持 `n <= 104万`，16-bit（`65535`）支持 `n <= 65537`。
- [ ] **高位宽信号平移**：若用于 **24-bit ADC 或 32-bit 编码器**，必须先减去首样本基准 `x0` 做平移（`d_i = x_i - x0`）后再累加 `sum` 与 `sumsq`。
