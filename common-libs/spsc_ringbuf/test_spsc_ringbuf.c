#include "spsc_ringbuf.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/**
 * @brief 零依赖宿主机自检单元测试（可直接用 gcc/clang/cl 编译验证：gcc spsc_ringbuf.c test_spsc_ringbuf.c -o test_rb && ./test_rb）
 */
int main(void)
{
    uint8_t storage[8];
    spsc_ringbuf_t rb;

    /* 1. 非法参数与非 2 的幂次容量拦截测试 */
    assert(!spsc_ringbuf_init(NULL, storage, 8));
    assert(!spsc_ringbuf_init(&rb, storage, 6));
    assert(spsc_ringbuf_init(&rb, storage, sizeof(storage)));
    assert(spsc_ringbuf_readable(&rb) == 0U);
    assert(spsc_ringbuf_writable(&rb) == 8U);

    /* 2. 满容量写入与防溢出截断测试（利用无符号差值可存满全部 8 字节） */
    const uint8_t tx1[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    assert(spsc_ringbuf_write(&rb, tx1, 10U) == 8U);
    assert(spsc_ringbuf_writable(&rb) == 0U);
    assert(spsc_ringbuf_readable(&rb) == 8U);

    /* 3. Peek + Skip + 跨数组尾部折返（Wrap-around）读写测试 */
    uint8_t rx[8] = {0};
    assert(spsc_ringbuf_peek(&rb, rx, 5U) == 5U);
    assert(spsc_ringbuf_readable(&rb) == 8U); /* Peek 不消耗数据 */
    assert(spsc_ringbuf_skip(&rb, 5U) == 5U); /* 消费前 5 字节，剩余 {6,7,8} */

    const uint8_t tx2[4] = {11, 12, 13, 14};
    assert(spsc_ringbuf_write(&rb, tx2, 4U) == 4U); /* 跨越索引 7->0 折返写入 */
    assert(spsc_ringbuf_read(&rb, rx, 7U) == 7U);

    const uint8_t expected[7] = {6, 7, 8, 11, 12, 13, 14};
    assert(memcmp(rx, expected, 7U) == 0);

    /* 4. 模拟 uint32_t 32位索引接近最大值时的自然溢出回绕安全测试 */
    rb.head = 0xFFFFFFFEU;
    rb.tail = 0xFFFFFFFEU;
    assert(spsc_ringbuf_write(&rb, tx2, 4U) == 4U); /* head 回绕为 0x00000002U */
    assert(spsc_ringbuf_readable(&rb) == 4U);
    memset(rx, 0, sizeof(rx));
    assert(spsc_ringbuf_read(&rb, rx, 4U) == 4U);  /* tail 同步回绕为 0x00000002U */
    assert(memcmp(rx, tx2, 4U) == 0);
    assert(spsc_ringbuf_readable(&rb) == 0U);

    printf("[PASS] All spsc_ringbuf boundary & wrap-around tests passed!\n");
    return 0;
}
