# Incorporación del material del curso

Este documento es para el equipo docente. La estructura de B3 está preparada para recibir el material de la edición aprobada de *Programación de sistemas aeroespaciales*.

## Archivos que se incorporarán

| Origen en el proyecto de edición | Destino dentro de 25-26/B3 | Comprobación antes de publicar |
| --- | --- | --- |
| PDF definitivo | `docs/curso.pdf` | Revisión editorial, referencias, figuras, derechos de publicación y enlaces. |
| B3/docs/ | `docs/` | Guías de instalación, comandos, versiones y rutas. |
| B3/examples/ | `examples/` | Correspondencia con el libro y compilación de ejemplos. |
| B3/exercises/ | `exercises/` | Identificadores, enunciados, archivos de partida y checks oficiales. |
| B3/projects/ | `projects/` | Contratos P01–P04 y separación entre plantillas y soluciones. |
| B3/common_contracts/ | `common_contracts/` | Coherencia de interfaces y reutilización. |
| B3/simulations/ y recursos CAD | `simulations/` y las rutas de actividad correspondientes | Simulaciones reproducibles y archivos de KiCad que correspondan a cada enunciado. |
| B3/templates/ y B3/tools/ | `templates/` y `tools/` | Reconciliar las plantillas y comprobar los scripts. |
| Workflows de B3 | `.github/workflows/` en la raíz del repositorio | Adaptar rutas a la promoción 25-26, permisos mínimos, pruebas positivas y negativas. |

Exporta el directorio B3 vigente desde el proyecto de edición después de la revisión. No utilices paquetes históricos de revisión como sustitutos de esa versión: pueden contener implementaciones superadas, pruebas incompletas, material universitario con derechos sin aclarar o soluciones internas.

Antes de publicar una actividad, comprueba que existe su archivo de partida y un método de evaluación real. Excluye binarios, cachés, secretos, toolchains instalados, soluciones docentes reservadas y datos privados. No incorpores los PDF universitarios originales al repositorio público sin comprobar autorización; se publicarán los enunciados adaptados y los recursos que corresponda utilizar.

El libro emplea rutas relativas a `B3/`. Desde `Curso_de_formacion/25-26`, esas rutas apuntan al destino correcto; la revisión final debe comprobar los ejemplos que usen otras rutas.

No se publicarán resultados de pruebas de hardware que no se hayan ejecutado. SolarSense se mantiene como nombre público del instrumento, sin identificadores internos de revisión en el material del estudiante.
