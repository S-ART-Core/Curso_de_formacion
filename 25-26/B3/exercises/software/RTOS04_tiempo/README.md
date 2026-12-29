# Actividades RTOS04.04 e INT-EDAC-01 — Caracterización temporal de CRC-16 y protección EDAC 32+7

## Objetivos de aprendizaje
- Caracterizar la dependencia temporal respecto a los datos de `CRC-16/CCITT-FALSE` (`0x1021`, inicio `0xFFFF`, comprobación `"123456789"` $\to$ `0x29B1`) sobre bloques uniformes de 1024 bytes para los 256 valores posibles (`0x00..0xFF`), distinguiendo máximo observado y cota formal WCET.
- Implementar las ecuaciones exactas de paridad EDAC Hamming SEC-DED de 32+7 bits (`CB0..CB6` con `CB2` y `CB3` invertidos) y comparar su comportamiento frente a CRC-16 bajo errores simples y dobles.

## Compilación y ejecución
```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../common_contracts/flight_utils \
  ../../../common_contracts/flight_utils/crc16.c \
  ../../../common_contracts/flight_utils/edac_mdpa.c \
  ../../../common_contracts/flight_utils/clock_host.c \
  tests/test_crc16_edac.c -o test_crc16_edac
./test_crc16_edac
```
