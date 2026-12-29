#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint16_t raw_adc = 2048u;
    int16_t  temp_c_x10 = -125; /* -12.5 C */
    uint32_t uptime_ms = 60000u;
    uint8_t  status_flags = 0x01u;

    printf("raw=%u temp_x10=%d uptime_ms=%u flags=0x%02X\n",
           (unsigned)raw_adc, (int)temp_c_x10, (unsigned)uptime_ms, (unsigned)status_flags);
    return 0;
}
