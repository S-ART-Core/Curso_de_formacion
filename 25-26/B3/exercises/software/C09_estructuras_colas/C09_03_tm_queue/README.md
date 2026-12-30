# Cola de telemetría en memoria estática (C09.03)

Implementa una cola circular `tm_queue` en memoria estática con $N=10$ elementos útiles ($N+1=11$ ranuras) y paquetes de hasta `1040` bytes. Utiliza los índices crecientes `first_valid_item` y `next_free_spot` y comprueba cuándo la cola está vacía, llena (`first - next == 1` mod 11) o por encima de la mitad de su capacidad ($>5$ elementos). Comprueba también el retorno de los índices al inicio de la cola.

Estudia cómo funciona esta cola *bare-metal* con un productor y un consumidor y compárala con una cola que se crea mediante `xQueueCreate` en FreeRTOS.

## Compilación y ejecución

Ejecuta estos comandos desde la carpeta oficial `C09_03_tm_queue/`. Al probar tu implementación, conserva las mismas cabeceras y pruebas y compila tu archivo fuente.

```bash
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../../../../common_contracts/flight_utils \
  ../../../../common_contracts/flight_utils/tm_queue.c \
  tests/test_tm_queue.c -o test_tm_queue
./test_tm_queue
```

## Criterios de aceptación
- Superar las pruebas `TM_QUEUE_TEST_080` a `TM_QUEUE_TEST_120` y los casos límite (`item_size = 0`, `1040`, `1041` y puntero nulo).
