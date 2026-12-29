/* Exhaustive mathematical verification of MDPA 32+7 EDAC:
 * - 0-bit (valid), 32 single data-bit, 7 single parity-bit,
 * - ALL 741 unordered 2-bit error pairs across the 39-bit codeword. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "edac_mdpa.h"

static void check_cond(int cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        exit(1);
    }
}

static uint32_t flip_codeword_bit(uint32_t word, uint8_t cb, uint32_t pos,
                                  uint32_t *out_w, uint8_t *out_cb) {
    *out_w = word;
    *out_cb = cb;
    if (pos < 32U) {
        *out_w ^= (1U << pos);
    } else {
        *out_cb ^= (uint8_t)(1U << (pos - 32U));
    }
    return 0U;
}

static void verify_word_exhaustive(uint32_t word) {
    uint8_t cb = calculate_edac_checkbits(word);
    uint32_t fixed = 0U;
    uint8_t syn = 0U;
    uint32_t i = 0U;
    uint32_t j = 0U;
    uint32_t pairs = 0U;

    check_cond((cb & 0x80U) == 0U, "MSB bit 7 must be 0");
    check_cond(edac_decode_word(word, cb, &fixed, &syn) == EDAC_STATUS_NO_ERROR, "valid codeword");
    check_cond((fixed == word) && (syn == 0U), "valid codeword unchanged");

    for (i = 0U; i < 32U; i++) {
        edac_status_t st = edac_decode_word(word ^ (1U << i), cb, &fixed, &syn);
        check_cond((st == EDAC_STATUS_SINGLE_DATA_CORRECTED) && (fixed == word), "single data error");
    }
    for (i = 0U; i < 7U; i++) {
        edac_status_t st = edac_decode_word(word, (uint8_t)(cb ^ (1U << i)), &fixed, &syn);
        check_cond((st == EDAC_STATUS_SINGLE_PARITY_ERROR) && (fixed == word), "single parity error");
    }
    for (i = 0U; i < 39U; i++) {
        for (j = i + 1U; j < 39U; j++) {
            uint32_t w1 = 0U;
            uint8_t cb1 = 0U;
            uint32_t w2 = 0U;
            uint8_t cb2 = 0U;
            (void)flip_codeword_bit(word, cb, i, &w1, &cb1);
            (void)flip_codeword_bit(w1, cb1, j, &w2, &cb2);
            edac_status_t st = edac_decode_word(w2, cb2, &fixed, &syn);
            check_cond(st == EDAC_STATUS_DOUBLE_UNCORRECTABLE, "double-bit error misclassified");
            check_cond(fixed == w2, "double-bit error must not alter data");
            pairs++;
        }
    }
    check_cond(pairs == 741U, "must test all 741 double-bit pairs");
}

int main(void) {
    static const uint32_t patterns[5] = {
        0x00000000U, 0xFFFFFFFFU, 0x5AA55AA5U, 0x12345678U, 0xA55AA55AU
    };
    uint32_t k = 0U;

    check_cond(calculate_edac_checkbits(0x00000000U) == 0x0CU, "CB(0) == 0x0C");
    for (k = 0U; k < 5U; k++) {
        verify_word_exhaustive(patterns[k]);
    }
    printf("PASS EDAC EXHAUSTIVE: 5 words x (1 valid + 32 data + 7 parity + 741 double-bit) = 3905/3905\n");
    return 0;
}
