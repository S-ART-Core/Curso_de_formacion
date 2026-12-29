#ifndef B3_HAL_ADC_H
#define B3_HAL_ADC_H

#include <stdint.h>
#include "hal_status.h"

hal_status_t hal_adc_init(void);
hal_status_t hal_adc_read_raw(uint8_t channel, uint16_t *out_raw);

#endif /* B3_HAL_ADC_H */
