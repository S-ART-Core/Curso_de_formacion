#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bsw_core.h"
#include "isocheck.h"

static uint32_t build_tc62(uint8_t out[],
                           uint32_t start_addr,
                           const uint8_t data[],
                           uint16_t len,
                           bool corrupt_ck) {
    out[0] = 6U;
    out[1] = 2U;
    out[2] = (uint8_t)(len >> 8U);
    out[3] = (uint8_t)(len & 0xFFU);
    out[4] = (uint8_t)(start_addr >> 24U);
    out[5] = (uint8_t)(start_addr >> 16U);
    out[6] = (uint8_t)(start_addr >> 8U);
    out[7] = (uint8_t)(start_addr & 0xFFU);
    if ((len > 0U) && (data != NULL)) {
        memcpy(&out[8], data, (size_t)len);
    }
    uint16_t ck = calculate_iso_checksum(out, 8U + (uint32_t)len);
    if (corrupt_ck) {
        ck ^= 0x00FFU;
    }
    out[8U + len] = (uint8_t)(ck >> 8U);
    out[9U + len] = (uint8_t)(ck & 0xFFU);
    return 10U + (uint32_t)len;
}

static uint32_t build_tc69(uint8_t out[],
                           uint32_t start_addr,
                           uint16_t len,
                           bool corrupt_ck) {
    out[0] = 6U;
    out[1] = 9U;
    out[2] = (uint8_t)(len >> 8U);
    out[3] = (uint8_t)(len & 0xFFU);
    out[4] = (uint8_t)(start_addr >> 24U);
    out[5] = (uint8_t)(start_addr >> 16U);
    out[6] = (uint8_t)(start_addr >> 8U);
    out[7] = (uint8_t)(start_addr & 0xFFU);
    uint16_t ck = calculate_iso_checksum(out, 8U);
    if (corrupt_ck) {
        ck ^= 0x00FFU;
    }
    out[8] = (uint8_t)(ck >> 8U);
    out[9] = (uint8_t)(ck & 0xFFU);
    return 10U;
}

static void fill_inc(uint8_t *buf, uint32_t len, uint8_t init) {
    uint32_t i = 0U;
    for (i = 0U; i < len; i++) {
        buf[i] = (uint8_t)(init + i);
    }
}

static void it_tcmd_090(void) {
    bsw_state_t *bsw = (bsw_state_t *)calloc(1U, sizeof(*bsw));
    assert(bsw != NULL);
    bsw_init(bsw);

    uint8_t pkt[TC_QUEUE_ITEM_MAX_SIZE];
    uint8_t data[1000];
    uint32_t tick = 0U;

    /* Simular 10 segundos (500 ticks de 20 ms); inyectar en MF=5, CF=10 */
    for (tick = 0U; tick < 500U; tick++) {
        bsw_sync_task_tick(bsw);
        if ((bsw->major_frame_cnt == 5U) && (bsw->comm_frame_cnt == 10U)) {
            uint32_t len = 0U;
            fill_inc(data, 992U, 0x00U);
            len = build_tc62(pkt, 0x20040000U, data, 992U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data, 992U, 0x80U);
            len = build_tc62(pkt, 0x20040400U, data, 992U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            uint8_t b3[3] = {0xBEU, 0xBAU, 0xCAU};
            len = build_tc62(pkt, 0x20040803U, b3, 3U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data, 993U, 0xFFU);
            len = build_tc62(pkt, 0x20040000U, data, 993U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            len = build_tc62(pkt, 0x20040000U, data, 0U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data, 5U, 0x10U);
            len = build_tc62(pkt, 0x2007FFFCU, data, 5U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data, 992U, 0x00U);
            len = build_tc62(pkt, 0x1FFFFF00U, data, 992U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data, 992U, 0x02U);
            len = build_tc62(pkt, 0x20040000U, data, 992U, true);
            assert(bsw_receive_tc(bsw, pkt, len));
        }
        while (bsw_main_task_step(bsw)) {
        }
    }

    assert(bsw->major_frame_cnt == 10U);
    assert(bsw->comm_frame_cnt == 0U);
    assert(bsw->accepted_tc_cnt == 3U);
    assert(bsw->rejected_tc_cnt == 5U);
    assert(bsw->executed_tc_cnt == 3U);

    uint8_t check[992];
    assert(bsw_read_sim_ram(bsw, 0x20040000U, check, 992U));
    fill_inc(data, 992U, 0x00U);
    assert(memcmp(check, data, 992U) == 0);

    assert(bsw_read_sim_ram(bsw, 0x20040400U, check, 992U));
    fill_inc(data, 992U, 0x80U);
    assert(memcmp(check, data, 992U) == 0);

    uint8_t b3_got[3] = {0};
    assert(bsw_read_sim_ram(bsw, 0x20040803U, b3_got, 3U));
    assert(b3_got[0] == 0xBEU && b3_got[1] == 0xBAU && b3_got[2] == 0xCAU);

    printf("PASS IT-TCMD-090 (accepted=3, rejected=5, executed=3)\n");
    free(bsw);
}

static void it_tcmd_110(void) {
    bsw_state_t *bsw = (bsw_state_t *)calloc(1U, sizeof(*bsw));
    assert(bsw != NULL);
    bsw_init(bsw);

    uint8_t pkt[TC_QUEUE_ITEM_MAX_SIZE];
    uint8_t data64[64];
    uint32_t tick = 0U;

    for (tick = 0U; tick < 500U; tick++) {
        bsw_sync_task_tick(bsw);
        if ((bsw->major_frame_cnt == 3U) && (bsw->comm_frame_cnt == 40U)) {
            static const uint8_t pat13[13] = {
                0x00U, 0x00U, 0x00U, 0xABU, 0xCDU, 0xEFU, 0x01U,
                0x14U, 0x56U, 0xF8U, 0x9AU, 0x00U, 0x01U
            };
            uint32_t len = build_tc62(pkt, 0x20040000U, pat13, 13U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            fill_inc(data64, 64U, 0x00U);
            len = build_tc62(pkt, 0x20040010U, data64, 64U, false);
            assert(bsw_receive_tc(bsw, pkt, len));

            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040000U, 3U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040003U, 4U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040007U, 6U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040010U, 64U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040000U, 0U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x2007FFFCU, 5U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x1FFFFF00U, 992U, false)));
            assert(bsw_receive_tc(bsw, pkt, build_tc69(pkt, 0x20040000U, 65535U, true)));
        }
        while (bsw_main_task_step(bsw)) {
        }
    }

    assert(bsw->accepted_tc_cnt == 6U);
    assert(bsw->rejected_tc_cnt == 4U);
    assert(bsw->executed_tc_cnt == 6U);
    assert(bsw->generated_checksum_cnt == 4U);
    assert(bsw->generated_checksums[0] == 0xFFFFU);
    assert(bsw->generated_checksums[1] == 0x9CF8U);
    assert(bsw->generated_checksums[2] == 0x24DCU);
    assert(bsw->generated_checksums[3] == 0xCC4BU);

    printf("PASS IT-TCMD-110 (accepted=6, rejected=4, checksums=0xFFFF,0x9CF8,0x24DC,0xCC4B)\n");
    free(bsw);
}

int main(void) {
    it_tcmd_090();
    it_tcmd_110();
    return 0;
}
