# Depuración con GDB (C08.03) y campos de bits (C06.02)

En C08.03 corregirás tres defectos relacionados con el desbordamiento de enteros (`uint32_t` frente a `uint64_t`) y los límites de los bucles. Inspecciona las variables con GDB, sin incluir `<stdio.h>` en el programa. En C06.02 trabajarás con máscaras explícitas y desplazamientos para extraer e insertar campos de bits en palabras de 16 bits, conservando el resto de bits.

Antes de empezar, repasa los tipos enteros de anchura fija (`<stdint.h>`), los bucles `for`, los operadores bit a bit (`&`, `|`, `<<`, `>>`, `~`) y el uso básico de `gdb`.

## Archivos
- `starter/pract0_factorial_buggy.c`: código de partida sin `<stdio.h>` con tres defectos introducidos.
- `tests/test_pract0.c`: pruebas automatizadas de referencia para los 20 valores $n! \times 4$ ($n=1\dots 20$) y la transferencia de bits (`input1 = 0x5555`, `input2 = 0xAAAA` $\to$ `output = 0x54B5`).

## Compilación y ejecución

Desde la carpeta de este ejercicio, compila el código de partida y abre GDB:

```bash
gcc -std=c11 -O0 -g3 -Wall -Wextra -Werror starter/pract0_factorial_buggy.c -o pract0_buggy
gdb ./pract0_buggy
```
Para ejecutar las pruebas de referencia:
```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined tests/test_pract0.c -o test_pract0
./test_pract0
```

## Criterios de aceptación
1. Ninguna inclusión de `<stdio.h>` en el programa corregido de `C08.03` ni en el de `C06.02`.
2. En GDB, `results[0] == 4`, `results[11] == 1916006400`, `results[12] == 24908083200` y `results[19] == 9731608032706560000`.
3. Para `input1 = 0x5555` e `input2 = 0xAAAA`, copiar los bits 3..6 de `input2` (`0b0101`) en los bits 5..8 de `input1` produce exactamente `output = 0x54B5`.
