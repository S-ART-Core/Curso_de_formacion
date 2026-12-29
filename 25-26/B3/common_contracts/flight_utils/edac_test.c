#include "edac_test.h"

#include <stddef.h>
#include <stdint.h>

#include "clock_abstraction.h"
#include "clock_utils.h"
#include "edac_mdpa.h"
#include "mem_utils.h"

void edac_test_check_area(unsigned int init_address,
                          unsigned int num_words,
                          unsigned char checkbits[]) {
    uint32_t i = 0U;
    if (checkbits != NULL) {
        for (i = 0U; i < (uint32_t)num_words; i++) {
            uint32_t w = 0U;
            if (mem_read_word(init_address + (4U * i), &w)) {
                checkbits[i] = (unsigned char)calculate_edac_checkbits(w);
            }
        }
    }
}

unsigned int edac_test_check_area_measure_time(unsigned int init_address,
                                               unsigned int num_words) {
    static unsigned char scratch[4096];
    uint32_t n = (num_words <= 4096U) ? (uint32_t)num_words : 4096U;
    uint32_t t0 = (uint32_t)clock_get_value();
    edac_test_check_area(init_address, n, scratch);
    return (unsigned int)b3_clock_elapsed_us(t0, (uint32_t)clock_get_value());
}
