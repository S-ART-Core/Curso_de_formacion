#include "crc16_test.h"

#include <string.h>

#include "clock_abstraction.h"
#include "clock_utils.h"
#include "crc16.h"
#include "mem_utils.h"

unsigned short crc16_test_1024(unsigned char byte_value) {
    uint8_t block[1024];
    (void)memset(block, (int)byte_value, sizeof(block));
    return (unsigned short)calculate_crc16_checksum(block, (uint32_t)sizeof(block));
}

void crc16_test_1024_measure_time(uint32_t *min_us_out, uint8_t *min_byte_out,
                                  uint32_t *max_us_out, uint8_t *max_byte_out) {
    uint32_t min_us = 0xFFFFFFFFU;
    uint32_t max_us = 0U;
    uint8_t min_b = 0U;
    uint8_t max_b = 0U;
    uint32_t b = 0U;

    for (b = 0U; b < 256U; b++) {
        uint32_t t0 = (uint32_t)clock_get_value();
        volatile unsigned short c = crc16_test_1024((unsigned char)b);
        uint32_t dt = b3_clock_elapsed_us(t0, (uint32_t)clock_get_value());
        (void)c;
        if (dt < min_us) {
            min_us = dt;
            min_b = (uint8_t)b;
        }
        if (dt > max_us) {
            max_us = dt;
            max_b = (uint8_t)b;
        }
    }
    if (min_us_out != NULL) { *min_us_out = min_us; }
    if (min_byte_out != NULL) { *min_byte_out = min_b; }
    if (max_us_out != NULL) { *max_us_out = max_us; }
    if (max_byte_out != NULL) { *max_byte_out = max_b; }
}

void crc16_test_check_area(unsigned int init_address,
                           unsigned int num_words,
                           unsigned short checksums[]) {
    uint32_t i = 0U;
    if (checksums != NULL) {
        for (i = 0U; i < (uint32_t)num_words; i++) {
            uint32_t w = 0U;
            uint8_t bytes[4] = {0U, 0U, 0U, 0U};
            if (mem_read_word(init_address + (4U * i), &w)) {
                (void)memcpy(bytes, &w, 4U);
                checksums[i] = (unsigned short)calculate_crc16_checksum(bytes, 4U);
            }
        }
    }
}

unsigned int crc16_test_check_area_measure_time(unsigned int init_address,
                                                unsigned int num_words) {
    static unsigned short scratch[4096];
    uint32_t n = (num_words <= 4096U) ? (uint32_t)num_words : 4096U;
    uint32_t t0 = (uint32_t)clock_get_value();
    crc16_test_check_area(init_address, n, scratch);
    return (unsigned int)b3_clock_elapsed_us(t0, (uint32_t)clock_get_value());
}
