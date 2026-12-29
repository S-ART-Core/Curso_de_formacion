#ifndef B3_FLIGHT_CRC16_H
#define B3_FLIGHT_CRC16_H

#include <stdint.h>

/**
 * CRC-16/CCITT-FALSE:
 *  - Polinomio: 0x1021 (x^16 + x^12 + x^5 + 1)
 *  - Valor inicial: 0xFFFF
 *  - Reflexión entrada/salida: false / false
 *  - XOR final: 0x0000
 *  - Valor de comprobación para "123456789": 0x29B1
 */
uint16_t calculate_crc16_checksum(const uint8_t data_octets[],
                                  uint32_t number_of_octets);

#endif /* B3_FLIGHT_CRC16_H */
