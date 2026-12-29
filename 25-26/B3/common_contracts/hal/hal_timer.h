#ifndef B3_HAL_TIMER_H
#define B3_HAL_TIMER_H

#include <stdint.h>

uint32_t hal_time_us_32(void);
uint32_t hal_elapsed_us_32(uint32_t start_us, uint32_t now_us);

#endif /* B3_HAL_TIMER_H */
