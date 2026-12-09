---
tags: [stm32g4, adc, clock, eoc, ovr, polling]
status: verified
verified_on: 2026-12-09 (STM32G431RBT6 @ 170 MHz + ARM-GCC 14.2.1)
summary: STM32G4 170 MHz 下 fADC<=60 MHz 须用 SYNC_PCLK_DIV4，配合 EOC_SINGLE_CONV、OVR 清理与无条件 HAL_ADC_Stop 轮询多通道。
---

# STM32G4 ADC 时钟上限与无 DMA 多通道轮询范式

## 1. 适用场景 / 触发症状
- 从 F1/F4 或 16 MHz HSI 工程迁移到 STM32G4 @ `170 MHz` 时，沿用 `PCLK_DIV2` 导致 ADC 超频（`85 MHz > 60 MHz`）。
- 多通道规则扫描未开 DMA 时，`DR` 读丢前序通道，或单次超时后 ADC 卡在转换态无法恢复。

## 2. 根本原因 / 架构原理
- STM32G4 ADC 手册规定 `fADC <= 60 MHz`；`170 MHz` 主频须选 `ADC_CLOCK_SYNC_PCLK_DIV4`（`42.5 MHz`）。
- 多规则通道共用单个 `DR` 寄存器：`EOCSelection` 必须选 `ADC_EOC_SINGLE_CONV`，逐通道置位 `EOC` 取数，否则前序 Rank 被覆盖。

## 3. 标准解法 / 最小参考范式
```c
__HAL_ADC_CLEAR_FLAG(&hadc1, ADC_FLAG_OVR);
if (HAL_ADC_Start(&hadc1) != HAL_OK) { return HAL_IF_ERR_IO; }
for (uint32_t i = 0U; i < N_RANKS; i++) {
    if (HAL_ADC_PollForConversion(&hadc1, 10U) != HAL_OK) { err = HAL_IF_ERR_TIMEOUT; break; }
    ranks[i] = (uint16_t)HAL_ADC_GetValue(&hadc1);
}
if ((err == HAL_IF_OK) && (__HAL_ADC_GET_FLAG(&hadc1, ADC_FLAG_OVR) != RESET)) {
    __HAL_ADC_CLEAR_FLAG(&hadc1, ADC_FLAG_OVR); err = HAL_IF_ERR_OVERFLOW;
}
(void)HAL_ADC_Stop(&hadc1); /* 无论成功、超时还是溢出，退出前无条件停止 */
```

## 4. 核查要点 (Checklist)
- [ ] 采样前对每颗 ADC 执行一次 `HAL_ADCEx_Calibration_Start(&hadc, ADC_SINGLE_ENDED)`。
- [ ] 高阻分压通道（如 `VBUS`）配合 `640.5 Cycles` 长采样时间；低速诊断轮询严禁放进高频电机控制中断。
