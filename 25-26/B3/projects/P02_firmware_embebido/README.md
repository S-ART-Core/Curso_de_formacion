# Proyecto P02 — Firmware embebido bare-metal (reutilizando `p01_core/`)

Integra la biblioteca portable `p01_core/` de `P01` con la capa `hal/` (GPIO, temporizador no bloqueante, ADC, UART, I2C) y una arquitectura *superloop* no bloqueante con cola de eventos desde ISR.

Compilable en modo anfitrión (`-DB3_TARGET=HOST`) y preparado para compilación cruzada ARM con Pico SDK (`-DB3_TARGET=PICO`).

La compilación y las comprobaciones en anfitrión no acreditan el funcionamiento físico en RP2040. La compilación cruzada de esta publicación queda pendiente de verificación.
