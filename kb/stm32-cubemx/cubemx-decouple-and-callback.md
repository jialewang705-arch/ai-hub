---
tags: [stm32, cubemx, hal, uart, dma, idle, ore]
status: verified
verified_on: 2026-12 (STM32F4/H7 HAL + Keil AC6 / CMake)
summary: CubeMX 单行入口解耦、串口不定长 ReceiveToIdle_DMA 接收及 ORE 溢出锁死恢复标准范式
---

# CubeMX 工程零侵入解耦与串口 DMA+IDLE 防锁死标准范式

## 1. 适用场景与解决痛点
1. 防止 CubeMX 重新点击 `Generate Code` 时覆盖用户代码或把 `Core/Src/main.c` 变成上千行大杂烩。
2. 解决 STM32 HAL 串口在强干扰或上电瞬间偶发 `ORE`（Overrun Error）帧错误后，DMA/中断接收彻底“失聪”不再触发回调的高频坑点。

## 2. 标准解法

### 2.1 `Core/Src/main.c` 唯一单点挂接（其余区域保持原生态）
```c
/* USER CODE BEGIN Includes */
#include "app_entry.h"
/* USER CODE END Includes */

/* 在 main() 完成所有 MX_xxx_Init() 之后： */
/* USER CODE BEGIN 2 */
app_entry(); /* 交出控制权，永不返回或在内部调度 */
/* USER CODE END 2 */
```

### 2.2 在 `User/bsp/bsp_uart.c` 中接管不定长 DMA 接收与错误自愈
优先使用 ST 新版 HAL 原生 API `HAL_UARTEx_ReceiveToIdle_DMA`（同时开启串口全局中断与 RX DMA，若无需半满中断务必关闭 `DMA_IT_HT`）：

```c
/* 注意：STM32F4 请确保 rx_dma_buf 不在 CCMRAM；STM32H7 需置于 D2 SRAM 并处理 Cache */
static uint8_t s_rx_dma_buf[128];

void bsp_uart_init(void) {
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, s_rx_dma_buf, sizeof(s_rx_dma_buf));
    __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT); /* 避免半满中断切割完整短帧 */
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == USART1) {
        spsc_ringbuf_write(&g_uart1_rx_rb, s_rx_dma_buf, Size); /* 零阻塞推入无锁缓冲 */
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, s_rx_dma_buf, sizeof(s_rx_dma_buf));
        __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
    }
}

/* 关键防坑：干扰引发 ORE/FE 错误时 HAL 会自动中止接收，必须在此清除并重启接收！ */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        __HAL_UART_CLEAR_OREFLAG(huart);
        HAL_UART_DMAStop(huart);
        bsp_uart_init();
    }
}
```

## 3. 新项目复用核查项
- [ ] CubeMX 中是否同时勾选了 `USARTx global interrupt` 与 `USARTx_RX` DMA（Normal 模式）？
- [ ] `s_rx_dma_buf` 所在内存段是否支持当前 DMA 控制器访问？
