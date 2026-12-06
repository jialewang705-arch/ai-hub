#ifndef HAL_STATUS_H
#define HAL_STATUS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 平台无关统一返回码（严禁将 STM32 HAL_StatusTypeDef 直接暴露给 User/app 层）
 */
typedef enum {
    HAL_OK              = 0,   /**< 成功 */
    HAL_ERR_INVALID_ARG = -1,  /**< 空指针或参数越界 */
    HAL_ERR_TIMEOUT     = -2,  /**< 硬件等待超时 */
    HAL_ERR_BUSY        = -3,  /**< 总线或外设忙 */
    HAL_ERR_IO          = -4,  /**< 物理通信错误 (NACK / 帧错误 / 总线锁死) */
    HAL_ERR_CRC         = -5,  /**< 校验失败 */
    HAL_ERR_OVERFLOW    = -6,  /**< 缓冲区满溢出 */
    HAL_ERR_NOT_INIT    = -7   /**< 尚未初始化 */
} hal_err_t;

#ifdef __cplusplus
}
#endif

#endif /* HAL_STATUS_H */
