# Cronograma orientativo — B3 · Programación de sistemas aeroespaciales (20 semanas)

Esta planificación provisional distribuye las **232 horas netas** de actividades obligatorias (**111 de Núcleo**, incluidos los proyectos `P01`–`P04`, `BSW-01` y `MXGS-01`) en **20 semanas lectivas** (~11–13 h/semana), sin fechas fijas de calendario hasta confirmación del equipo docente. Las **20 actividades de Consolidación** y la actividad de **Ampliación** en banco físico (`INT02.03`) son opcionales.

| Semana | Capítulos y actividades | Prerrequisitos | Hito / Entrega esperada | Horas est. |
|---:|---|---|---|---:|
| 1 | Caps. 1–2 (`PAN01.01`, entorno `25-26/B3/`) + Cap. 3 (`C01`–`C03`) | Ninguno | Fork, remoto `upstream`, rama y primeros programas C11 | 11,5 |
| 2 | Cap. 3 (`C04`–`C07`: funciones, punteros, estructuras, bits) | S1 | Baterías C11 con `-Wall -Wextra -Werror` | 12,0 |
| 3 | Cap. 3 (`C08`–`C09`: GDB sin `stdio`, `C08.03`, `isocheck`, `tm_queue`) + **P01** | S2 | **Hito M1: Entrega P01** (`p01_core/` con ASan/UBSan) | 12,5 |
| 4 | Cap. 4 (`EMB01`–`EMB02`: mapa de memoria, GPIO, PWM; `ex01`–`ex03`) | M1 | Compilación dual `HOST`/ARM y pruebas GPIO/PWM | 11,5 |
| 5 | Cap. 4 (`EMB03`–`EMB04`: temporizadores, ISR, ADC, UART0 `GP0`/`GP1`, SPI0, I²C0; `ex04`–`ex06`) | S4 | Drivers básicos y pruebas de periféricos | 12,0 |
| 6 | Cap. 4 (`EMB05` + **P02**) | S5 | **Hito M2: Entrega P02** (firmware bare-metal + HAL reutilizando `P01`) | 11,5 |
| 7 | Caps. 5–6 (`RTOS01`–`RTOS02`: arquitecturas SW, tiempo real) | M2 | Ejecutivo cíclico y modelos temporales | 11,0 |
| 8 | Caps. 7–8 (`RTOS03`–`RTOS04`: RMS/DMS/RTA, tick y `CRC-16`) | S7 | Análisis de planificabilidad y caracterización host `CRC-16` | 13,0 |
| 9 | Caps. 9–10 (`RTOS05`–`RTOS06`: mutex, colas + **P03**) + Cap. 11 (`BSW-01`, `MXGS-01`) | S8 | **Hito M3: Cierre Parte I (`P03` + NISP/MXGS en FreeRTOS POSIX)** | 13,5 |
| 10 | Consolidación / recuperación Parte I (opcional: `INT-EDAC-01`, revisión PRs) | M3 | Cierre de revisiones pendientes de la Parte I | 6,0 |
| 11 | Cap. 12 (`ELEC01.01`–`09`: leyes de circuitos, transitorios RC y `ngspice-47`) | M3 | Simulaciones DC/AC/transitorio (`primer_circuito_led`) | 13,0 |
| 12 | Caps. 13–14 (`ELEC02`–`ELEC03`: semiconductores, op-amp, TIA, CMOS, ADC) | S11 | Simulaciones TIA y presupuesto de cuantización | 13,0 |
| 13 | Caps. 15–17 (`ELEC04`–`ELEC06`: alimentación, sensores, requisitos SolarSense) | S12 | **Hito M4: Matriz `ELEC06.01` y presupuestos hardware** | 13,5 |
| 14 | Caps. 18–19 (`PCB01`–`PCB02`: Fase `PCB-A` `primer_circuito_led` + esquema SolarSense) | M4 | Esquemáticos con `0` errores ERC | 12,5 |
| 15 | Caps. 20–21 (`PCB03`–`PCB04`: colocación jerárquica y enrutado bicapa) | S14 | Placas enrutadas respetando `/SUM1..4` y plano `B.Cu` | 12,5 |
| 16 | Caps. 22–23 (`PCB05`–`PCB06`: ERC/DRC, inyección de fallos, paquete CAM y GerbView) | S15 | **Hito M5: Paquete CAM verificado (`0` ERC / `0` DRC)** | 12,5 |
| 17 | Consolidación / recuperación Parte II (revisión BOM, GerbView y PRs CAD) | M5 | Cierre documental de la Parte II | 6,0 |
| 18 | Caps. 24–25 (`INT01.01`, `INT02.01`–`02`) + Cap. 26 (`INT03.01`–`02`) | M5 | Drivers ICD (`T1`–`T13`) y presupuesto temporal `639/459` SCL | 13,0 |
| 19 | Cap. 26 (**Proyecto Final P04**: integración HW–SW, 2 decisiones y 2 fallos) | S18 | Integración completa y batería de 15 pruebas en anfitrión | 12,5 |
| 20 | Revisión final, matriz de trazabilidad y recuperación (**Hito M6**) | S19 | **Hito M6: Entrega definitiva P04** (validación física `INT02.03` condicional a placa fabricada) | 9,0 |
