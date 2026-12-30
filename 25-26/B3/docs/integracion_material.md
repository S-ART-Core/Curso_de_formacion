# Actualización de los materiales del curso

Esta guía reúne las comprobaciones que debe realizar el equipo docente cuando actualice el libro *Programación de sistemas aeroespaciales* o los recursos de B3.

## Archivos de cada edición

| Origen en el proyecto de edición | Destino dentro de 25-26/B3 | Qué comprobar antes de publicar |
| --- | --- | --- |
| PDF definitivo | `docs/curso.pdf` | Revisión editorial, referencias, figuras, derechos de publicación y enlaces. |
| B3/docs/ | `docs/` | Guías de instalación, comandos, versiones y rutas. |
| B3/examples/ | `examples/` | Correspondencia con el libro y compilación de ejemplos. |
| B3/exercises/ | `exercises/` | Identificadores, enunciados, archivos de partida y pruebas oficiales. |
| B3/projects/ | `projects/` | Contratos P01–P04 y separación entre plantillas y soluciones. |
| B3/common_contracts/ | `common_contracts/` | Coherencia de interfaces y reutilización. |
| B3/simulations/ y recursos CAD | `simulations/` y las rutas de actividad correspondientes | Simulaciones reproducibles y archivos de KiCad que correspondan a cada enunciado. |
| B3/templates/ y B3/tools/ | `templates/` y `tools/` | Correspondencia de las plantillas con las entregas y funcionamiento de los scripts. |
| Workflows de B3 | `.github/workflows/` en la raíz del repositorio | Adaptar rutas a la promoción 25-26, permisos mínimos, pruebas positivas y negativas. |

Tras revisar una nueva edición, exporta el directorio B3 correspondiente. Utiliza los archivos de esa versión; los paquetes de trabajo de revisiones anteriores pueden contener código desactualizado, pruebas incompletas, material con derechos sin aclarar o soluciones reservadas al profesorado.

Antes de publicar una actividad, comprueba que dispone de los archivos de partida y de un método de evaluación. Excluye binarios, cachés, secretos, herramientas instaladas, soluciones reservadas al profesorado y datos privados. Publica los enunciados adaptados y los recursos pertinentes. Si se quiere incluir algún PDF universitario original, comprueba antes que su publicación está autorizada.

El libro emplea rutas relativas a `B3/`. Al revisar los ejemplos, comprueba que sus rutas funcionen desde `Curso_de_formacion/25-26` o desde el directorio que indique el ejercicio.

Publica resultados de hardware únicamente cuando se hayan realizado los ensayos. Utiliza el nombre SolarSense en todos los recursos del curso; los identificadores internos de revisión quedan reservados al trabajo de desarrollo.
