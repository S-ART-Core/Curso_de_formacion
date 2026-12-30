# Tiempo de cálculo de CRC-16 y protección EDAC 32+7 (RTOS04.04 e INT-EDAC-01)

Mide el tiempo de cálculo de `CRC-16/CCITT-FALSE` (`0x1021`, inicio `0xFFFF`, comprobación `"123456789"` $\to$ `0x29B1`) utilizando bloques uniformes de 1024 bytes. Repite el cálculo para los 256 valores posibles (`0x00..0xFF`) y estudia si el tiempo depende del contenido del bloque. El máximo observado en estas pruebas no constituye por sí solo una cota formal de WCET.

Implementa las ecuaciones de paridad EDAC Hamming SEC-DED de 32+7 bits (`CB0..CB6`, con `CB2` y `CB3` invertidos) y compara su comportamiento con el CRC-16 ante errores simples y dobles.

## Compilación y ejecución

Desde la carpeta oficial `RTOS04_tiempo/`, ejecuta las pruebas de referencia:

```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../common_contracts/flight_utils \
  ../../../common_contracts/flight_utils/crc16.c \
  ../../../common_contracts/flight_utils/edac_mdpa.c \
  ../../../common_contracts/flight_utils/clock_host.c \
  tests/test_crc16_edac.c -o test_crc16_edac
./test_crc16_edac
```
