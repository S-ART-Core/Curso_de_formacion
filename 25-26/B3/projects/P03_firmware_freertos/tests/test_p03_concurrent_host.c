#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdint.h>
#include "sensor_sample.h"
#include "sample_validation.h"
#include "cola_circular.h"
#include "sample_stats.h"

typedef struct {
    pthread_mutex_t mtx;
    cola_circular_t q;
    sample_stats_t  st;
    uint32_t        generated;
    uint32_t        consumed;
    int             done;
} p03_ctx_t;

static void *producer_task(void *arg)
{
    p03_ctx_t *c = (p03_ctx_t *)arg;
    for (uint32_t i = 1u; i <= 100u; ++i) {
        sensor_sample_t s = {0};
        (void)sample_validate_and_convert(i, i * 50000u, 0u, (int16_t)(1000 + (i % 500u)), 0, 4095, 3300, 4095, &s);
        pthread_mutex_lock(&c->mtx);
        (void)cola_push(&c->q, &s);
        c->generated++;
        pthread_mutex_unlock(&c->mtx);
    }
    pthread_mutex_lock(&c->mtx);
    c->done = 1;
    pthread_mutex_unlock(&c->mtx);
    return NULL;
}

static void *consumer_task(void *arg)
{
    p03_ctx_t *c = (p03_ctx_t *)arg;
    int running = 1;
    while (running) {
        sensor_sample_t s = {0};
        int got = 0;
        int fin = 0;
        pthread_mutex_lock(&c->mtx);
        if (cola_pop(&c->q, &s) == HAL_OK) {
            (void)sample_stats_push(&c->st, &s);
            c->consumed++;
            got = 1;
        } else {
            fin = c->done;
        }
        pthread_mutex_unlock(&c->mtx);
        if (!got && fin) {
            running = 0;
        }
    }
    return NULL;
}

int main(void)
{
    p03_ctx_t ctx = {0};
    pthread_mutex_init(&ctx.mtx, NULL);
    cola_init(&ctx.q);
    sample_stats_init(&ctx.st);

    pthread_t tp, tc;
    assert(pthread_create(&tp, NULL, producer_task, &ctx) == 0);
    assert(pthread_create(&tc, NULL, consumer_task, &ctx) == 0);
    pthread_join(tp, NULL);
    pthread_join(tc, NULL);
    pthread_mutex_destroy(&ctx.mtx);

    /* Invariante de conservación obligatoria: consumidas + descartadas == generadas */
    assert(ctx.generated == 100u);
    assert(ctx.consumed + ctx.q.dropped == ctx.generated);
    assert(ctx.st.count == ctx.consumed);

    printf("P03 HOST PASS: invariante de cola (%u consumidas + %u descartadas == %u generadas).\n",
           ctx.consumed, ctx.q.dropped, ctx.generated);
    return 0;
}
