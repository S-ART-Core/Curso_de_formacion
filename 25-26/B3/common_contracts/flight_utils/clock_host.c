#define _POSIX_C_SOURCE 200809L

#include "clock_abstraction.h"

#include <time.h>

static uint64_t g_clock_origin_us = 0ULL;

static uint64_t read_monotonic_us(void) {
    struct timespec ts;
    uint64_t now_us = 0ULL;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        now_us = ((uint64_t)ts.tv_sec * 1000000ULL) + ((uint64_t)ts.tv_nsec / 1000ULL);
    }
    return now_us;
}

void b3_clock_init(void) {
    g_clock_origin_us = read_monotonic_us();
}

uint32_t b3_clock_get_us(void) {
    uint64_t delta = read_monotonic_us() - g_clock_origin_us;
    return (uint32_t)(delta & 0xFFFFFFFFULL);
}
