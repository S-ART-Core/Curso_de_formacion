/*
 * Unit and FreeRTOS-POSIX integration tests for the MXGS burst detector:
 * energy thresholds, time-separation windows A/B/C, 20-bit rollover,
 * simultaneous triggers, hold-off suppression, LOG capacity and 1 ms FIFO flow.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"

#include "clock_abstraction.h"
#include "mxgs_detector.h"

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
            exit(1);                                                         \
        }                                                                    \
    } while (0)

static uint32_t pack_event(uint16_t energy, uint8_t mh, uint32_t timetag_us) {
    return (((uint32_t)(energy & 0x3FFU)) << 22U) |
           (((uint32_t)(mh & 0x3U)) << 20U) |
           (timetag_us & MXGS_TIMETAG_MASK);
}

static uint8_t feed_uniform_span(mxgs_detector_t *det,
                                 mxgs_log_t *log,
                                 uint32_t count,
                                 uint32_t start_t,
                                 uint32_t exact_span_us) {
    uint8_t trig = 0U;
    uint32_t i = 0U;
    for (i = 0U; i < count; i++) {
        uint32_t offset = (i == (count - 1U))
                              ? exact_span_us
                              : (uint32_t)(((uint64_t)exact_span_us * i) / (count - 1U));
        uint32_t t = (start_t + offset) & MXGS_TIMETAG_MASK;
        trig = mxgs_detector_process_raw(det, pack_event(300U, 0U, t), 5000U + i, log);
    }
    return trig;
}

static void run_exact_boundary_tests(void) {
    mxgs_detector_t det;
    mxgs_log_t log;
    uint8_t trig = 0U;

    /* 1. Energy filter boundaries: 9 (rej), 10 (acc), 999 (acc), 1000 (rej) */
    mxgs_event_t e9 = mxgs_decode_event(pack_event(9U, 1U, 100U));
    mxgs_event_t e10 = mxgs_decode_event(pack_event(10U, 0U, 0xFFFFFU));
    mxgs_event_t e999 = mxgs_decode_event(pack_event(999U, 3U, 0U));
    mxgs_event_t e1000 = mxgs_decode_event(pack_event(1000U, 0U, 50U));
    CHECK(!mxgs_event_is_accepted(&e9));
    CHECK(mxgs_event_is_accepted(&e10));
    CHECK(mxgs_event_is_accepted(&e999));
    CHECK(!mxgs_event_is_accepted(&e1000));
    CHECK(mxgs_timetag_diff_us(0xFFFF0U, 0x00010U) == 32U);

    /* 2. Exact Window A: 14 counts in 1000 us (PASS) vs 1001 us (NO) + rollover */
    mxgs_detector_init(&det, MXGS_FLAG_WIN_A, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 14U, 0xFFFC0U, 1000U);
    CHECK(trig == MXGS_FLAG_WIN_A && log.record_count == 1U);

    mxgs_detector_init(&det, MXGS_FLAG_WIN_A, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 14U, 0xFFFC0U, 1001U);
    CHECK(trig == 0U && log.record_count == 0U);

    /* 3. Exact Window B: 24 counts in 3000 us (PASS) vs 3001 us (NO) */
    mxgs_detector_init(&det, MXGS_FLAG_WIN_B, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 24U, 100U, 3000U);
    CHECK(trig == MXGS_FLAG_WIN_B && log.record_count == 1U);

    mxgs_detector_init(&det, MXGS_FLAG_WIN_B, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 24U, 100U, 3001U);
    CHECK(trig == 0U && log.record_count == 0U);

    /* 4. Exact Window C: 44 counts in 10000 us (PASS) vs 10001 us (NO) */
    mxgs_detector_init(&det, MXGS_FLAG_WIN_C, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 44U, 500U, 10000U);
    CHECK(trig == MXGS_FLAG_WIN_C && log.record_count == 1U);

    mxgs_detector_init(&det, MXGS_FLAG_WIN_C, 0U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 44U, 500U, 10001U);
    CHECK(trig == 0U && log.record_count == 0U);

    /* 5. Simultaneous trigger A | B: 10 slow counts then 14 fast counts trigger both */
    mxgs_detector_init(&det, MXGS_FLAG_WIN_A | MXGS_FLAG_WIN_B, 0U);
    mxgs_log_init(&log);
    uint32_t k = 0U;
    for (k = 0U; k < 10U; k++) {
        trig = mxgs_detector_process_raw(&det, pack_event(250U, 0U, k * 200U), 1000U, &log);
        CHECK(trig == 0U);
    }
    for (k = 0U; k < 14U; k++) {
        uint32_t t = 2000U + (uint32_t)((1000U * k) / 13U);
        trig = mxgs_detector_process_raw(&det, pack_event(250U, 0U, t), 4000U, &log);
    }
    CHECK(trig == (MXGS_FLAG_WIN_A | MXGS_FLAG_WIN_B));
    CHECK(log.record_count == 1U);

    /* 6. Hold-off suppression (2000 us): burst ending at 2500 us suppressed, at 4100 us accepted */
    mxgs_detector_init(&det, MXGS_FLAG_WIN_A, 2000U);
    mxgs_log_init(&log);
    trig = feed_uniform_span(&det, &log, 14U, 1000U, 500U); /* ends at 1500 us -> burst 1 */
    CHECK(trig == MXGS_FLAG_WIN_A && log.record_count == 1U);
    trig = feed_uniform_span(&det, &log, 14U, 2000U, 500U); /* 2000..2500 < 3500 -> suppressed */
    CHECK(trig == 0U && log.record_count == 1U);
    trig = feed_uniform_span(&det, &log, 14U, 3600U, 500U); /* >= 3500 -> holdoff expired, burst 2 */
    CHECK(trig == MXGS_FLAG_WIN_A && log.record_count == 2U);

    /* 7. LOG saturation at exactly 102 records (1024 B / 10 B) */
    mxgs_log_init(&log);
    for (k = 0U; k < 110U; k++) {
        mxgs_log_record_t r = {MXGS_FLAGS_ALL, MXGS_FLAG_WIN_A, 100U + k, 200U + k};
        bool ok = mxgs_log_append(&log, &r);
        CHECK(ok == (k < MXGS_LOG_MAX_RECORDS));
    }
    CHECK(log.record_count == 102U && log.full);
    printf("PASS MXGS exact boundaries (A:1000/1001, B:3000/3001, C:10000/10001, A|B, holdoff, 102-rec LOG)\n");
}

/* FreeRTOS-POSIX 1 ms acquisition-to-detector integration test */
typedef struct {
    uint32_t raw_word;
    uint32_t enqueue_us;
} mxgs_queue_msg_t;

static QueueHandle_t g_event_queue = NULL;
static SemaphoreHandle_t g_log_mutex = NULL;
static SemaphoreHandle_t g_done_sem = NULL;
static mxgs_detector_t g_det;
static mxgs_log_t g_log;
static uint32_t g_max_latency_us = 0U;
static uint32_t g_total_expected = 0U;
static uint32_t g_processed = 0U;

static void vAcquisitionTask(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(1U);
    uint32_t cycle = 0U;
    uint32_t base_t = 1000U;

    /* 1 ms nominal acquisition period draining simulated HW FIFO batches */
    for (cycle = 0U; cycle < 6U; cycle++) {
        uint32_t k = 0U;
        if ((cycle == 1U) || (cycle == 4U)) {
            for (k = 0U; k < 14U; k++) {
                mxgs_queue_msg_t msg;
                msg.raw_word = pack_event(320U, 0U, base_t + (k * 60U));
                msg.enqueue_us = b3_clock_get_us();
                BaseType_t sent = xQueueSend(g_event_queue, &msg, pdMS_TO_TICKS(5U));
                CHECK(sent == pdPASS);
            }
            base_t += 5000U;
        } else {
            mxgs_queue_msg_t msg;
            msg.raw_word = pack_event(5U, 0U, base_t + 100U); /* rejected energy */
            msg.enqueue_us = b3_clock_get_us();
            BaseType_t sent = xQueueSend(g_event_queue, &msg, pdMS_TO_TICKS(5U));
            CHECK(sent == pdPASS);
            base_t += 1000U;
        }
        vTaskDelayUntil(&last_wake, period);
    }

    /* Wait for detector task completion via binary semaphore (no busy-wait) */
    CHECK(xSemaphoreTake(g_done_sem, pdMS_TO_TICKS(500U)) == pdTRUE);

    CHECK(xSemaphoreTake(g_log_mutex, pdMS_TO_TICKS(50U)) == pdTRUE);
    CHECK(g_det.burst_count == 2U);
    CHECK(g_log.record_count == 2U);
    printf("PASS MXGS FreeRTOS-Kernel V11.1.0 1ms-FIFO runtime (events=%u, bursts=%u, host_max_lat=%u us)\n",
           (unsigned)g_processed, (unsigned)g_det.burst_count, (unsigned)g_max_latency_us);
    xSemaphoreGive(g_log_mutex);

    fflush(stdout);
    exit(0);
}

static void vDetectorTask(void *arg) {
    (void)arg;
    for (;;) {
        mxgs_queue_msg_t msg;
        if (xQueueReceive(g_event_queue, &msg, portMAX_DELAY) == pdPASS) {
            uint32_t now_us = b3_clock_get_us();
            uint32_t lat_us = b3_clock_elapsed_us(msg.enqueue_us, now_us);
            CHECK(xSemaphoreTake(g_log_mutex, portMAX_DELAY) == pdTRUE);
            (void)mxgs_detector_process_raw(&g_det, msg.raw_word, now_us, &g_log);
            if (lat_us > g_max_latency_us) {
                g_max_latency_us = lat_us;
            }
            g_processed++;
            bool done = (g_processed >= g_total_expected);
            xSemaphoreGive(g_log_mutex);
            if (done) {
                (void)xSemaphoreGive(g_done_sem);
            }
        }
    }
}

int main(void) {
    b3_clock_init();
    run_exact_boundary_tests();

    mxgs_detector_init(&g_det, MXGS_FLAGS_ALL, 0U);
    mxgs_log_init(&g_log);
    g_total_expected = (2U * 14U) + 4U; /* 32 events across 6 x 1 ms cycles */

    g_event_queue = xQueueCreate(64U, sizeof(mxgs_queue_msg_t));
    g_log_mutex = xSemaphoreCreateMutex();
    g_done_sem = xSemaphoreCreateBinary();
    CHECK(g_event_queue != NULL && g_log_mutex != NULL && g_done_sem != NULL);

    CHECK(xTaskCreate(vDetectorTask, "MXGS_Det", configMINIMAL_STACK_SIZE * 2U,
                      NULL, tskIDLE_PRIORITY + 2U, NULL) == pdPASS);
    CHECK(xTaskCreate(vAcquisitionTask, "MXGS_Acq", configMINIMAL_STACK_SIZE * 2U,
                      NULL, tskIDLE_PRIORITY + 1U, NULL) == pdPASS);

    vTaskStartScheduler();
    return 1;
}
