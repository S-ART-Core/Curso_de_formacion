# Instalación de Pico SDK y FreeRTOS

A partir del capítulo 4 trabajaremos con dos entornos. Puedes ejecutar las pruebas de lógica portable, la capa HAL simulada y las comprobaciones de concurrencia en tu ordenador (`HOST` o `SIM`), sin conectar una placa. Para ello necesitarás las herramientas de la [guía de C](instalacion_c.md).

Para compilar firmware destinado a la Raspberry Pi Pico (RP2040) necesitarás `arm-none-eabi-gcc` y Pico SDK. Para los ejemplos de FreeRTOS y el caso MXGS de P03, instala también `FreeRTOS-Kernel`; su puerto POSIX permite ejecutar el kernel en el ordenador.

## Variables de entorno

Si has instalado los repositorios de Pico SDK y FreeRTOS en tu carpeta personal con estos nombres, puedes indicar sus rutas así:

```bash
export PICO_SDK_PATH="$HOME/pico-sdk"
export FREERTOS_KERNEL_PATH="$HOME/FreeRTOS-Kernel"
```

Adapta las rutas al directorio donde los tengas instalados. Las versiones utilizadas en el curso son Pico SDK 2.1.0 y FreeRTOS-Kernel V11.1.0.

## Compilación y pruebas en el ordenador

Ejecuta desde la carpeta del proyecto P02:

```bash
cmake -S . -B build_host -DB3_TARGET=HOST
cmake --build build_host
ctest --test-dir build_host --output-on-failure
```

P03 y P04 disponen de sus propios archivos CMake. En P03, la variable `FREERTOS_KERNEL_PATH` habilita también las pruebas con FreeRTOS POSIX.

## Compilación de P02 para Raspberry Pi Pico

Con el compilador ARM y Pico SDK instalados, desde la carpeta de P02:

```bash
cmake -S . -B build_pico -DB3_TARGET=PICO
cmake --build build_pico
arm-none-eabi-size build_pico/*.elf
```

Si la compilación termina correctamente, se generarán los archivos `.elf` y `.uf2`. P03 y P04 se comprueban en el ordenador con los archivos CMake incluidos; la ejecución de sus aplicaciones en RP2040 requiere preparar y validar el firmware correspondiente.
