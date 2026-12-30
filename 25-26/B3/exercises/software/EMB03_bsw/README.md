# Software de arranque y telecomandos (BSW-01)

En este caso trabajaremos con los telecomandos `TC(6,2)` y `TC(6,9)`. Integra `isocheck` y `tc_queue` en el software *bare-metal*, formado por un lazo principal (`Main Task`) y una rutina de sincronización (`Sync Task`) que se ejecuta cada $20\,\mathrm{ms}$.

Antes de leer o escribir en la memoria simulada, comprueba los rangos de direcciones, los tamaños de las cargas y de las comprobaciones, los posibles desbordamientos aritméticos y las sumas de verificación ISO.

## Compilación y ejecución

Desde la carpeta oficial `EMB03_bsw/` puedes ejecutar los casos de prueba de referencia:

```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../common_contracts/flight_utils \
  -I../../../common_contracts/bsw_flight \
  ../../../common_contracts/flight_utils/isocheck.c \
  ../../../common_contracts/flight_utils/tm_queue.c \
  ../../../common_contracts/bsw_flight/bsw_core.c \
  tests/test_bsw_it.c -o test_bsw_it
./test_bsw_it
```

## Criterios de aceptación
- `IT-TCMD-090`: `accepted=3`, `rejected=5`, `executed=3` y contenido exacto en la RAM simulada (`0x20040000`, `0x20040400`, `0x20040803`).
- `IT-TCMD-110`: `accepted=6`, `rejected=4`, `executed=6` y cuatro *checksums* generados (`0xFFFF`, `0x9CF8`, `0x24DC`, `0xCC4B`).
