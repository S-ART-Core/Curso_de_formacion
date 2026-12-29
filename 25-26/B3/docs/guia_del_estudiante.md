# Guía del estudiante (Promoción 25-26 · B3)

Puedes seguir este bloque sin experiencia previa en C, microcontroladores, FreeRTOS, electrónica ni diseño de PCB. Todas las actividades obligatorias de **Núcleo** pueden completarse y verificarse en ordenador anfitrión; las tareas opcionales que requieren placa física o instrumentación de banco lo indican explícitamente.

## Preparación del repositorio

1. Haz un *fork* de `https://github.com/S-ART-Core/Curso_de_formacion` en tu cuenta de GitHub.
2. Clona tu *fork*, configura el remoto `upstream` y sitúate en la carpeta `25-26/`:

```bash
git clone https://github.com/tu_usuario/Curso_de_formacion.git
cd Curso_de_formacion
git remote add upstream https://github.com/S-ART-Core/Curso_de_formacion.git
git fetch upstream
cd 25-26
```

Sustituye `tu_usuario` por tu nombre de usuario de GitHub. Mantén `Curso_de_formacion/25-26/` como directorio de trabajo habitual para que todas las rutas `B3/...` del libro ([`B3/docs/curso.pdf`](curso.pdf)) resuelvan directamente.

## Herramientas por etapa

| Etapa | Herramientas | Guía |
| --- | --- | --- |
| Programación en C11 (Caps. 2–3, `P01`) | `gcc`/`clang`, `gdb`, `cmake`, `make`/`ninja` | [`instalacion_c.md`](instalacion_c.md) |
| Microcontroladores (Cap. 4, `P02`) | `arm-none-eabi-gcc`, `pico-sdk` (`PICO_SDK_PATH`); destino `HOST` disponible sin placa | [`instalacion_pico_freertos.md`](instalacion_pico_freertos.md) |
| Tiempo real (Caps. 5–11, `P03`, `MXGS-01`) | `FreeRTOS-Kernel` (`FREERTOS_KERNEL_PATH`, puerto POSIX en anfitrión o RP2040) | [`instalacion_pico_freertos.md`](instalacion_pico_freertos.md) |
| Electrónica (Caps. 12–16) | `ngspice` (`ngspice-47`) | [`curso.pdf`](curso.pdf) |
| Diseño de PCB (Caps. 18–23) | KiCad 10 (`eeschema`, `pcbnew`, `gerbview`, `kicad-cli`) | [`curso.pdf`](curso.pdf) |

Consulta la [guía de entregas](guia_de_entregas.md) y el [cronograma de 20 semanas](cronograma.md) antes de crear tu primera rama.
