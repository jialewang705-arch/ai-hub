#include "spsc_ringbuf.h"
#include <string.h>

/* 跨编译器轻量内存屏障适配：确保数据写入/读取完成后再更新索引，兼容 ArmClang(AC6)/GCC/MSVC */
#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
    #define SPSC_MEM_BARRIER() __builtin_arm_dmb(0xF)
#elif defined(__GNUC__) || defined(__clang__)
    #define SPSC_MEM_BARRIER() __sync_synchronize()
#elif defined(_MSC_VER)
    #include <intrin.h>
    #define SPSC_MEM_BARRIER() _ReadWriteBarrier()
#else
    #define SPSC_MEM_BARRIER() do {} while (0)
#endif

static uint32_t min_u32(uint32_t a, uint32_t b)
{
    return (a < b) ? a : b;
}

bool spsc_ringbuf_init(spsc_ringbuf_t *rb, uint8_t *storage, uint32_t capacity)
{
    if ((rb == NULL) || (storage == NULL) || (capacity < 2U)) {
        return false;
    }
    if ((capacity & (capacity - 1U)) != 0U) {
        return false; /* 强制 2 的幂次，保证 uint32_t 自然溢出回绕时无需取模且满空无歧义 */
    }
    rb->buf  = storage;
    rb->mask = capacity - 1U;
    rb->head = 0U;
    rb->tail = 0U;
    return true;
}

void spsc_ringbuf_reset(spsc_ringbuf_t *rb)
{
    if (rb != NULL) {
        rb->head = 0U;
        rb->tail = 0U;
    }
}

uint32_t spsc_ringbuf_readable(const spsc_ringbuf_t *rb)
{
    return (uint32_t)(rb->head - rb->tail);
}

uint32_t spsc_ringbuf_writable(const spsc_ringbuf_t *rb)
{
    uint32_t capacity = rb->mask + 1U;
    return capacity - (uint32_t)(rb->head - rb->tail);
}

uint32_t spsc_ringbuf_write(spsc_ringbuf_t *rb, const uint8_t *data, uint32_t len)
{
    if ((rb == NULL) || (data == NULL) || (len == 0U)) {
        return 0U;
    }

    uint32_t head     = rb->head;
    uint32_t tail     = rb->tail;
    uint32_t capacity = rb->mask + 1U;
    uint32_t free_sz  = capacity - (uint32_t)(head - tail);
    uint32_t to_write = min_u32(len, free_sz);

    if (to_write == 0U) {
        return 0U;
    }

    uint32_t offset      = head & rb->mask;
    uint32_t first_chunk = min_u32(to_write, capacity - offset);

    memcpy(&rb->buf[offset], data, first_chunk);
    if (to_write > first_chunk) {
        memcpy(&rb->buf[0], &data[first_chunk], to_write - first_chunk);
    }

    SPSC_MEM_BARRIER(); /* 确保缓冲区字节落盘后再推进 head 对消费者可见 */
    rb->head = head + to_write;
    return to_write;
}

uint32_t spsc_ringbuf_peek(const spsc_ringbuf_t *rb, uint8_t *out, uint32_t len)
{
    if ((rb == NULL) || (out == NULL) || (len == 0U)) {
        return 0U;
    }

    uint32_t head      = rb->head;
    uint32_t tail      = rb->tail;
    uint32_t avail     = (uint32_t)(head - tail);
    uint32_t to_read   = min_u32(len, avail);

    if (to_read == 0U) {
        return 0U;
    }

    SPSC_MEM_BARRIER();
    uint32_t capacity    = rb->mask + 1U;
    uint32_t offset      = tail & rb->mask;
    uint32_t first_chunk = min_u32(to_read, capacity - offset);

    memcpy(out, &rb->buf[offset], first_chunk);
    if (to_read > first_chunk) {
        memcpy(&out[first_chunk], &rb->buf[0], to_read - first_chunk);
    }
    return to_read;
}

uint32_t spsc_ringbuf_skip(spsc_ringbuf_t *rb, uint32_t len)
{
    if ((rb == NULL) || (len == 0U)) {
        return 0U;
    }
    uint32_t avail   = (uint32_t)(rb->head - rb->tail);
    uint32_t to_skip = min_u32(len, avail);
    SPSC_MEM_BARRIER();
    rb->tail += to_skip;
    return to_skip;
}

uint32_t spsc_ringbuf_read(spsc_ringbuf_t *rb, uint8_t *out, uint32_t max_len)
{
    uint32_t n = spsc_ringbuf_peek(rb, out, max_len);
    if (n > 0U) {
        SPSC_MEM_BARRIER();
        rb->tail += n;
    }
    return n;
}
