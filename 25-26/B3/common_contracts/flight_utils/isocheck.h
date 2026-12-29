#ifndef B3_FLIGHT_ISOCHECK_H
#define B3_FLIGHT_ISOCHECK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * Calcula el checksum ISO de 16 bits (ECSS-E-70-41A / ICD-1-003 §C.2)
 * sobre un bloque de octetos mediante aritmética módulo 255 en complemento a 1.
 * Devuelve (CK1 << 8) | CK2, donde CK1 es el octeto más significativo.
 */
uint16_t calculate_iso_checksum(const uint8_t data_octets[],
                                uint32_t number_of_octets);

/**
 * Verifica un paquete de N+2 octetos (N bytes de datos seguidos de CK1 y CK2)
 * aplicando el procedimiento de decodificación de ICD-1-003 §C.2.
 * Devuelve true si no se detecta error (C0 == 0 y C1 == 0 tras N+2 octetos).
 */
bool verify_iso_checksum(const uint8_t packet_octets[],
                         uint32_t total_octets);

#endif /* B3_FLIGHT_ISOCHECK_H */
