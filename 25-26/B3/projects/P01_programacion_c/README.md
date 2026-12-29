# Proyecto P01 — Programación modular en C (`p01_core/`)

Desarrolla y verifica la biblioteca portable `p01_core/` que procesa muestras de telemetría (`sensor_sample_t`), valida rangos, calcula estadísticas, gestiona la cola circular de capacidad acotada y serializa tramas binarias *big-endian* y líneas CSV.

## Compilación y pruebas

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Copia el proyecto a tu carpeta personal y desarrolla los cuatro módulos de P01 en `src/`: `sample_validation.c`, `sample_stats.c`, `cola_circular.c` y `telemetry_codec.c`. Conserva las cabeceras oficiales. Las implementaciones de referencia de `common_contracts/` se utilizan para probar los materiales oficiales, no como entrega del alumno.
