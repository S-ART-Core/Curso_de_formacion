# Actividad C09.03 — Cola estática de telemetría (`tm_queue`) con $N+1$ ranuras

## Objetivos de aprendizaje
- Implementar una cola circular acotada en memoria estática de $N=10$ elementos útiles ($N+1=11$ ranuras) con paquetes de hasta `1040` bytes.
- Gestionar los índices crecientes `first_valid_item` y `next_free_spot`, las condiciones de vacía, llena (`first - next == 1` mod 11), más de media llena ($>5$ elementos) y el *rollover*.
- Comprender la diferencia entre una cola *bare-metal* de un productor y un consumidor frente a una cola de FreeRTOS (`xQueueCreate`).

## Compilación y ejecución
```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../common_contracts/flight_utils \
  ../../../common_contracts/flight_utils/tm_queue.c \
  tests/test_tm_queue.c -o test_tm_queue
./test_tm_queue
```

## Criterios de aceptación
- `PASS` en `TM_QUEUE_TEST_080` a `TM_QUEUE_TEST_120` y en los casos frontera (`item_size = 0`, `1040`, `1041` y puntero nulo).
