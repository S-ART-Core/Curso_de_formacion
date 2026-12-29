# Actividad C08.02 — Suma de verificación ISO de 16 bits y pruebas modulares

## Objetivos de aprendizaje
- Separar la interfaz de vuelo (`isocheck.h` / `isocheck.c`) del módulo de pruebas (`test_isocheck.c`) y del programa conductor (`main`).
- Implementar el algoritmo de *checksum* ISO de 16 bits (aritmética módulo 255 en complemento a 1, `CK1` y `CK2` con sustitución `0 -> 255`) y distinguir su familia matemática del CRC-16.

## Compilación y ejecución
```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../common_contracts/flight_utils \
  ../../../common_contracts/flight_utils/isocheck.c \
  tests/test_isocheck.c -o test_isocheck
./test_isocheck
```

## Criterios de aceptación
- Coincidencia exacta en los 8 vectores básicos (`0xFFFF`, `0x9CF8`, `0x24DC`, `0xDEC0`, `0x023E`, `0x6C75`), el vector de 64 bytes (`0x00..0x3F` $\to$ `0xCC4B`) y el vector de 64 KiB (`0x2000..0x9FFF` $\to$ `0x6DA2`).
- Verificación positiva del procedimiento de decodificación sobre $N+2$ octetos y detección de error al mutar un bit.
