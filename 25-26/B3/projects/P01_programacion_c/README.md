# P01 · Programación modular en C

En este proyecto desarrollarás la biblioteca portable `p01_core/`. Aprenderás a procesar muestras de telemetría (`sensor_sample_t`), validar sus rangos, calcular estadísticas, almacenarlas en una cola circular de capacidad limitada y serializarlas en formato binario *big-endian* y CSV.

Copia el proyecto a tu carpeta personal y crea en `src/` los cuatro módulos: `sample_validation.c`, `sample_stats.c`, `cola_circular.c` y `telemetry_codec.c`. Conserva las cabeceras oficiales y las pruebas facilitadas. Las implementaciones de `common_contracts/` están disponibles como referencia para las pruebas de los materiales oficiales; debes entregar tu propia implementación.

## Compilación y pruebas

Desde la carpeta del proyecto:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
