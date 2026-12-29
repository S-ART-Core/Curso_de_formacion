#ifndef B3_SENSOR_HAL_H
#define B3_SENSOR_HAL_H

#include <stdint.h>
#include "hal_status.h"

hal_status_t sensor_hal_init(void);
hal_status_t sensor_hal_read_channel(uint8_t channel, int16_t *out_raw);

#endif /* B3_SENSOR_HAL_H */
