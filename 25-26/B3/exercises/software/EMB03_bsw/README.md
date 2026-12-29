# Caso integrador BSW-01 — Software de arranque *bare-metal* y telecomandos `TC(6,2)` / `TC(6,9)`

## Objetivos de aprendizaje
- Integrar `isocheck` y `tc_queue` en una arquitectura *bare-metal* sin RTOS compuesta por un lazo principal (`Main Task`) y una rutina de sincronización periódica cada $20\,\mathrm{ms}$ (`Sync Task`).
- Validar rangos de direcciones, tamaños de carga/comprobación, desbordamientos aritméticos y sumas de verificación ISO antes de leer o escribir memoria simulada.

## Compilación y ejecución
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
