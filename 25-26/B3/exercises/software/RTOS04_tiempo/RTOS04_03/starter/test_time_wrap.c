#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t elapsed_u32(uint32_t start, uint32_t now)
{
    return (uint32_t)(now - start);
}

static uint32_t elapsed_systick24_down(uint32_t start, uint32_t now)
{
    return (uint32_t)((start - now) & 0x00FFFFFFu);
}

int main(void)
{
    assert(elapsed_u32(0xFFFFFFFEu, 0x00000003u) == 5u);
    assert(elapsed_u32(100u, 250u) == 150u);
    assert(elapsed_systick24_down(0x00000010u, 0x00FFFFF0u) == 32u);
    printf("RTOS04.03 WRAP PASS: 32-bit ascendente y SysTick 24-bit descendente verificados.\n");
    return 0;
}
