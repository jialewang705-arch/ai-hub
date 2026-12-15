---
tags: [stm32, tim1, center-aligned, lowside-shunt, adc, trgo, pwm]
status: verified
verified_on: 2026-12-15 (STM32G431RB + STSPIN830 + arm-none-eabi-gcc 14.2.1)
summary: 中央对齐 PWM1 高有效低边采样时下管全导通窗中心在 CNT=ARR（非 0），须用内部 CH4(PWM2)->TRGO2 触发注入采样并主动对齐初值 CCR
---

# 中央对齐 PWM 低边采样同步窗与 CubeMX 初值覆写

## 1. 适用场景 / 触发症状
- 三相逆变桥低边电流采样配置为 `TIMx CENTERALIGNED1 + PWM1 + OCPolarity HIGH`。
- 若按惯性在 `CNT=0` 触发 ADC 或依赖异步均值采样，会读到全上管导通期或占空比加权失真值。

## 2. 根本原因 / 架构原理
- `PWM1 + HIGH` 下，`CNT < CCRx` 输出高电平开**上管**；`CNT > CCRx` 输出低电平开**下管（采样电阻通路）**。
- 因此三相下管同时导通的中心点严格落在计数波峰 **`CNT = ARR`**（而非波谷 `CNT = 0`）。
- 部分 CubeMX 生成代码中不同通道默认 `Pulse` 不一致（如 `CH3=0`），上电前须强制全部对齐中点。

## 3. 标准解法 / 最小参考范式
```c
/* 初始化关断态强制三相同步中点，并配置内部 CH4(PWM2, CCR4≈ARR-15) -> TRGO2 上升沿触发 ADC 注入 */
__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, arr / 2U);
__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, arr / 2U);
__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, arr / 2U);
__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, arr - 15U); /* PWM2: CNT>=CCR4 转高电平 */
htim1.Instance->EGR = TIM_EGR_UG;
/* TIM1 CR2.MMS2 设为 TIM_TRGO2_OC4REF（保持 CC4E=0 不驱动外部 PA11 引脚），ADC 注入触发源选 ADC_EXTERNALTRIGINJEC_T1_TRGO2 上升沿 */
```

## 4. 核查要点 (Checklist)
- [ ] 根据相电流最大占空比计算 `[CCRx_max, ARR]` 上下行总窗口宽，确保大于 `ADC 注入总转换时间`。
- [ ] 先关闭 `MOE` 与全部 `CCxE` 再重写 `CCR1..3` 与 `UG`，避免上电毛刺直通。
