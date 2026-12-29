#include "isocheck.h"

#define ISO_MODULUS 255U
#define ISO_BYTE_SHIFT 8U
#define ISO_MIN_VERIFY_LEN 2U

uint16_t calculate_iso_checksum(const uint8_t data_octets[],
                                uint32_t number_of_octets) {
    uint32_t c0 = 0U;
    uint32_t c1 = 0U;
    uint32_t ck1 = 0U;
    uint32_t ck2 = 0U;
    uint32_t i = 0U;
    uint16_t result = 0xFFFFU;

    if (data_octets != NULL) {
        for (i = 0U; i < number_of_octets; i++) {
            c0 = (c0 + (uint32_t)data_octets[i]) % ISO_MODULUS;
            c1 = (c1 + c0) % ISO_MODULUS;
        }
        ck1 = (ISO_MODULUS - ((c0 + c1) % ISO_MODULUS)) % ISO_MODULUS;
        ck2 = c1 % ISO_MODULUS;
        if (ck1 == 0U) {
            ck1 = ISO_MODULUS;
        }
        if (ck2 == 0U) {
            ck2 = ISO_MODULUS;
        }
        result = (uint16_t)((ck1 << ISO_BYTE_SHIFT) | ck2);
    }

    return result;
}

bool verify_iso_checksum(const uint8_t packet_octets[],
                         uint32_t total_octets) {
    bool valid = false;
    uint32_t c0 = 0U;
    uint32_t c1 = 0U;
    uint32_t i = 0U;

    if ((packet_octets != NULL) && (total_octets >= ISO_MIN_VERIFY_LEN)) {
        uint8_t ck1 = packet_octets[total_octets - 2U];
        uint8_t ck2 = packet_octets[total_octets - 1U];
        bool single_zero = ((ck1 == 0U) != (ck2 == 0U));

        if (!single_zero) {
            for (i = 0U; i < total_octets; i++) {
                c0 = (c0 + (uint32_t)packet_octets[i]) % ISO_MODULUS;
                c1 = (c1 + c0) % ISO_MODULUS;
            }
            valid = ((c0 == 0U) && (c1 == 0U));
        }
    }

    return valid;
}
