#ifndef B3_FLIGHT_TC_QUEUE_H
#define B3_FLIGHT_TC_QUEUE_H

#include "tm_queue.h"

/* Reutilización directa del módulo de cola estática para telecomandos (BSW). */
typedef t_tm_queue t_tc_queue;

#define TC_QUEUE_NUM_ITEMS TM_QUEUE_NUM_ITEMS
#define TC_QUEUE_ITEM_MAX_SIZE TM_QUEUE_ITEM_MAX_SIZE

#define tc_queue_init tm_queue_init
#define tc_queue_is_full tm_queue_is_full
#define tc_queue_is_empty tm_queue_is_empty
#define tc_queue_insert_item tm_queue_insert_item
#define tc_queue_extract_item tm_queue_extract_item

#endif /* B3_FLIGHT_TC_QUEUE_H */
