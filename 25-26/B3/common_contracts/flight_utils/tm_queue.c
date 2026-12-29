#include "tm_queue.h"

#include <string.h>

static int32_t tm_queue_slot_diff(const t_tm_queue *queue) {
    int32_t diff = (int32_t)queue->first_valid_item - (int32_t)queue->next_free_spot;
    if (diff < 0) {
        diff += (int32_t)TM_QUEUE_SLOTS;
    }
    return diff;
}

void tm_queue_init(t_tm_queue *queue) {
    if (queue != NULL) {
        (void)memset(queue, 0, sizeof(*queue));
    }
}

bool tm_queue_is_empty(const t_tm_queue *queue) {
    bool empty = true;
    if (queue != NULL) {
        empty = (queue->first_valid_item == queue->next_free_spot);
    }
    return empty;
}

bool tm_queue_is_full(const t_tm_queue *queue) {
    bool full = true;
    if (queue != NULL) {
        /* Reservamos una ranura libre para distinguir cola llena de cola vacía. */
        full = (tm_queue_slot_diff(queue) == 1);
    }
    return full;
}

bool tm_queue_is_more_than_half_full(const t_tm_queue *queue) {
    bool over_half = false;
    if ((queue != NULL) && (!tm_queue_is_empty(queue))) {
        int32_t diff = tm_queue_slot_diff(queue);
        over_half = (diff <= (int32_t)(TM_QUEUE_NUM_ITEMS / 2U));
    }
    return over_half;
}

bool tm_queue_insert_item(t_tm_queue *queue,
                          const uint8_t item[],
                          uint32_t item_size) {
    bool ok = false;
    if ((queue != NULL) && (item != NULL) &&
        (item_size > 0U) && (item_size <= TM_QUEUE_ITEM_MAX_SIZE) &&
        (!tm_queue_is_full(queue))) {
        uint32_t idx = queue->next_free_spot;
        /* Copiamos los datos antes de avanzar el índice de escritura. */
        (void)memcpy(queue->items[idx], item, (size_t)item_size);
        queue->num_bytes[idx] = item_size;
        queue->next_free_spot = (idx + 1U) % TM_QUEUE_SLOTS;
        ok = true;
    }
    return ok;
}

bool tm_queue_extract_item_safe(t_tm_queue *queue,
                                uint8_t item[],
                                uint32_t max_capacity,
                                uint32_t *item_size) {
    bool ok = false;
    if (item_size != NULL) {
        *item_size = 0U;
    }
    if ((queue != NULL) && (item != NULL) && (item_size != NULL) &&
        (!tm_queue_is_empty(queue))) {
        uint32_t idx = queue->first_valid_item;
        uint32_t sz = queue->num_bytes[idx];
        if (sz <= max_capacity) {
            (void)memcpy(item, queue->items[idx], (size_t)sz);
            *item_size = sz;
            queue->first_valid_item = (idx + 1U) % TM_QUEUE_SLOTS;
            ok = true;
        }
    }
    return ok;
}

bool tm_queue_extract_item(t_tm_queue *queue,
                           uint8_t item[],
                           uint32_t *item_size) {
    return tm_queue_extract_item_safe(queue, item, TM_QUEUE_ITEM_MAX_SIZE, item_size);
}
