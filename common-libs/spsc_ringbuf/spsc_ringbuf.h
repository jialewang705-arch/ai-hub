#ifndef SPSC_RINGBUF_H
#define SPSC_RINGBUF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 单生产者-单消费者 (SPSC) 无锁字节环形缓冲区
 * @note  专为嵌入式“ISR/DMA 生产 -> 主循环/单任务消费”场景设计：
 *        - 零动态内存分配（调用方传入静态数组，容量必须为 2 的整数次幂，如 64/128/256/512）
 *        - 零平台头文件耦合，100% 兼容 C11/C99 及宿主机单元测试
 *        - 若用于多生产者或多消费者，外层必须额外加锁或关中断保护
 */
typedef struct {
    uint8_t       *buf;   /**< 外部静态分配的数据存储区 */
    uint32_t       mask;  /**< 容量掩码 (capacity - 1) */
    volatile uint32_t head; /**< 写索引（仅生产者修改，单调递增自然回绕） */
    volatile uint32_t tail; /**< 读索引（仅消费者修改，单调递增自然回绕） */
} spsc_ringbuf_t;

/**
 * @brief 初始化环形缓冲区
 * @param rb       环形缓冲区实例指针
 * @param storage  静态字节数组首地址
 * @param capacity 数组总字节长度（必须 >= 2 且为 2 的幂：`(capacity & (capacity - 1)) == 0`）
 * @return true 初始化成功；false 参数非法或容量非 2 的幂
 */
bool spsc_ringbuf_init(spsc_ringbuf_t *rb, uint8_t *storage, uint32_t capacity);

/** @brief 重置清空缓冲区（仅在无并发读写或已暂停生产者时调用） */
void spsc_ringbuf_reset(spsc_ringbuf_t *rb);

/** @brief 获取当前可读字节数 */
uint32_t spsc_ringbuf_readable(const spsc_ringbuf_t *rb);

/** @brief 获取当前剩余可写字节数 */
uint32_t spsc_ringbuf_writable(const spsc_ringbuf_t *rb);

/**
 * @brief 批量写入数据（仅单生产者调用，如 UART/SPI ISR）
 * @return 实际成功写入的字节数（空间不足时仅写入剩余可用空间，绝不越界覆盖未读数据）
 */
uint32_t spsc_ringbuf_write(spsc_ringbuf_t *rb, const uint8_t *data, uint32_t len);

/**
 * @brief 批量读取并消费数据（仅单消费者调用，如协议解析任务）
 * @return 实际读取出的字节数
 */
uint32_t spsc_ringbuf_read(spsc_ringbuf_t *rb, uint8_t *out, uint32_t max_len);

/**
 * @brief 窥视数据但不移动读指针（用于帧头帧长校验，不够一帧时暂不消费）
 * @return 实际复制出的字节数
 */
uint32_t spsc_ringbuf_peek(const spsc_ringbuf_t *rb, uint8_t *out, uint32_t len);

/** @brief 丢弃指定字节数（常与 peek 配合，帧校验通过后一次性前进读指针） */
uint32_t spsc_ringbuf_skip(spsc_ringbuf_t *rb, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* SPSC_RINGBUF_H */
