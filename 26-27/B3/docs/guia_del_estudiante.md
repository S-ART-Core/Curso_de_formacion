# Guía del estudiante

Puedes empezar sin experiencia en programación, electrónica o diseño de PCB. La primera parte se realiza principalmente en el ordenador; las tareas que necesitan una Raspberry Pi Pico, componentes o un instrumento de laboratorio lo indicarán en su enunciado.

## Preparación

A partir de tu fork del repositorio de formación, sitúate en la carpeta de la promoción 2026–2027:

```bash
git clone https://github.com/tu_usuario/Curso_de_formacion.git
cd Curso_de_formacion/26-27
```

Sustituye `tu_usuario` por tu nombre de usuario de GitHub. Desde este directorio, las rutas relativas `B3/...` del libro apuntan al bloque correcto. Si ya tienes un fork, utiliza tu copia existente y sincronízala con el repositorio principal.

Instala las herramientas conforme avance el curso:

| Tema | Herramientas |
| --- | --- |
| Programación en C | Compilador C11, GDB, CMake y Make o Ninja. |
| Microcontroladores | Raspberry Pi Pico (RP2040), compilador ARM y Pico SDK. |
| Tiempo real | FreeRTOS-Kernel, con ejecución en ordenador anfitrión o compilación para RP2040 según la práctica. |
| Circuitos | ngspice. |
| Placas de circuito impreso | KiCad. |

Consulta la [guía de entregas](guia_de_entregas.md) antes de crear tu primera rama. Las instrucciones detalladas de instalación, las versiones de las herramientas y los archivos de partida se incorporarán con el material aprobado.

## Recorrido

Empezarás con programas pequeños y aprenderás a comprobar si se comportan como esperabas. A medida que avances, reutilizarás esos módulos en P01, en el firmware sin RTOS de P02 y en la aplicación concurrente de P03. Las prácticas basadas en Euclid/NISP y ASIM/MXGS aparecen dentro de esta progresión. SolarSense es un instrumento distinto de ambos casos de estudio.

En la segunda parte diseñarás primero un circuito sencillo, lo simularás y lo convertirás en una placa en KiCad. Aplicarás después ese procedimiento al diseño de SolarSense. En P04 integrarás los componentes de software y el diseño electrónico. Una comprobación en el ordenador o un diseño correcto en KiCad no equivale a una medida sobre una placa fabricada.

El [cronograma](cronograma.md) indica qué conocimientos conviene adquirir antes de comenzar cada proyecto.
