---
tags: [cortex-m, stm32, dwt, cyccnt, isr, wcet, profiling]
status: verified
verified_on: 2026-12-15 (STM32G431RB @ 170 MHz Cortex-M4F + ARM-GCC 14.2.1)
summary: 用 Cortex-M 内置 DWT->CYCCNT 对高频 ISR 做单周期无侵入 WCET 剖析：ISR 内零除法累加，主循环仅屏蔽该路 IRQ 快照换算
---

# Cortex-M DWT->CYCCNT 高频 ISR 零侵入 WCET 剖析

## 1. 适用场景 / 触发症状
- 需量化 20 kHz 等高频硬实时中断的平均耗时、1 s 峰值与历史 WCET，但 `HAL_GetTick()` 分辨率仅 1 ms，且无法长期外接示波器看 IO 翻转。

## 2. 根本原因 / 架构原理
- Cortex-M3/M4/M7/M33 内置 32 位 `DWT->CYCCNT` 与主频同步递增（170 MHz 下 5.88 ns/tick），无符号减法天然免疫 32 位回绕。
- 必须先置位 `CoreDebug->DEMCR.TRCENA` 再开 `CYCCNTENA`；若在 ISR 内做 64 位除法会反噬实时性，且主循环读取多字段窗口必须原子快照。

## 3. 标准解法 / 最小参考范式
```c
CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
DWT->CYCCNT = 0U; DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; __DSB(); __ISB();
/* ISR 内首尾采样（零除法）：uint32_t dt = DWT->CYCCNT - t0; 仅累加 cnt/sum/max/wcet */
/* 主循环 1 Hz 快照：仅关目标 IRQ 避免阻塞更高优先级故障中断 */
NVIC_DisableIRQ(ADC1_2_IRQn); __DSB(); __ISB();
cnt = s_win_cnt; sum = s_win_sum; max_c = s_win_max; wcet_c = s_wcet_cyc;
s_win_cnt = 0U;  s_win_sum = 0ULL; s_win_max = 0U;
__DMB(); NVIC_EnableIRQ(ADC1_2_IRQn);
/* 主循环再做 (avg_c * 10000000ULL + cpu_hz/2) / cpu_hz 换算 0.1 us 与占空千分比 */
```

## 4. 核查要点 (Checklist)
- [ ] 实测确认断掉调试器冷上电后 `DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk` 仍为 1（不依赖 ST-LINK 激活）。
- [ ] 将记录函数纳入 `-O2` 并用 `objdump` 核验其零 `__aeabi_ldivmod` / 浮点指令。