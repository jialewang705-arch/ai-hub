---
tags: [stm32g4, flash, nvm, single-bank, ecc, crc32, dcache]
status: verified
verified_on: 2026-12-15 (STM32G431RB 128 KB 单 Bank + HAL + ARM-GCC 14.2.1)
summary: 单 Bank Flash 擦页会阻塞取指约 22 ms；须用双页 A/B 乒乓 + CRC32 + 停机低速联锁 + 链接符号末地址守护 + D-Cache 复位
---

# STM32G4 单 Bank 内部 Flash 掉电参数保存安全范式

## 1. 适用场景 / 触发症状
- 20 kHz 等实时控制工程在运行中调用内部 Flash 擦写，导致 PWM/中断停摆 ~22 ms、写后回读旧值，或固件体积增长后静默擦毁代码末尾。

## 2. 根本原因 / 架构原理
- 单 Bank Flash 擦页期间 CPU 无法从同 Bank 取指（RWW 不可用）；G4 按 8 字节双字带 ECC 编程，且 Flash D-Cache 不会因擦写自动失效。
- 无链接末地址守护时，`_sidata + (_edata - _sdata)` 超过 NVM 起始页会直接引发固件与参数页碰撞。

## 3. 标准解法 / 最小参考范式
```c
/* 1. 链接末地址运行期守护（固件 .text+.rodata+.data 初值严禁跨入 Slot0） */
extern const uint8_t _sidata[], _sdata[], _edata[];
static bool nvm_layout_safe(uint32_t slot0_addr) {
    uintptr_t fw_end = (uintptr_t)_sidata + ((uintptr_t)_edata - (uintptr_t)_sdata);
    return (fw_end >= 0x08000000UL) && (fw_end <= slot0_addr);
}
/* 2. 写前清错 + 8 B 双字编程 + 擦/写后必做 D-Cache 失效复位 */
__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_ALL_ERRORS);
HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, addr, dw64);
__HAL_FLASH_DATA_CACHE_DISABLE(); __HAL_FLASH_DATA_CACHE_RESET();
__HAL_FLASH_DATA_CACHE_ENABLE();  __DSB(); __ISB();
```

## 4. 核查要点 (Checklist)
- [ ] 业务层强制联锁：仅 `STOP/IDLE` 且转子/负载静止时允许擦写，双页 A/B 交替写入旧页不动。
- [ ] 建议链接脚本 `FLASH LENGTH` 同步扣减末尾双页（编译期拦截）+ 运行期 `nvm_layout_safe` 双重守护。
- [ ] 记录结构用 `_Static_assert(sizeof(rec) % 8 == 0)` 锁死无空洞，含 `magic/ver/seq` 与整包 CRC32。