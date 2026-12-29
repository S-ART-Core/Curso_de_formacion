#include <stddef.h>
#include <stdint.h>

int main(void)
{
    const uint8_t lecturas[6] = {50u, 60u, 55u, 45u, 70u, 40u};
    uint8_t suma = 0u;

    /* Acumula las seis lecturas de telemetría para su inspección con GDB y ASan. */
    for (size_t i = 0u; i <= 6u; ++i) {
        suma = (uint8_t)(suma + lecturas[i]);
    }

    return (suma == 0u) ? 1 : 0;
}
