#ifndef B3_BSW_CORE_H
#define B3_BSW_CORE_H

#include <stdbool.h>
#include <stdint.h>

#include "tc_queue.h"

#define BSW_SYNC_PERIOD_MS 20U
#define BSW_COMM_FRAMES_PER_SECOND 50U
#define BSW_MAX_GENERATED_CHECKSUMS 32U

/* Ventana lógica de RAM simulada de 512 KiB (estudio de caso de mapa de memoria). */
#define BSW_RAM_BASE_ADDR 0x20000000U
#define BSW_RAM_SIZE_BYTES (512U * 1024U)
#define BSW_RAM_END_ADDR (BSW_RAM_BASE_ADDR + BSW_RAM_SIZE_BYTES - 1U)

#define BSW_SERVICE_MEMORY 6U
#define BSW_SUBSERVICE_LOAD_RAM 2U
#define BSW_SUBSERVICE_CHECK_RAM 9U

#define BSW_TC62_MIN_LOAD 1U
#define BSW_TC62_MAX_LOAD 992U
#define BSW_TC69_MIN_CHECK 1U
#define BSW_TC69_MAX_CHECK 65535U

#define BSW_TC_HEADER_BYTES 8U
#define BSW_TC_CHECKSUM_BYTES 2U

typedef struct {
    uint32_t major_frame_cnt;
    uint32_t comm_frame_cnt;
    uint32_t accepted_tc_cnt;
    uint32_t rejected_tc_cnt;
    uint32_t executed_tc_cnt;
    t_tc_queue tc_queue;
    uint16_t generated_checksums[BSW_MAX_GENERATED_CHECKSUMS];
    uint32_t generated_checksum_cnt;
    uint8_t sim_ram[BSW_RAM_SIZE_BYTES];
} bsw_state_t;

void bsw_init(bsw_state_t *bsw);

/* Equivalente determinista de la ISR periódica Sync Task (periodo 20 ms). */
void bsw_sync_task_tick(bsw_state_t *bsw);

/* Inserta un paquete de telecomando recibido desde tierra en la TC Queue. */
bool bsw_receive_tc(bsw_state_t *bsw, const uint8_t packet[], uint32_t length);

/* Ejecuta un ciclo monolítico del Command Loop de Main Task (si hay TC). */
bool bsw_main_task_step(bsw_state_t *bsw);

/* Lectura segura de RAM simulada para comprobación en pruebas de integración. */
bool bsw_read_sim_ram(const bsw_state_t *bsw,
                      uint32_t logical_addr,
                      uint8_t out_buf[],
                      uint32_t length);

#endif /* B3_BSW_CORE_H */
