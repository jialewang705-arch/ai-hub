---
tags: [stm32, arm-gcc, newlib-nano, printf, int64, lld]
status: verified
verified_on: 2026-12-10 (STM32G431RBT6 + xPack arm-none-eabi-gcc 14.2.1 --specs=nano.specs)
summary: ARM-GCC --specs=nano.specs 裁剪了 %lld/%llu 支持，改用无 UB 纯 C 64 位整数转串函数避免静默乱码与 Flash 膨胀。
---

# ARM-GCC newlib-nano 下 64 位整数格式化（%lld 失效规避）

## 1. 适用场景 / 触发症状
- PC 宿主机单测 `snprintf("%lld", total)` 正常，但烧录到 STM32（链接 `--specs=nano.specs`）后串口输出字面量 `ld` 或后续参数错位。

## 2. 根本原因 / 架构原理
- `newlib-nano` 默认裁剪了 `printf/snprintf` 的 64 位整数（`%lld/%llu`）与浮点解析；切回完整 `newlib` 会使 Flash 暴涨约 20 KB。

## 3. 标准解法 / 最小参考范式
```c
static bool format_i64_dec(int64_t val, char *buf, size_t buf_size) {
    char rev[24]; size_t r = 0U, p = 0U; bool neg = (val < 0);
    uint64_t mag = neg ? (0ULL - (uint64_t)val) : (uint64_t)val; /* 规避 INT64_MIN 取反 UB */
    if ((buf == NULL) || (buf_size < 2U)) return false;
    do { rev[r++] = (char)('0' + (char)(mag % 10ULL)); mag /= 10ULL; } while (mag > 0ULL);
    if ((r + (neg ? 1U : 0U) + 1U) > buf_size) return false;
    if (neg) buf[p++] = '-';
    while (r > 0U) buf[p++] = rev[--r];
    buf[p] = '\0'; return true;
}
```

## 4. 核查要点 (Checklist)
- [ ] 目标板 `cmake` 含 `--specs=nano.specs` 时严禁在 `User/app/` 使用 `%lld/%llu`；单测须覆盖 `0`、`> INT32_MAX` 与 `INT64_MIN`。
