#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "clock_abstraction.h"
#include "crc16.h"
#include "edac_mdpa.h"

#define SIM_RAM_WORDS 16384U /* 64 KiB simulados de forma segura en anfitrión */

static bool mem_fill_area_safe(uint32_t ram[],
                               uint32_t ram_words,
                               uint32_t init_word_idx,
                               uint32_t num_words,
                               uint32_t init_val) {
    bool ok = false;
    if ((ram != NULL) && (num_words > 0U) &&
        (init_word_idx <= ram_words) &&
        (num_words <= (ram_words - init_word_idx))) {
        uint32_t i = 0U;
        for (i = 0U; i < num_words; i++) {
            ram[init_word_idx + i] = init_val + i;
        }
        ok = true;
    }
    return ok;
}

static void test_crc16_and_256_values(void) {
    static const uint8_t std_check[] = "123456789";
    uint16_t check = calculate_crc16_checksum(std_check, 9U);
    assert(check == 0x29B1U);
    printf("PASS CRC16-CCITT-FALSE check(\"123456789\") = 0x%04X\n", (unsigned)check);

    /* Comprobación de wraparound de 32 bits */
    assert(b3_clock_elapsed_us(0xFFFFFFF0U, 0x00000010U) == 32U);
    assert(b3_clock_elapsed_us(0xFFFFFFFFU, 0x00000000U) == 1U);
    printf("PASS CLOCK 32-bit wraparound arithmetic\n");

    uint8_t block[1024];
    uint32_t min_us = 0xFFFFFFFFU;
    uint32_t max_us = 0U;
    uint8_t min_byte = 0U;
    uint8_t max_byte = 0U;
    uint32_t b = 0U;

    b3_clock_init();
    for (b = 0U; b < 256U; b++) {
        memset(block, (int)b, sizeof(block));
        uint32_t t0 = b3_clock_get_us();
        volatile uint16_t crc = calculate_crc16_checksum(block, (uint32_t)sizeof(block));
        uint32_t t1 = b3_clock_get_us();
        uint32_t dt = b3_clock_elapsed_us(t0, t1);
        (void)crc;
        if (dt < min_us) {
            min_us = dt;
            min_byte = (uint8_t)b;
        }
        if (dt > max_us) {
            max_us = dt;
            max_byte = (uint8_t)b;
        }
    }
    printf("PASS CRC16 256x1024B host timing: min=%u us (0x%02X), max=%u us (0x%02X)\n",
           (unsigned)min_us, (unsigned)min_byte, (unsigned)max_us, (unsigned)max_byte);
}

static void test_edac_mdpa_full(void) {
    /* Palabra 0x00000000: CB2 y CB3 invertidos -> 0b00001100 = 0x0C */
    assert(calculate_edac_checkbits(0x00000000U) == 0x0CU);
    /* El bit 7 (MSB) debe ser siempre 0 */
    assert((calculate_edac_checkbits(0xFFFFFFFFU) & 0x80U) == 0U);

    static const uint32_t words[] = {
        0x00000000U, 0xFFFFFFFFU, 0x5AA55AA5U, 0x12345678U, 0xA5A5A5A5U
    };
    uint32_t w_idx = 0U;

    for (w_idx = 0U; w_idx < (uint32_t)(sizeof(words) / sizeof(words[0])); w_idx++) {
        uint32_t w = words[w_idx];
        uint8_t cb = calculate_edac_checkbits(w);
        uint32_t fixed = 0U;
        uint8_t syn = 0U;
        uint32_t bit = 0U;

        assert(edac_decode_word(w, cb, &fixed, &syn) == EDAC_STATUS_NO_ERROR);
        assert(fixed == w && syn == 0U);

        /* Inyección de los 32 posibles errores simples en datos */
        for (bit = 0U; bit < 32U; bit++) {
            edac_status_t st = edac_decode_word(w ^ (1U << bit), cb, &fixed, &syn);
            assert(st == EDAC_STATUS_SINGLE_DATA_CORRECTED);
            assert(fixed == w);
        }

        /* Inyección de los 7 posibles errores simples en checkbits */
        for (bit = 0U; bit < 7U; bit++) {
            edac_status_t st = edac_decode_word(w, (uint8_t)(cb ^ (1U << bit)), &fixed, &syn);
            assert(st == EDAC_STATUS_SINGLE_PARITY_ERROR);
            assert(fixed == w);
        }

        /* Inyección de 20 pares de errores dobles */
        for (bit = 0U; bit < 20U; bit++) {
            uint32_t corrupted = w ^ (1U << bit) ^ (1U << ((bit + 7U) % 32U));
            edac_status_t st = edac_decode_word(corrupted, cb, &fixed, &syn);
            assert(st == EDAC_STATUS_DOUBLE_UNCORRECTABLE);
        }
    }
    printf("PASS EDAC MDPA 32+7: 0-bit, all 32 data 1-bit, all 7 parity 1-bit, 20x5 double-bit\n");

    /* Pruebas de límites de RAM y comparación CRC16 vs EDAC (Práctica 1-1 casos a, b, c) */
    static uint32_t sim_ram[SIM_RAM_WORDS];
    assert(!mem_fill_area_safe(sim_ram, SIM_RAM_WORDS, SIM_RAM_WORDS - 10U, 20U, 0U));
    assert(!mem_fill_area_safe(sim_ram, SIM_RAM_WORDS, 0U, 0U, 0U));

    struct { uint32_t idx; uint32_t n; uint32_t init; const char *label; } cases[3] = {
        {SIM_RAM_WORDS / 2U, 1024U, 0x00000000U, "CaseA_50pct_1024w"},
        {SIM_RAM_WORDS / 4U, 4096U, 0x5AA55AA5U, "CaseB_25pct_4096w"},
        {(SIM_RAM_WORDS * 3U) / 4U, 512U, 0x12345678U, "CaseC_75pct_512w"}
    };
    uint32_t c = 0U;
    for (c = 0U; c < 3U; c++) {
        assert(mem_fill_area_safe(sim_ram, SIM_RAM_WORDS, cases[c].idx, cases[c].n, cases[c].init));
        uint32_t t0 = b3_clock_get_us();
        volatile uint8_t acc_edac = 0U;
        uint32_t i = 0U;
        for (i = 0U; i < cases[c].n; i++) {
            acc_edac ^= calculate_edac_checkbits(sim_ram[cases[c].idx + i]);
        }
        uint32_t dt_edac = b3_clock_elapsed_us(t0, b3_clock_get_us());

        uint32_t t1 = b3_clock_get_us();
        volatile uint16_t acc_crc = 0U;
        for (i = 0U; i < cases[c].n; i++) {
            uint8_t bytes[4];
            memcpy(bytes, &sim_ram[cases[c].idx + i], 4U);
            acc_crc ^= calculate_crc16_checksum(bytes, 4U);
        }
        uint32_t dt_crc = b3_clock_elapsed_us(t1, b3_clock_get_us());
        (void)acc_edac;
        (void)acc_crc;
        printf("PASS %s: host_edac=%u us, host_crc16=%u us\n",
               cases[c].label, (unsigned)dt_edac, (unsigned)dt_crc);
    }
}

int main(void) {
    test_crc16_and_256_values();
    test_edac_mdpa_full();
    return 0;
}
