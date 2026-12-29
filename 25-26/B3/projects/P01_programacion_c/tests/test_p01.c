#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "sensor_sample.h"
#include "sample_validation.h"
#include "sample_stats.h"
#include "cola_circular.h"
#include "telemetry_codec.h"

int main(void)
{
    sensor_sample_t s = {0};
    assert(sample_validate_and_convert(1u, 1000u, 0u, 2048, 0, 4095, 3300, 4095, &s) == HAL_OK);
    assert(s.mv == 1650);
    assert((s.flags & SOLAR_FLAG_VALID) != 0u);

    /* Fuera de rango */
    sensor_sample_t bad = {0};
    assert(sample_validate_and_convert(2u, 2000u, 0u, 5000, 0, 4095, 3300, 4095, &bad) == HAL_ERR_OVERFLOW);
    assert((bad.flags & SOLAR_FLAG_SATURATED) != 0u);

    /* Estadísticas */
    sample_stats_t st;
    sample_stats_init(&st);
    int32_t mean = 0;
    assert(sample_stats_mean_mv(&st, &mean) == HAL_ERR_INVALID_ARG);
    assert(sample_stats_push(&st, &s) == HAL_OK);
    assert(sample_stats_push(&st, &bad) == HAL_ERR_INVALID_ARG);
    sensor_sample_t s2 = {0};
    assert(sample_validate_and_convert(3u, 3000u, 0u, 4095, 0, 4095, 3300, 4095, &s2) == HAL_OK);
    assert(sample_stats_push(&st, &s2) == HAL_OK);
    assert(sample_stats_mean_mv(&st, &mean) == HAL_OK);
    assert(st.min_mv == 1650 && st.max_mv == 3300 && mean == 2475);

    /* Cola circular y desbordamiento */
    cola_circular_t q;
    cola_init(&q);
    for (uint32_t i = 0; i < COLA_CIRCULAR_CAP; ++i) {
        sensor_sample_t tmp = s;
        tmp.seq = i;
        assert(cola_push(&q, &tmp) == HAL_OK);
    }
    assert(cola_is_full(&q));
    assert(cola_push(&q, &s) == HAL_ERR_OVERFLOW);
    assert(q.dropped == 1u);
    sensor_sample_t out = {0};
    assert(cola_pop(&q, &out) == HAL_OK && out.seq == 0u);

    /* Serialización round-trip big-endian y CSV */
    uint8_t bin[TELEMETRY_BIN_SIZE];
    sensor_sample_t dec = {0};
    assert(telemetry_pack_be(&s, bin, sizeof(bin)) == HAL_OK);
    assert(telemetry_unpack_be(bin, sizeof(bin), &dec) == HAL_OK);
    assert(dec.seq == s.seq && dec.timestamp_us == s.timestamp_us &&
           dec.channel == s.channel && dec.raw == s.raw &&
           dec.mv == s.mv && dec.flags == s.flags);

    char csv[64];
    assert(telemetry_format_csv(&s, csv, sizeof(csv)) == HAL_OK);
    assert(strcmp(csv, "1,1000,0,2048,1650,0x0001") == 0);

    printf("P01 PASS: validacion, estadisticas, cola circular y serializacion verificadas.\n");
    return 0;
}
