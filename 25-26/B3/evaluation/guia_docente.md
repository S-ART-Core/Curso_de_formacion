# Guía del equipo docente

## Antes de abrir el bloque

El coordinador confirma el calendario, el catálogo de actividades y qué recursos están disponibles para todos los alumnos. Publica el libro aprobado junto con los ejemplos, los archivos de partida, los contratos y las pruebas de la misma revisión. Comprueba los enlaces y los comandos de la guía, prueba los workflows con entregas correctas e incorrectas y registra el alcance de las validaciones.

## Seguimiento

Cada estudiante conserva su trabajo en una única carpeta de B3. Las PR permiten comprobar qué actividad presenta, qué ha cambiado y qué pruebas ha ejecutado. El equipo docente puede utilizar los estados de GitHub para repartir el trabajo de revisión sin duplicar repositorios ni perder el historial cuando cambie el profesor responsable.

Para cada PR:

1. Comprueba que pertenece a la promoción 25-26 y a la carpeta personal acordada. Revisa que se mantienen los recursos y tests oficiales.
2. Identifica los requisitos del enunciado y consulta los checks aplicables. Si la CI falla, pide que se resuelva y se vuelva a ejecutar.
3. Inspecciona la solución, los resultados y su justificación. Comprueba que el alumnado puede explicar su trabajo, especialmente ante código copiado o resultados incongruentes.
4. Registra en GitHub una revisión con los cambios concretos necesarios o una aprobación explícita. Si hay nuevos commits, comprueba los resultados de esa revisión antes de integrar la PR.
5. Integra la PR cuando se cumplan las condiciones. La fusión por sí sola no acredita una aprobación docente.

En código C, utiliza las reglas del curso, incluida la prohibición de la sentencia `break` en las entregas de vuelo. Comprueba el código ejecutable y no confundas palabras en comentarios o los comandos de GDB con sentencias de C.

## Transferencia de responsabilidades

Al cambiar el equipo docente, revisad las PR abiertas y las revisiones anteriores, las actividades activadas y las comprobaciones asociadas. El nuevo responsable debe poder localizar el enunciado, la versión del recurso oficial, el commit revisado y las correcciones solicitadas sin consultar conversaciones privadas del profesor anterior.

Las calificaciones y las observaciones confidenciales se conservan fuera del repositorio público, en el registro autorizado por el equipo docente. No publicar datos académicos innecesarios.

## Estado de las comprobaciones

La CI ejecuta pruebas de los proyectos oficiales en anfitrión, simulaciones SPICE y, para las PR con cambios en carpetas personales, comprueba las rutas y compila los proyectos afectados. No constituye una evaluación automática completa: revisa los requisitos de cada actividad, las pruebas aportadas y los resultados. La compilación ARM, las medidas de laboratorio y las comprobaciones temporales físicas conservan su propio proceso de validación.
