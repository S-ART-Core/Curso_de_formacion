#ifndef B3_FLIGHT_CLOCK_ABSTRACTION_H
#define B3_FLIGHT_CLOCK_ABSTRACTION_H

#include <stdint.h>

void b3_clock_init(void);
uint32_t b3_clock_get_us(void);

/* Resta modular sin signo de 32 bits: devuelve el intervalo transcurrido
 * siempre que la duración real sea menor que una vuelta completa (2^32 us). */
static inline uint32_t b3_clock_elapsed_us(uint32_t start_us, uint32_t end_us) {
    return (uint32_t)(end_us - start_us);
}

#endif /* B3_FLIGHT_CLOCK_ABSTRACTION_H */
