#ifndef B3_COLA_CIRCULAR_H
#define B3_COLA_CIRCULAR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "sensor_sample.h"

#define COLA_CIRCULAR_CAP 16u

typedef struct {
    sensor_sample_t buf[COLA_CIRCULAR_CAP];
    size_t head;
    size_t tail;
    size_t count;
    uint32_t dropped;
} cola_circular_t;

void cola_init(cola_circular_t *q);
size_t cola_count(const cola_circular_t *q);
bool cola_is_empty(const cola_circular_t *q);
bool cola_is_full(const cola_circular_t *q);
hal_status_t cola_push(cola_circular_t *q, const sensor_sample_t *item);
hal_status_t cola_pop(cola_circular_t *q, sensor_sample_t *out);

#endif /* B3_COLA_CIRCULAR_H */
