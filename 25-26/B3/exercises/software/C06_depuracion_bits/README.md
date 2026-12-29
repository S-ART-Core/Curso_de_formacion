# Actividades C06.01 y C06.02 — Depuración sin `stdio` y campos de bits

## Objetivos de aprendizaje
- Corregir errores de desbordamiento entero (`uint32_t` frente a `uint64_t`) y de límites de bucle inspeccionando variables exclusivamente con **GDB**, sin utilizar `<stdio.h>`.
- Extraer e insertar campos de bits mediante máscaras explícitas y desplazamientos sin alterar el resto de bits de una palabra de 16 bits.

## Prerrequisitos
- Tipos enteros de anchura fija (`<stdint.h>`), bucles `for`, operadores bit a bit (`&`, `|`, `<<`, `>>`, `~`) y uso básico de `gdb`.

## Archivos
- `starter/pract0_factorial_buggy.c`: código de partida sin `<stdio.h>` con tres defectos introducidos.
- `tests/test_pract0.c`: pruebas automatizadas de referencia para los 20 valores $n! \times 4$ ($n=1\dots 20$) y la transferencia de bits (`input1 = 0x5555`, `input2 = 0xAAAA` $\to$ `output = 0x54B5`).

## Compilación y ejecución
```bash
gcc -std=c11 -O0 -g3 -Wall -Wextra -Werror starter/pract0_factorial_buggy.c -o pract0_buggy
gdb ./pract0_buggy
```
Para ejecutar la batería automatizada de referencia:
```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined tests/test_pract0.c -o test_pract0
./test_pract0
```

## Criterios de aceptación
1. Ninguna inclusión de `<stdio.h>` en el programa corregido de `C06.01` ni en el de `C06.02`.
2. En GDB, `results[0] == 4`, `results[11] == 1916006400`, `results[12] == 24908083200` y `results[19] == 9731608032706560000`.
3. Para `input1 = 0x5555` e `input2 = 0xAAAA`, copiar los bits 3..6 de `input2` (`0b0101`) en los bits 5..8 de `input1` produce exactamente `output = 0x54B5`.
