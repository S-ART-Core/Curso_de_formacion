#ifndef B3_MXGS_DETECTOR_H
#define B3_MXGS_DETECTOR_H

#include <stdbool.h>
#include <stdint.h>

#define MXGS_ENERGY_MIN 10U
#define MXGS_ENERGY_MAX_EXCL 1000U

#define MXGS_TIMETAG_BITS 20U
#define MXGS_TIMETAG_MASK ((1U << MXGS_TIMETAG_BITS) - 1U)

#define MXGS_NUM_WINDOWS 3U
#define MXGS_WIN_A_COUNT 14U
#define MXGS_WIN_A_US 1000U
#define MXGS_WIN_B_COUNT 24U
#define MXGS_WIN_B_US 3000U
#define MXGS_WIN_C_COUNT 44U
#define MXGS_WIN_C_US 10000U

#define MXGS_FLAG_WIN_A (1U << 0U)
#define MXGS_FLAG_WIN_B (1U << 1U)
#define MXGS_FLAG_WIN_C (1U << 2U)
#define MXGS_FLAGS_ALL (MXGS_FLAG_WIN_A | MXGS_FLAG_WIN_B | MXGS_FLAG_WIN_C)

#define MXGS_HISTORY_CAP 64U
#define MXGS_LOG_BYTES 1024U
#define MXGS_LOG_RECORD_BYTES 10U
#define MXGS_LOG_MAX_RECORDS (MXGS_LOG_BYTES / MXGS_LOG_RECORD_BYTES)

typedef struct {
    uint16_t energy;
    uint8_t multi_hit;
    uint32_t timetag_us;
} mxgs_event_t;

typedef struct {
    uint8_t enable_flags;
    uint8_t trigger_flags;
    uint32_t detect_time_us;
    uint32_t event_timetag_us;
} mxgs_log_record_t;

typedef struct {
    uint8_t buffer[MXGS_LOG_BYTES];
    uint32_t record_count;
    bool full;
} mxgs_log_t;

typedef struct {
    uint8_t enable_flags;
    uint32_t holdoff_us;
    uint32_t accepted_in_window[MXGS_NUM_WINDOWS];
    uint32_t history[MXGS_HISTORY_CAP];
    uint32_t hist_head;
    uint32_t hist_count;
    bool burst_detected_prev;
    uint32_t last_burst_timetag_us;
    uint32_t total_events;
    uint32_t accepted_events;
    uint32_t burst_count;
} mxgs_detector_t;

/* Decodifica un evento bruto de 32 bits (DPUSW §1). */
mxgs_event_t mxgs_decode_event(uint32_t raw_word);

/* Evalúa la regla de aceptación 10 <= Energy < 1000 (DPUSW-6.2.6). */
bool mxgs_event_is_accepted(const mxgs_event_t *ev);

/* Diferencia modular de marcas temporales de 20 bits (resolución 1 us),
 * válida para intervalos menores que una vuelta completa (2^20 us). */
uint32_t mxgs_timetag_diff_us(uint32_t prev_us, uint32_t curr_us);

/* Inicializa el detector y el búfer LOG de 1024 bytes (102 registros máx.). */
void mxgs_detector_init(mxgs_detector_t *det, uint8_t enable_flags, uint32_t holdoff_us);
void mxgs_log_init(mxgs_log_t *log);

/* Serializa un registro LOG de 10 bytes en big-endian (DPUSW-6.2.5). */
bool mxgs_log_append(mxgs_log_t *log, const mxgs_log_record_t *rec);
bool mxgs_log_read_record(const mxgs_log_t *log, uint32_t index, mxgs_log_record_t *out);

/* Procesa un evento bruto de 32 bits con el algoritmo time-separation.
 * Devuelve la máscara trigger_flags (0 si no dispara ráfaga). */
uint8_t mxgs_detector_process_raw(mxgs_detector_t *det,
                                  uint32_t raw_word,
                                  uint32_t detect_time_us,
                                  mxgs_log_t *log);

#endif /* B3_MXGS_DETECTOR_H */
