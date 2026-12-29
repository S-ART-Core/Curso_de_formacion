# B3 · Programación de sistemas aeroespaciales

En este bloque aprenderás programación en C11, firmware para microcontroladores (Raspberry Pi Pico / RP2040), sistemas operativos de tiempo real con FreeRTOS, electrónica analógica y digital, simulación con ngspice y diseño de placas de circuito impreso en KiCad. El proyecto integrador es **SolarSense**, un demostrador terrestre de sensor solar que enlaza los proyectos acumulativos `P01`–`P04`.

- **Manual completo del curso (PDF):** [**`docs/curso.pdf`**](docs/curso.pdf)
- **Cronograma orientativo (20 semanas, 232 h netas de Núcleo):** [`docs/cronograma.md`](docs/cronograma.md)
- **Guía del estudiante y entorno de trabajo:** [`docs/guia_del_estudiante.md`](docs/guia_del_estudiante.md)
- **Guía de entregas y validación de rutas:** [`docs/guia_de_entregas.md`](docs/guia_de_entregas.md)
- **Guías de instalación:** [`docs/instalacion_c.md`](docs/instalacion_c.md) y [`docs/instalacion_pico_freertos.md`](docs/instalacion_pico_freertos.md)

## Estructura del bloque (`25-26/B3/`)

- [`examples/`](examples/README.md): ejemplos ejecutables completos en C11, Pico SDK, FreeRTOS y drivers SolarSense.
- [`exercises/`](exercises/software/README.md): enunciados, archivos de partida (`starter/`) y comprobaciones (`software/`, `electronics/`, `pcb/`, `integration/`, `hardware/`).
- [`projects/`](projects/README.md): proyectos acumulativos `P01`–`P04` compilables desde tu carpeta personal.
- [`common_contracts/`](common_contracts/README.md): cabeceras y contratos portables reutilizados entre proyectos.
- [`simulations/`](simulations/README.md): circuitos SPICE reproducibles con `ngspice-47`.
- [`students/`](students/README.md): entregas personales bajo `25-26/B3/students/Nombre_Apellidos/`.
- [`templates/`](templates/README.md) y [`tools/`](tools/README.md): plantillas y validador `check_delivery_paths.py`.
- [`evaluation/`](evaluation/README.md): criterios de revisión técnica.

Directorio de trabajo estándar: `Curso_de_formacion/25-26/` (desde ahí todas las rutas `B3/...` del manual resuelven directamente).
