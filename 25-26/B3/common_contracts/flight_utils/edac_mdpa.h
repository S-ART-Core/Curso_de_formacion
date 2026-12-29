#ifndef B3_FLIGHT_EDAC_MDPA_H
#define B3_FLIGHT_EDAC_MDPA_H

#include <stdbool.h>
#include <stdint.h>

/**
 * Codificación EDAC Hamming SEC-DED (32 bits de datos + 7 checkbits CB0..CB6)
 * según las ecuaciones exactas de paridad de la ICU del instrumento NISP (Euclid/MDPA).
 * El bit 7 (MSB) del byte devuelto vale siempre 0.
 */
uint8_t calculate_edac_checkbits(uint32_t word_value);

typedef enum {
    EDAC_STATUS_NO_ERROR = 0,
    EDAC_STATUS_SINGLE_DATA_CORRECTED = 1,
    EDAC_STATUS_SINGLE_PARITY_ERROR = 2,
    EDAC_STATUS_DOUBLE_UNCORRECTABLE = 3
} edac_status_t;

/**
 * Extensión docente de decodificación y corrección SEC-DED sobre las mismas
 * ecuaciones de paridad MDPA: detecta y corrige errores simples (datos o paridad)
 * y señala errores dobles incorregibles sin alterar el dato.
 */
edac_status_t edac_decode_word(uint32_t received_word,
                               uint8_t received_checkbits,
                               uint32_t *corrected_word,
                               uint8_t *syndrome_out);

#endif /* B3_FLIGHT_EDAC_MDPA_H */
