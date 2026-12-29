#ifndef B3_FLIGHT_TM_QUEUE_H
#define B3_FLIGHT_TM_QUEUE_H

#include <stdbool.h>
#include <stdint.h>

#define TM_QUEUE_NUM_ITEMS 10U
#define TM_QUEUE_SLOTS (TM_QUEUE_NUM_ITEMS + 1U)
#define TM_QUEUE_ITEM_MAX_SIZE 1040U

/**
 * Cola circular estática para hasta N = 10 paquetes de telemetría o
 * telecomandos de hasta 1040 bytes (TS-ICU-SW-RSC-010).
 *
 * Reservamos una ranura adicional (N + 1 = 11) para distinguir una cola llena
 * de una cola vacía sin contador aparte. El productor actualiza únicamente
 * next_free_spot tras copiar el paquete y el consumidor actualiza
 * first_valid_item tras extraerlo. Esta estructura no incluye sincronización
 * interna: ante acceso concurrente desde varias tareas o interrupciones debe
 * protegerse con una sección crítica, un mutex o una cola de FreeRTOS.
 */
typedef struct {
    uint8_t items[TM_QUEUE_SLOTS][TM_QUEUE_ITEM_MAX_SIZE];
    uint32_t num_bytes[TM_QUEUE_SLOTS];
    uint32_t first_valid_item;
    uint32_t next_free_spot;
} t_tm_queue;

void tm_queue_init(t_tm_queue *queue);
bool tm_queue_is_full(const t_tm_queue *queue);
bool tm_queue_is_empty(const t_tm_queue *queue);
bool tm_queue_is_more_than_half_full(const t_tm_queue *queue);
bool tm_queue_insert_item(t_tm_queue *queue,
                          const uint8_t item[],
                          uint32_t item_size);
/* Variante con capacidad explícita del búfer destino. */
bool tm_queue_extract_item_safe(t_tm_queue *queue,
                                uint8_t item[],
                                uint32_t max_capacity,
                                uint32_t *item_size);
/* Contrato compatible TS-ICU-SW-RSC-090: item[] debe tener >= 1040 B. */
bool tm_queue_extract_item(t_tm_queue *queue,
                           uint8_t item[],
                           uint32_t *item_size);

#endif /* B3_FLIGHT_TM_QUEUE_H */
