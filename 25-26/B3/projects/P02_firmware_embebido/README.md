# P02 · Firmware embebido bare-metal

Reutiliza la biblioteca portable `p01_core/` que desarrollaste en P01 e integra la capa `hal/` para GPIO, temporización no bloqueante, ADC, UART e I2C. Organiza el programa mediante un lazo principal (*superloop*) no bloqueante y una cola para atender los eventos procedentes de la ISR.

Podrás compilar y probar el proyecto en tu ordenador (`-DB3_TARGET=HOST`). Con el compilador ARM y Pico SDK puedes seleccionar el destino `-DB3_TARGET=PICO`. Consulta la [guía del entorno embebido](../../docs/instalacion_pico_freertos.md).

Las pruebas en el ordenador comprueban la aplicación con periféricos simulados. Falta verificar la compilación cruzada de esta versión del proyecto y su funcionamiento sobre un RP2040 físico.
