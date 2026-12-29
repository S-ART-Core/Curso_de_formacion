#include "cola_circular.h"

void cola_init(cola_circular_t *q)
{
    if (!q) return;
    q->head = 0u;
    q->tail = 0u;
    q->count = 0u;
    q->dropped = 0u;
}

size_t cola_count(const cola_circular_t *q) { return q ? q->count : 0u; }
bool cola_is_empty(const cola_circular_t *q) { return !q || q->count == 0u; }
bool cola_is_full(const cola_circular_t *q) { return !q || q->count >= COLA_CIRCULAR_CAP; }

hal_status_t cola_push(cola_circular_t *q, const sensor_sample_t *item)
{
    if (!q || !item) return HAL_ERR_INVALID_ARG;
    if (q->count >= COLA_CIRCULAR_CAP) {
        q->dropped++;
        return HAL_ERR_OVERFLOW;
    }
    q->buf[q->head] = *item;
    q->head = (q->head + 1u) % COLA_CIRCULAR_CAP;
    q->count++;
    return HAL_OK;
}

hal_status_t cola_pop(cola_circular_t *q, sensor_sample_t *out)
{
    if (!q || !out) return HAL_ERR_INVALID_ARG;
    if (q->count == 0u) return HAL_ERR_NOT_READY;
    *out = q->buf[q->tail];
    q->tail = (q->tail + 1u) % COLA_CIRCULAR_CAP;
    q->count--;
    return HAL_OK;
}
