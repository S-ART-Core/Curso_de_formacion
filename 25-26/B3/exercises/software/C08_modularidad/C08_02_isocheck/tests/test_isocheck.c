#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "isocheck.h"

static void run_vector(const char *name,
                       const uint8_t *data,
                       uint32_t len,
                       uint16_t expected) {
    uint16_t got = calculate_iso_checksum(data, len);
    if (got == expected) {
        printf("PASS %s -> 0x%04X\n", name, (unsigned)got);
    } else {
        printf("FAIL %s got=0x%04X expected=0x%04X\n",
               name, (unsigned)got, (unsigned)expected);
        assert(got == expected);
    }
}

static void iso_check_test1(void) {
    static const uint8_t v1[] = {0x00U, 0x00U};
    static const uint8_t v2[] = {0x00U, 0x00U, 0x00U};
    static const uint8_t v3[] = {0xFFU, 0xFFU, 0xFFU, 0xFFU};
    static const uint8_t v4[] = {0xABU, 0xCDU, 0xEFU, 0x01U};
    static const uint8_t v5[] = {0x14U, 0x56U, 0xF8U, 0x9AU, 0x00U, 0x01U};
    static const uint8_t v6[] = {0xFFU, 0x60U, 0x00U};
    static const uint8_t v7[] = {0x5FU, 0xFFU, 0x60U, 0x00U};
    static const uint8_t v8[] = {0x5FU, 0xFEU, 0x5FU, 0xFFU, 0x60U, 0x00U};

    run_vector("ICD_00_00", v1, (uint32_t)sizeof(v1), 0xFFFFU);
    run_vector("ICD_00_00_00", v2, (uint32_t)sizeof(v2), 0xFFFFU);
    run_vector("ICD_FFx4", v3, (uint32_t)sizeof(v3), 0xFFFFU);
    run_vector("ICD_AB_CD_EF_01", v4, (uint32_t)sizeof(v4), 0x9CF8U);
    run_vector("ICD_14_56_F8_9A_00_01", v5, (uint32_t)sizeof(v5), 0x24DCU);
    run_vector("ICD_FF_60_00", v6, (uint32_t)sizeof(v6), 0xDEC0U);
    run_vector("ICD_5F_FF_60_00", v7, (uint32_t)sizeof(v7), 0x023EU);
    run_vector("ICD_5F_FE_5F_FF_60_00", v8, (uint32_t)sizeof(v8), 0x6C75U);

    /* Verificación de decodificación N+2 y detección de mutación de 1 bit */
    uint8_t pkt[6] = {0xABU, 0xCDU, 0xEFU, 0x01U, 0x9CU, 0xF8U};
    assert(verify_iso_checksum(pkt, 6U));
    pkt[2] ^= 0x04U;
    assert(!verify_iso_checksum(pkt, 6U));
    printf("PASS ICD_DECODE_AND_SINGLE_BIT_MUTATION\n");
}

static void iso_check_test2(void) {
    uint8_t buf64[64];
    uint32_t i = 0U;
    for (i = 0U; i < 64U; i++) {
        buf64[i] = (uint8_t)i;
    }
    run_vector("PRACT1_64B_00_3F", buf64, 64U, 0xCC4BU);

    const uint32_t len64k = 64U * 1024U;
    uint8_t *buf64k = (uint8_t *)malloc(len64k);
    assert(buf64k != NULL);
    for (i = 0U; i < 32768U; i++) {
        uint16_t val = (uint16_t)(0x2000U + i);
        buf64k[2U * i] = (uint8_t)(val >> 8U);
        buf64k[2U * i + 1U] = (uint8_t)(val & 0xFFU);
    }
    run_vector("PRACT1_64KiB_2000_9FFF", buf64k, len64k, 0x6DA2U);
    free(buf64k);
}

int main(void) {
    iso_check_test1();
    iso_check_test2();
    return 0;
}
