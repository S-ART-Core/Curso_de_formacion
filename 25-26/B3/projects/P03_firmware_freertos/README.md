# P03 · Firmware concurrente con FreeRTOS

Adapta la aplicación de P02, reutilizando la biblioteca de P01. Organiza el firmware en cuatro tareas (`vTaskEvent`, `vTaskAdq`, `vTaskTelemetria`, `vTaskDiag`) y utiliza una cola de capacidad limitada, un mutex con herencia de prioridad y un semáforo contador activado desde la ISR.

Puedes comenzar con las pruebas en el ordenador: se utilizan `pthreads` y los sanitizadores ASan/UBSan para comprobar la concurrencia funcional, la integridad de la cola y la exclusión mutua.

Para el caso MXGS, configura `FREERTOS_KERNEL_PATH` para compilar las pruebas con FreeRTOS-Kernel y su puerto POSIX. Estudia el archivo `config/FreeRTOSConfig.h` y el uso de `vTaskDelayUntil` al desarrollar la versión para RP2040. Consulta la [guía de instalación](../../docs/instalacion_pico_freertos.md).

Los resultados obtenidos en el ordenador permiten comprobar el comportamiento funcional, pero los plazos físicos requieren mediciones en el microcontrolador. El CMake de esta carpeta proporciona las pruebas en el ordenador; la compilación cruzada y la ejecución en RP2040 quedan pendientes de preparación y verificación.
