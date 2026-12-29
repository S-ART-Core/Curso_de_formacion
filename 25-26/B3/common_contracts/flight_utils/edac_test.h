#ifndef B3_FLIGHT_EDAC_TEST_H
#define B3_FLIGHT_EDAC_TEST_H

void edac_test_check_area(unsigned int init_address,
                          unsigned int num_words,
                          unsigned char checkbits[]);

unsigned int edac_test_check_area_measure_time(unsigned int init_address,
                                               unsigned int num_words);

#endif /* B3_FLIGHT_EDAC_TEST_H */
