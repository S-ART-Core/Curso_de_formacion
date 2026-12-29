/* Pruebas en anfitrión del antirrebotes (glitch, rebote y desbordamiento de 32 bits). */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define DEBOUNCE_US 20000U

typedef struct {
    bool stable_state;
    bool last_raw;
    uint32_t last_edge_us;
} debounce_t;

static void check(bool cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        exit(1);
    }
}

static bool debounce_update(debounce_t *d, bool raw, uint32_t now_us) {
    bool pressed_edge = false;
    if (raw != d->last_raw) {
        d->last_raw = raw;
        d->last_edge_us = now_us;
    } else if ((raw != d->stable_state) &&
               ((uint32_t)(now_us - d->last_edge_us) >= DEBOUNCE_US)) {
        d->stable_state = raw;
        pressed_edge = raw;
    }
    return pressed_edge;
}

static void test_debounce_all_cases(void) {
    debounce_t d = {false, false, 0U};

    /* 1. Glitch breve de 5 ms: debe ignorarse */
    check(!debounce_update(&d, true, 1000U), "glitch start");
    check(!debounce_update(&d, true, 6000U), "glitch mid");
    check(!debounce_update(&d, false, 6001U), "glitch end");
    check(!d.stable_state, "glitch rejected");

    /* 2. Rebote mecánico durante 15 ms, luego estable 20 ms -> acepta */
    check(!debounce_update(&d, true, 10000U), "bounce 1");
    check(!debounce_update(&d, false, 15000U), "bounce 2");
    check(!debounce_update(&d, true, 25000U), "stable start");
    check(!debounce_update(&d, true, 44999U), "19999 us not yet");
    check(debounce_update(&d, true, 45000U), "20000 us accepted");

    /* 3. Liberación y segunda pulsación atravesando desbordamiento de 32 bits */
    check(!debounce_update(&d, false, 0xFFFFF000U), "release start");
    check(!debounce_update(&d, false, 0x00004000U), "release settled across rollover");
    check(!d.stable_state, "released");
    check(!debounce_update(&d, true, 0xFFFFF800U), "re-press near rollover");
    check(debounce_update(&d, true, 0x00004800U), "re-press accepted across rollover");
}

int main(void) {
    test_debounce_all_cases();
    printf("PASS CH04 debounce (glitch, bounce, clean edge, 32-bit rollover)\n");
    return 0;
}
