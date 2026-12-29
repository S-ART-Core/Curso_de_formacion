#include "mem_utils.h"

#include <stddef.h>

static uint32_t g_sim_ram[B3_SIM_RAM_WORDS];

static bool mem_addr_to_index(unsigned int addr, uint32_t *idx_out) {
    bool ok = false;
    if ((addr >= B3_SIM_RAM_BASE_ADDR) && (((addr - B3_SIM_RAM_BASE_ADDR) % 4U) == 0U)) {
        uint32_t idx = (uint32_t)((addr - B3_SIM_RAM_BASE_ADDR) / 4U);
        if (idx < B3_SIM_RAM_WORDS) {
            *idx_out = idx;
            ok = true;
        }
    }
    return ok;
}

bool mem_fill_area(unsigned int init_address,
                   unsigned int num_words,
                   unsigned int init_word_value) {
    bool ok = false;
    uint32_t start_idx = 0U;
    if ((num_words > 0U) && mem_addr_to_index(init_address, &start_idx) &&
        (num_words <= (B3_SIM_RAM_WORDS - start_idx))) {
        uint32_t i = 0U;
        for (i = 0U; i < (uint32_t)num_words; i++) {
            g_sim_ram[start_idx + i] = (uint32_t)init_word_value + i;
        }
        ok = true;
    }
    return ok;
}

bool mem_read_word(unsigned int address, uint32_t *word_out) {
    bool ok = false;
    uint32_t idx = 0U;
    if ((word_out != NULL) && mem_addr_to_index(address, &idx)) {
        *word_out = g_sim_ram[idx];
        ok = true;
    }
    return ok;
}
