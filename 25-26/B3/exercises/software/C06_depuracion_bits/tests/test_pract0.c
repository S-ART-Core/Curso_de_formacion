#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static void compute_factorials_x4(uint64_t out[20]) {
    uint64_t fact = 1ULL;
    uint32_t n = 1U;
    for (n = 1U; n <= 20U; n++) {
        fact *= (uint64_t)n;
        out[n - 1U] = fact * 4ULL;
    }
}

static uint16_t transfer_bits_3_6_to_5_8(uint16_t input1, uint16_t input2) {
    /* Extrae bits 3,4,5,6 de input2 (máscara 0x0078 -> desplaza 3 a la derecha) */
    uint16_t field = (uint16_t)((input2 >> 3U) & 0x000FU);
    /* Limpia bits 5,6,7,8 de input1 (máscara 0x01E0) e inserta el campo desplazado 5 */
    uint16_t cleared = (uint16_t)(input1 & (uint16_t)(~(0x000FU << 5U)));
    return (uint16_t)(cleared | (uint16_t)(field << 5U));
}

int main(void) {
    static const uint64_t expected[20] = {
        4ULL,
        8ULL,
        24ULL,
        96ULL,
        480ULL,
        2880ULL,
        20160ULL,
        161280ULL,
        1451520ULL,
        14515200ULL,
        159667200ULL,
        1916006400ULL,
        24908083200ULL,
        348713164800ULL,
        5230697472000ULL,
        83691159552000ULL,
        1422749712384000ULL,
        25609494822912000ULL,
        486580401635328000ULL,
        9731608032706560000ULL
    };
    uint64_t results[20] = {0ULL};
    uint32_t i = 0U;

    compute_factorials_x4(results);
    for (i = 0U; i < 20U; i++) {
        assert(results[i] == expected[i]);
    }
    printf("PASS C08.03 factorials 1..20 x 4 (20!*4 = %llu)\n",
           (unsigned long long)results[19]);

    uint16_t out = transfer_bits_3_6_to_5_8(0x5555U, 0xAAAAU);
    assert(out == 0x54B5U);
    /* Casos frontera adicionales */
    assert(transfer_bits_3_6_to_5_8(0x0000U, 0xFFFFU) == 0x01E0U);
    assert(transfer_bits_3_6_to_5_8(0xFFFFU, 0x0000U) == 0xFE1FU);
    printf("PASS C06.02 bit transfer 0x5555/0xAAAA -> 0x%04X\n", (unsigned)out);

    return 0;
}
