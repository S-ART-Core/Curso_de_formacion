/* Decodificación de una palabra de evento MXGS de 32 bits y filtro de energía. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define MXGS_ENERGY_SHIFT 22U
#define MXGS_ENERGY_MASK  0x3FFU
#define MXGS_MH_SHIFT     20U
#define MXGS_MH_MASK      0x3U
#define MXGS_TIME_MASK    0xFFFFFU

typedef struct {
    uint16_t energy;
    uint8_t multi_hit;
    uint32_t timetag_us;
} mxgs_word_t;

static mxgs_word_t decode_mxgs_word(uint32_t raw) {
    mxgs_word_t ev;
    /* Bits 31..22: energía (10 bits); 21..20: multi-hit; 19..0: marca temporal. */
    ev.energy = (uint16_t)((raw >> MXGS_ENERGY_SHIFT) & MXGS_ENERGY_MASK);
    ev.multi_hit = (uint8_t)((raw >> MXGS_MH_SHIFT) & MXGS_MH_MASK);
    ev.timetag_us = raw & MXGS_TIME_MASK;
    return ev;
}

static bool event_accepted(const mxgs_word_t *ev) {
    /* Regla DPUSW-6.2.6: aceptar únicamente si 10 <= energía < 1000. */
    bool ok = false;
    if (ev != NULL) {
        ok = (ev->energy >= 10U) && (ev->energy < 1000U);
    }
    return ok;
}

int main(void) {
    const uint32_t words[3] = {0x501003E8U, 0x02400400U, 0xFA000500U};
    uint32_t i = 0U;

    for (i = 0U; i < 3U; i++) {
        mxgs_word_t ev = decode_mxgs_word(words[i]);
        bool ok = event_accepted(&ev);
        printf("0x%08X -> E=%4u mh=%u t=%6u us | %s\n",
               (unsigned)words[i], (unsigned)ev.energy,
               (unsigned)ev.multi_hit, (unsigned)ev.timetag_us,
               ok ? "ACEPTADO" : "DESCARTADO");
    }
    return 0;
}
