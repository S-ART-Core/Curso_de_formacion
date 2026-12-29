#ifndef B3_HAL_STATUS_H
#define B3_HAL_STATUS_H

#include <stdint.h>

typedef enum {
    HAL_OK = 0,
    HAL_ERR_INVALID_ARG = -1,
    HAL_ERR_TIMEOUT = -2,
    HAL_ERR_NACK = -3,
    HAL_ERR_OVERFLOW = -4,
    HAL_ERR_HW_FAULT = -5,
    HAL_ERR_NOT_READY = -6
} hal_status_t;

#endif /* B3_HAL_STATUS_H */
