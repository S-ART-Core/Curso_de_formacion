#include "edac_mdpa.h"

#include <stddef.h>

/*
 * Máscaras exactas de paridad (Práctica 1, Euclid NISP ICU / SoC MDPA):
 *   CB0      = D0^D4^D6^D7^D8^D9^D11^D14^D17^D18^D19^D21^D26^D28^D29^D31
 *   CB1      = D0^D1^D2^D4^D6^D8^D10^D12^D16^D17^D18^D20^D22^D24^D26^D28
 *   Not(CB2) = D0^D3^D4^D7^D9^D10^D13^D15^D16^D19^D20^D23^D25^D26^D29^D31
 *   Not(CB3) = D0^D1^D5^D6^D7^D11^D12^D13^D16^D17^D21^D22^D23^D27^D28^D29
 *   CB4      = D2^D3^D4^D5^D6^D7^D14^D15^D18^D19^D20^D21^D22^D23^D30^D31
 *   CB5      = D8..D15 ^ D24..D31
 *   CB6      = D0..D7  ^ D24..D31
 */
#define EDAC_MASK_CB0 0xB42E4BD1U
#define EDAC_MASK_CB1 0x15571557U
#define EDAC_MASK_CB2 0xA699A699U
#define EDAC_MASK_CB3 0x38E338E3U
#define EDAC_MASK_CB4 0xC0FCC0FCU
#define EDAC_MASK_CB5 0xFF00FF00U
#define EDAC_MASK_CB6 0xFF0000FFU

static uint8_t parity32(uint32_t value) {
    uint32_t x = value;
    x ^= (x >> 16U);
    x ^= (x >> 8U);
    x ^= (x >> 4U);
    x ^= (x >> 2U);
    x ^= (x >> 1U);
    return (uint8_t)(x & 1U);
}

static uint8_t popcount7(uint8_t value) {
    uint8_t count = 0U;
    uint32_t bit = 0U;
    for (bit = 0U; bit < 7U; bit++) {
        count = (uint8_t)(count + ((value >> bit) & 1U));
    }
    return count;
}

uint8_t calculate_edac_checkbits(uint32_t word_value) {
    uint8_t cb0 = parity32(word_value & EDAC_MASK_CB0);
    uint8_t cb1 = parity32(word_value & EDAC_MASK_CB1);
    uint8_t cb2 = (uint8_t)(parity32(word_value & EDAC_MASK_CB2) ^ 1U);
    uint8_t cb3 = (uint8_t)(parity32(word_value & EDAC_MASK_CB3) ^ 1U);
    uint8_t cb4 = parity32(word_value & EDAC_MASK_CB4);
    uint8_t cb5 = parity32(word_value & EDAC_MASK_CB5);
    uint8_t cb6 = parity32(word_value & EDAC_MASK_CB6);

    return (uint8_t)((cb0 << 0U) | (cb1 << 1U) | (cb2 << 2U) | (cb3 << 3U) |
                     (cb4 << 4U) | (cb5 << 5U) | (cb6 << 6U));
}

edac_status_t edac_decode_word(uint32_t received_word,
                               uint8_t received_checkbits,
                               uint32_t *corrected_word,
                               uint8_t *syndrome_out) {
    uint8_t expected_cb = calculate_edac_checkbits(received_word);
    uint8_t syndrome = (uint8_t)((expected_cb ^ (received_checkbits & 0x7FU)) & 0x7FU);
    edac_status_t status = EDAC_STATUS_DOUBLE_UNCORRECTABLE;
    uint32_t fixed = received_word;

    if (syndrome == 0U) {
        status = EDAC_STATUS_NO_ERROR;
    } else if (popcount7(syndrome) == 1U) {
        status = EDAC_STATUS_SINGLE_PARITY_ERROR;
    } else {
        uint32_t bit = 0U;
        uint8_t cb_zero = calculate_edac_checkbits(0U);
        for (bit = 0U; bit < 32U; bit++) {
            uint8_t col_syn = (uint8_t)(calculate_edac_checkbits(1U << bit) ^ cb_zero);
            if (col_syn == syndrome) {
                fixed = received_word ^ (1U << bit);
                status = EDAC_STATUS_SINGLE_DATA_CORRECTED;
            }
        }
    }

    if (corrected_word != NULL) {
        *corrected_word = fixed;
    }
    if (syndrome_out != NULL) {
        *syndrome_out = syndrome;
    }

    return status;
}
