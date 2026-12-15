---
tags: [stm32, cmake, arm-gcc, isr, performance, optimization, int64]
status: verified
verified_on: 2026-12-15 (STM32G431RB @ 170 MHz + Ninja/CMake Debug -O0)
summary: 20 kHz 等高频 ISR 在 Debug(-O0) 下严禁调用 64 位软件除法，应改用 32 位移位/UDIV 并通过 CMake 单文件 -O2 编译热点
---

# 高频控制 ISR 在 Debug (-O0) 下的 CPU 饥饿治理

## 1. 适用场景 / 触发症状
- CMake `Debug` 模式默认全局 `-O0`；当启用 `20 kHz (50 us)` 等高优先级控制中断后，串口接收失灵、主循环疑似卡死，硬件却无 HardFault。

## 2. 根本原因 / 架构原理
- Cortex-M4 仅有 32 位硬件 `SDIV/UDIV`；表达式中任何 `int64_t / int64_t` 在 `-O0` 下都会调用软件库 `__aeabi_ldivmod`（单次百余周期），十余次即可撑爆 `50 us` 周期，持续抢占低优先级主循环与串口中断。

## 3. 标准解法 / 最小参考范式
```cmake
# User/user_sources.cmake：保持全局可调试性的同时，仅对硬实时热点源文件开启 -O2
set_source_files_properties(
    ${CMAKE_CURRENT_LIST_DIR}/app/app_foc_current.c
    ${CMAKE_CURRENT_LIST_DIR}/bsp/bsp_foc_adc_tim1.c
    PROPERTIES COMPILE_OPTIONS "-O2"
)
```
```c
/* 热路径优先使用 32 位原生移位或硬件 UDIV，仅极端超限回退 64 位 */
uint32_t round_th = (den >> 1U) + (den & 1U);
uint32_t q32 = ((mag32 * gain_num) + round_th) / den; /* 单条 UDIV */
```

## 4. 核查要点 (Checklist)
- [ ] `.map` 或反汇编检查 `ADC/TIM` 高频 ISR 内无 `__aeabi_ldivmod` / `__aeabi_uldivmod` 调用。
- [ ] 核对热路径乘积 `mag32 * gain_num + round_th` 严格不超 `UINT32_MAX`。
