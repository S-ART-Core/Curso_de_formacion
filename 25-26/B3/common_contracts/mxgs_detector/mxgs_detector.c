#include "mxgs_detector.h"

#include <stddef.h>
#include <string.h>

static const uint32_t k_win_counts[MXGS_NUM_WINDOWS] = {
    MXGS_WIN_A_COUNT, MXGS_WIN_B_COUNT, MXGS_WIN_C_COUNT
};
static const uint32_t k_win_span_us[MXGS_NUM_WINDOWS] = {
    MXGS_WIN_A_US, MXGS_WIN_B_US, MXGS_WIN_C_US
};
static const uint8_t k_win_flag[MXGS_NUM_WINDOWS] = {
    MXGS_FLAG_WIN_A, MXGS_FLAG_WIN_B, MXGS_FLAG_WIN_C
};

static void write_be32(uint8_t *dst, uint32_t val) {
    dst[0] = (uint8_t)((val >> 24U) & 0xFFU);
    dst[1] = (uint8_t)((val >> 16U) & 0xFFU);
    dst[2] = (uint8_t)((val >> 8U) & 0xFFU);
    dst[3] = (uint8_t)(val & 0xFFU);
}

static uint32_t read_be32(const uint8_t *src) {
    return ((uint32_t)src[0] << 24U) | ((uint32_t)src[1] << 16U) |
           ((uint32_t)src[2] << 8U) | (uint32_t)src[3];
}

mxgs_event_t mxgs_decode_event(uint32_t raw_word) {
    mxgs_event_t ev;
    ev.energy = (uint16_t)((raw_word >> 22U) & 0x3FFU);
    ev.multi_hit = (uint8_t)((raw_word >> 20U) & 0x3U);
    ev.timetag_us = raw_word & MXGS_TIMETAG_MASK;
    return ev;
}

bool mxgs_event_is_accepted(const mxgs_event_t *ev) {
    bool accepted = false;
    if (ev != NULL) {
        accepted = (ev->energy >= MXGS_ENERGY_MIN) && (ev->energy < MXGS_ENERGY_MAX_EXCL);
    }
    return accepted;
}

uint32_t mxgs_timetag_diff_us(uint32_t prev_us, uint32_t curr_us) {
    return (curr_us - prev_us) & MXGS_TIMETAG_MASK;
}

void mxgs_detector_init(mxgs_detector_t *det, uint8_t enable_flags, uint32_t holdoff_us) {
    if (det != NULL) {
        (void)memset(det, 0, sizeof(*det));
        det->enable_flags = (uint8_t)(enable_flags & MXGS_FLAGS_ALL);
        det->holdoff_us = holdoff_us;
    }
}

void mxgs_log_init(mxgs_log_t *log) {
    if (log != NULL) {
        (void)memset(log, 0, sizeof(*log));
    }
}

bool mxgs_log_append(mxgs_log_t *log, const mxgs_log_record_t *rec) {
    bool ok = false;
    if ((log != NULL) && (rec != NULL)) {
        if (log->record_count < MXGS_LOG_MAX_RECORDS) {
            uint32_t off = log->record_count * MXGS_LOG_RECORD_BYTES;
            log->buffer[off + 0U] = rec->enable_flags;
            log->buffer[off + 1U] = rec->trigger_flags;
            write_be32(&log->buffer[off + 2U], rec->detect_time_us);
            write_be32(&log->buffer[off + 6U], rec->event_timetag_us);
            log->record_count++;
            log->full = (log->record_count >= MXGS_LOG_MAX_RECORDS);
            ok = true;
        } else {
            log->full = true;
        }
    }
    return ok;
}

bool mxgs_log_read_record(const mxgs_log_t *log, uint32_t index, mxgs_log_record_t *out) {
    bool ok = false;
    if ((log != NULL) && (out != NULL) && (index < log->record_count)) {
        uint32_t off = index * MXGS_LOG_RECORD_BYTES;
        out->enable_flags = log->buffer[off + 0U];
        out->trigger_flags = log->buffer[off + 1U];
        out->detect_time_us = read_be32(&log->buffer[off + 2U]);
        out->event_timetag_us = read_be32(&log->buffer[off + 6U]);
        ok = true;
    }
    return ok;
}

static bool mxgs_check_holdoff(mxgs_detector_t *det, uint32_t timetag_us) {
    bool suppressed = false;
    if (det->burst_detected_prev) {
        uint32_t dt = mxgs_timetag_diff_us(det->last_burst_timetag_us, timetag_us);
        if (dt < det->holdoff_us) {
            suppressed = true;
        } else {
            uint32_t i = 0U;
            for (i = 0U; i < MXGS_NUM_WINDOWS; i++) {
                det->accepted_in_window[i] = 0U;
            }
            det->burst_detected_prev = false;
        }
    }
    return suppressed;
}

static uint8_t mxgs_eval_windows(mxgs_detector_t *det, uint32_t curr_idx, uint32_t ts) {
    uint8_t trig = 0U;
    uint32_t i = 0U;
    for (i = 0U; i < MXGS_NUM_WINDOWS; i++) {
        if ((det->enable_flags & k_win_flag[i]) != 0U) {
            det->accepted_in_window[i]++;
            if (det->accepted_in_window[i] >= k_win_counts[i]) {
                uint32_t off = k_win_counts[i] - 1U;
                uint32_t prev = (curr_idx + MXGS_HISTORY_CAP - off) % MXGS_HISTORY_CAP;
                if (mxgs_timetag_diff_us(det->history[prev], ts) <= k_win_span_us[i]) {
                    trig = (uint8_t)(trig | k_win_flag[i]);
                }
            }
        }
    }
    return trig;
}

static void mxgs_record_burst(mxgs_detector_t *det, uint8_t trig, uint32_t ev_ts,
                              uint32_t detect_ts, mxgs_log_t *log) {
    det->burst_detected_prev = true;
    det->last_burst_timetag_us = ev_ts;
    det->burst_count++;
    if (log != NULL) {
        mxgs_log_record_t rec = {det->enable_flags, trig, detect_ts, ev_ts};
        (void)mxgs_log_append(log, &rec);
    }
}

uint8_t mxgs_detector_process_raw(mxgs_detector_t *det,
                                  uint32_t raw_word,
                                  uint32_t detect_time_us,
                                  mxgs_log_t *log) {
    uint8_t trig = 0U;
    if (det != NULL) {
        mxgs_event_t ev = mxgs_decode_event(raw_word);
        det->total_events++;
        if (mxgs_event_is_accepted(&ev) && !mxgs_check_holdoff(det, ev.timetag_us)) {
            uint32_t curr_idx = det->hist_head;
            det->history[curr_idx] = ev.timetag_us;
            det->hist_head = (curr_idx + 1U) % MXGS_HISTORY_CAP;
            if (det->hist_count < MXGS_HISTORY_CAP) {
                det->hist_count++;
            }
            det->accepted_events++;
            trig = mxgs_eval_windows(det, curr_idx, ev.timetag_us);
            if (trig != 0U) {
                mxgs_record_burst(det, trig, ev.timetag_us, detect_time_us, log);
            }
        }
    }
    return trig;
}
