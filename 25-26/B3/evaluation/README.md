# Criterios de revisión

La aceptación de una entrega requiere las comprobaciones automáticas aplicables en verde y la aprobación personal del equipo docente sobre la versión concreta que presenta el estudiante. Una revisión puede solicitar cambios aunque el código compile o las comprobaciones de diseño no presenten incidencias.

| Trabajo | Comprobaciones | Revisión docente |
| --- | --- | --- |
| C | Compilación, casos normales y límite, pruebas oficiales. | Corrección, modularidad, comprensión y reglas de código de vuelo del curso. |
| Firmware | Compilación, pruebas portables y ejecución cuando corresponda. | Interfaces, temporización, estados de error y alcance de las pruebas. |
| FreeRTOS | Pruebas funcionales y análisis temporal aplicable. | Sincronización, prioridades, bloqueo y comportamiento en sobrecarga. |
| Electrónica y PCB | Simulación, revisión de archivos, ERC/DRC y fabricación cuando corresponda. | Esquemas, selección de componentes, colocación, ruteado y justificación. |
| Integración | Requisitos, pruebas y evidencias correspondientes a P04. | Trazabilidad y límites de la verificación física. |

Los requisitos específicos de una actividad determinan qué checks son necesarios. No se asignará una medida física a partir de una simulación ni se aprobará un requisito experimental que todavía no se haya ensayado.

Consulta la [guía docente](guia_docente.md) para el seguimiento de las PR.
