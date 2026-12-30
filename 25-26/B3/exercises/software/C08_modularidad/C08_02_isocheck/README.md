# Suma de verificación ISO de 16 bits (C08.02)

Implementa el algoritmo de suma de verificación ISO de 16 bits. Utilizarás aritmética módulo 255 en complemento a 1, con los valores `CK1` y `CK2` y la sustitución `0 -> 255`. Compara su fundamento matemático con el del CRC-16.

Separa el módulo de vuelo (`isocheck.h` e `isocheck.c`) del código de pruebas (`test_isocheck.c`) y del programa principal (`main`).

## Compilación y ejecución

Desde la carpeta oficial `C08_02_isocheck/`, ejecuta las pruebas de referencia. Para comprobar tu implementación, utiliza tus propios archivos fuente con los mismos contratos y pruebas.

```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../../common_contracts/flight_utils \
  ../../../../common_contracts/flight_utils/isocheck.c \
  tests/test_isocheck.c -o test_isocheck
./test_isocheck
```

## Criterios de aceptación
- Coincidencia exacta en los 8 vectores básicos (los tres primeros producen `0xFFFF`; los restantes, `0x9CF8`, `0x24DC`, `0xDEC0`, `0x023E` y `0x6C75`), el vector de 64 bytes (`0x00..0x3F` $\to$ `0xCC4B`) y el vector de 64 KiB (`0x2000..0x9FFF` $\to$ `0x6DA2`).
- Aceptación de los $N+2$ octetos de un paquete válido y detección del error al modificar un bit.
