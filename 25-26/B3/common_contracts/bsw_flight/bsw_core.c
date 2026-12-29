#include "bsw_core.h"

#include <string.h>

#include "isocheck.h"

static uint16_t read_be16(const uint8_t *buf) {
    return (uint16_t)(((uint16_t)buf[0] << 8U) | (uint16_t)buf[1]);
}

static uint32_t read_be32(const uint8_t *buf) {
    return ((uint32_t)buf[0] << 24U) | ((uint32_t)buf[1] << 16U) |
           ((uint32_t)buf[2] << 8U) | (uint32_t)buf[3];
}

static bool bsw_addr_range_valid(uint32_t start_addr, uint32_t length) {
    bool valid = false;
    if ((length > 0U) && (start_addr >= BSW_RAM_BASE_ADDR)) {
        uint64_t end_addr = (uint64_t)start_addr + (uint64_t)length - 1ULL;
        valid = (end_addr <= (uint64_t)BSW_RAM_END_ADDR);
    }
    return valid;
}

static bool bsw_execute_tc62(bsw_state_t *bsw,
                             const uint8_t packet[],
                             uint32_t pkt_len) {
    bool ok = false;
    uint16_t load_len = read_be16(&packet[2]);
    uint32_t start_addr = read_be32(&packet[4]);
    uint32_t expected_len = BSW_TC_HEADER_BYTES + (uint32_t)load_len + BSW_TC_CHECKSUM_BYTES;

    if ((load_len >= BSW_TC62_MIN_LOAD) && (load_len <= BSW_TC62_MAX_LOAD) &&
        (pkt_len == expected_len) &&
        bsw_addr_range_valid(start_addr, (uint32_t)load_len) &&
        verify_iso_checksum(packet, pkt_len)) {
        uint32_t offset = start_addr - BSW_RAM_BASE_ADDR;
        bsw->accepted_tc_cnt++;
        (void)memcpy(&bsw->sim_ram[offset], &packet[BSW_TC_HEADER_BYTES], (size_t)load_len);
        bsw->executed_tc_cnt++;
        ok = true;
    }
    return ok;
}

static bool bsw_execute_tc69(bsw_state_t *bsw,
                             const uint8_t packet[],
                             uint32_t pkt_len) {
    bool ok = false;
    uint32_t check_len = (uint32_t)read_be16(&packet[2]);
    uint32_t start_addr = read_be32(&packet[4]);
    uint32_t expected_len = BSW_TC_HEADER_BYTES + BSW_TC_CHECKSUM_BYTES;

    if ((check_len >= BSW_TC69_MIN_CHECK) && (check_len <= BSW_TC69_MAX_CHECK) &&
        (pkt_len == expected_len) &&
        bsw_addr_range_valid(start_addr, check_len) &&
        verify_iso_checksum(packet, pkt_len)) {
        uint32_t offset = start_addr - BSW_RAM_BASE_ADDR;
        uint16_t ck = calculate_iso_checksum(&bsw->sim_ram[offset], check_len);
        bsw->accepted_tc_cnt++;
        if (bsw->generated_checksum_cnt < BSW_MAX_GENERATED_CHECKSUMS) {
            bsw->generated_checksums[bsw->generated_checksum_cnt] = ck;
            bsw->generated_checksum_cnt++;
        }
        bsw->executed_tc_cnt++;
        ok = true;
    }
    return ok;
}

void bsw_init(bsw_state_t *bsw) {
    if (bsw != NULL) {
        (void)memset(bsw, 0, sizeof(*bsw));
        tc_queue_init(&bsw->tc_queue);
    }
}

void bsw_sync_task_tick(bsw_state_t *bsw) {
    if (bsw != NULL) {
        if (bsw->comm_frame_cnt == (BSW_COMM_FRAMES_PER_SECOND - 1U)) {
            bsw->comm_frame_cnt = 0U;
            bsw->major_frame_cnt++;
        } else {
            bsw->comm_frame_cnt++;
        }
    }
}

bool bsw_receive_tc(bsw_state_t *bsw, const uint8_t packet[], uint32_t length) {
    bool inserted = false;
    if (bsw != NULL) {
        inserted = tc_queue_insert_item(&bsw->tc_queue, packet, length);
    }
    return inserted;
}

bool bsw_main_task_step(bsw_state_t *bsw) {
    bool processed = false;
    uint8_t packet[TC_QUEUE_ITEM_MAX_SIZE];
    uint32_t pkt_len = 0U;

    if ((bsw != NULL) && tc_queue_extract_item(&bsw->tc_queue, packet, &pkt_len)) {
        bool accepted = false;
        processed = true;
        if ((pkt_len >= (BSW_TC_HEADER_BYTES + BSW_TC_CHECKSUM_BYTES)) &&
            (packet[0] == BSW_SERVICE_MEMORY)) {
            if (packet[1] == BSW_SUBSERVICE_LOAD_RAM) {
                accepted = bsw_execute_tc62(bsw, packet, pkt_len);
            } else if (packet[1] == BSW_SUBSERVICE_CHECK_RAM) {
                accepted = bsw_execute_tc69(bsw, packet, pkt_len);
            }
        }
        if (!accepted) {
            bsw->rejected_tc_cnt++;
        }
    }
    return processed;
}

bool bsw_read_sim_ram(const bsw_state_t *bsw,
                      uint32_t logical_addr,
                      uint8_t out_buf[],
                      uint32_t length) {
    bool ok = false;
    if ((bsw != NULL) && (out_buf != NULL) && bsw_addr_range_valid(logical_addr, length)) {
        uint32_t offset = logical_addr - BSW_RAM_BASE_ADDR;
        (void)memcpy(out_buf, &bsw->sim_ram[offset], (size_t)length);
        ok = true;
    }
    return ok;
}
