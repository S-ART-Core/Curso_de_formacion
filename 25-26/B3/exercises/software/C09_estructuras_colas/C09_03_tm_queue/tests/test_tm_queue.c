#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "tm_queue.h"

static void fill_inc(uint8_t *buf, uint32_t len, uint8_t start) {
    uint32_t i = 0U;
    for (i = 0U; i < len; i++) {
        buf[i] = (uint8_t)(start + i);
    }
}

static void tm_queue_test_080(void) {
    t_tm_queue q;
    uint8_t sent[32];
    uint8_t recv[32];
    uint32_t rlen = 0U;
    uint32_t i = 0U;

    tm_queue_init(&q);
    fill_inc(sent, 32U, 0x80U);
    assert(!tm_queue_is_full(&q));
    for (i = 0U; i < 10U; i++) {
        assert(tm_queue_insert_item(&q, sent, 32U));
    }
    assert(tm_queue_is_full(&q));
    assert(tm_queue_extract_item(&q, recv, &rlen));
    assert(rlen == 32U);
    assert(!tm_queue_is_full(&q));
    printf("PASS TM_QUEUE_TEST_080\n");
}

static void tm_queue_test_090(void) {
    t_tm_queue q;
    uint8_t sent[32];
    uint8_t recv[32];
    uint32_t rlen = 0U;

    tm_queue_init(&q);
    fill_inc(sent, 32U, 0x90U);
    assert(tm_queue_is_empty(&q));
    assert(tm_queue_insert_item(&q, sent, 32U));
    assert(!tm_queue_is_empty(&q));
    assert(tm_queue_extract_item(&q, recv, &rlen));
    assert(rlen == 32U);
    assert(tm_queue_is_empty(&q));
    printf("PASS TM_QUEUE_TEST_090\n");
}

static void tm_queue_test_100(void) {
    t_tm_queue q;
    uint8_t sent[32];
    uint8_t recv[32];
    uint32_t rlen = 0U;
    uint32_t i = 0U;

    tm_queue_init(&q);
    fill_inc(sent, 32U, 0xA0U);
    assert(!tm_queue_is_more_than_half_full(&q));
    for (i = 0U; i < 5U; i++) {
        assert(tm_queue_insert_item(&q, sent, 32U));
    }
    assert(!tm_queue_is_more_than_half_full(&q));
    assert(tm_queue_insert_item(&q, sent, 32U));
    assert(tm_queue_is_more_than_half_full(&q));
    assert(tm_queue_extract_item(&q, recv, &rlen));
    assert(!tm_queue_is_more_than_half_full(&q));
    printf("PASS TM_QUEUE_TEST_100\n");
}

static void tm_queue_test_110(void) {
    t_tm_queue q;
    uint8_t sent[16][256];
    uint8_t recv[256];
    uint32_t rlen = 0U;
    uint32_t i = 0U;

    tm_queue_init(&q);
    for (i = 0U; i < 16U; i++) {
        fill_inc(sent[i], 256U, (uint8_t)(i * 0x10U));
    }
    for (i = 0U; i < 10U; i++) {
        assert(tm_queue_insert_item(&q, sent[i], 256U));
    }
    assert(!tm_queue_insert_item(&q, sent[10], 256U));
    assert(!tm_queue_insert_item(&q, sent[11], 256U));
    assert(tm_queue_is_full(&q));

    for (i = 0U; i < 10U; i++) {
        assert(tm_queue_extract_item(&q, recv, &rlen));
        assert(rlen == 256U);
        assert(memcmp(recv, sent[i], 256U) == 0);
    }
    for (i = 12U; i < 16U; i++) {
        assert(tm_queue_insert_item(&q, sent[i], 256U));
    }
    for (i = 12U; i < 16U; i++) {
        assert(tm_queue_extract_item(&q, recv, &rlen));
        assert(rlen == 256U);
        assert(memcmp(recv, sent[i], 256U) == 0);
    }
    assert(tm_queue_is_empty(&q));
    printf("PASS TM_QUEUE_TEST_110\n");
}

static void tm_queue_test_120(void) {
    t_tm_queue q;
    static uint8_t sent[20][1024];
    static uint8_t recv[1040];
    uint32_t rlen = 0U;
    uint32_t i = 0U;

    tm_queue_init(&q);
    for (i = 0U; i < 20U; i++) {
        fill_inc(sent[i], 1024U, (uint8_t)(i + 1U));
    }
    for (i = 0U; i < 10U; i++) {
        assert(tm_queue_insert_item(&q, sent[i], 1024U));
    }
    assert(tm_queue_is_full(&q));
    for (i = 0U; i < 10U; i++) {
        assert(tm_queue_extract_item(&q, recv, &rlen));
        assert(rlen == 1024U);
        assert(memcmp(recv, sent[i], 1024U) == 0);
    }
    assert(tm_queue_is_empty(&q));
    assert(!tm_queue_extract_item(&q, recv, &rlen));
    assert(rlen == 0U);
    for (i = 10U; i < 20U; i++) {
        assert(tm_queue_insert_item(&q, sent[i], 1024U));
    }
    for (i = 10U; i < 20U; i++) {
        assert(tm_queue_extract_item(&q, recv, &rlen));
        assert(rlen == 1024U);
        assert(memcmp(recv, sent[i], 1024U) == 0);
    }
    assert(tm_queue_is_empty(&q));

    /* Fronteras normativas TS-ICU-SW-RSC-010 (1040 B valido, 1041 B y 0 B invalidos) */
    assert(tm_queue_insert_item(&q, recv, 1040U));
    assert(!tm_queue_insert_item(&q, recv, 1041U));
    assert(!tm_queue_insert_item(&q, recv, 0U));
    assert(!tm_queue_insert_item(&q, NULL, 10U));

    /* Extraccion segura: bufer destino insuficiente no corrompe ni avanza indice */
    uint8_t small_buf[16];
    assert(!tm_queue_extract_item_safe(&q, small_buf, sizeof(small_buf), &rlen));
    assert(!tm_queue_is_empty(&q));
    assert(tm_queue_extract_item_safe(&q, recv, sizeof(recv), &rlen));
    assert(rlen == 1040U && tm_queue_is_empty(&q));
    printf("PASS TM_QUEUE_TEST_120 + SAFE_CAPACITY + BOUNDARIES\n");
}

int main(void) {
    tm_queue_test_080();
    tm_queue_test_090();
    tm_queue_test_100();
    tm_queue_test_110();
    tm_queue_test_120();
    return 0;
}
