#ifndef B3_FLIGHT_CRC16_TEST_H
#define B3_FLIGHT_CRC16_TEST_H

#include <stdint.h>

unsigned short crc16_test_1024(unsigned char byte_value);
void crc16_test_1024_measure_time(uint32_t *min_us_out, uint8_t *min_byte_out,
                                  uint32_t *max_us_out, uint8_t *max_byte_out);
void crc16_test_check_area(unsigned int init_address,
                           unsigned int num_words,
                           unsigned short checksums[]);
unsigned int crc16_test_check_area_measure_time(unsigned int init_address,
                                                unsigned int num_words);

#endif /* B3_FLIGHT_CRC16_TEST_H */
