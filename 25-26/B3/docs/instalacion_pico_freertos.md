# Guía de entorno embebido: Raspberry Pi Pico SDK y FreeRTOS

Los ejercicios de los capítulos 4 a 10 y los proyectos `P02`--`P04` admiten **compilación dual**:

1. **Modo anfitrión (`HOST`/`SIM`):** solo requiere `gcc`, `cmake` y `ctest`. Permite ejecutar y depurar toda la lógica portable, los *stubs* HAL y la simulación concurrente sin hardware conectado.
2. **Modo microcontrolador (`RP2040`):** genera la imagen `.elf` y `.uf2` para Raspberry Pi Pico usando `arm-none-eabi-gcc`, `pico-sdk` y `FreeRTOS-Kernel`.

## Variables de entorno para compilación cruzada ARM

```bash
export PICO_SDK_PATH="$HOME/pico-sdk"
export FREERTOS_KERNEL_PATH="$HOME/FreeRTOS-Kernel"
```

## Compilación de verificación en anfitrión

```bash
cmake -S . -B build_host -DB3_TARGET=HOST
cmake --build build_host
ctest --test-dir build_host --output-on-failure
```

## Compilación cruzada para Raspberry Pi Pico (cuando `PICO_SDK_PATH` y `arm-none-eabi-gcc` están instalados)

```bash
cmake -S . -B build_pico -DB3_TARGET=PICO
cmake --build build_pico
arm-none-eabi-size build_pico/*.elf
```
