#include "crc16.h"

#include <stddef.h>

#define CRC16_CCITT_POLY 0x1021U
#define CRC16_CCITT_INIT 0xFFFFU
#define CRC16_MSB_MASK 0x8000U
#define CRC16_BYTE_MSB_MASK 0x80U
#define CRC16_BITS_PER_BYTE 8U

static uint16_t crc16_step_byte(uint16_t crc_value, uint8_t new_byte) {
    uint16_t computed = crc_value;
    uint32_t bit = 0U;

    for (bit = 0U; bit < CRC16_BITS_PER_BYTE; bit++) {
        uint16_t crc_msb = (uint16_t)((computed & CRC16_MSB_MASK) >> 8U);
        uint16_t data_msb = (uint16_t)(new_byte & CRC16_BYTE_MSB_MASK);
        if ((crc_msb ^ data_msb) != 0U) {
            computed = (uint16_t)((uint16_t)(computed << 1U) ^ CRC16_CCITT_POLY);
        } else {
            computed = (uint16_t)(computed << 1U);
        }
        new_byte = (uint8_t)(new_byte << 1U);
    }

    return computed;
}

uint16_t calculate_crc16_checksum(const uint8_t data_octets[],
                                  uint32_t number_of_octets) {
    uint16_t crc = CRC16_CCITT_INIT;
    uint32_t idx = 0U;

    if (data_octets != NULL) {
        for (idx = 0U; idx < number_of_octets; idx++) {
            crc = crc16_step_byte(crc, data_octets[idx]);
        }
    }

    return crc;
}
