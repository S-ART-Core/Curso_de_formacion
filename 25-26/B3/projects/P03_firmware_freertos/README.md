# Proyecto P03 — Firmware concurrente FreeRTOS (reutilizando `P01` y `P02`)

Migra la aplicación `P02` a cuatro tareas concurrentes (`vTaskEvent`, `vTaskAdq`, `vTaskTelemetria`, `vTaskDiag`) con cola acotada, mutex con herencia de prioridad y semáforo contador desde ISR.

- En `HOST`: verifica la concurrencia funcional, integridad de cola y protección por mutex mediante `pthreads` y sanitizadores ASan/UBSan (sin inferir cumplimiento de plazos físicos de tiempo real).
- En `RP2040` / `FreeRTOS-Kernel`: emplea `config/FreeRTOSConfig.h` y `vTaskDelayUntil`.

La compilación y las comprobaciones en anfitrión no acreditan el funcionamiento físico en RP2040. La compilación cruzada de esta publicación queda pendiente de verificación.
