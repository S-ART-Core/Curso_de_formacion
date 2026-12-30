# Guía del equipo docente

## Antes de comenzar el curso

El coordinador confirma el calendario, las actividades que se van a realizar y los recursos disponibles para todos los alumnos. Si se actualizan los materiales, publica el libro aprobado junto con los ejemplos, los archivos de partida, los contratos y las pruebas de la misma edición. Comprueba los enlaces y los comandos de las guías, prueba los workflows con entregas correctas e incorrectas y deja constancia de qué se ha verificado.

## Revisión de entregas

Cada estudiante conserva su trabajo en una carpeta de B3. A través de las PR podemos consultar las actividades que presenta, los cambios que ha realizado y las pruebas que ha ejecutado. Utiliza las revisiones y los estados de GitHub para repartir el trabajo entre profesores y conservar el historial.

Para cada PR:

1. Comprueba que pertenece a la promoción 25-26 y a la carpeta personal acordada. Revisa que se mantienen los recursos y las pruebas oficiales.
2. Lee los requisitos del enunciado y consulta el resultado de las comprobaciones aplicables. Si falla alguna prueba de CI, pide al alumno que resuelva la incidencia y vuelva a ejecutarla.
3. Revisa la solución, los resultados y su justificación. Comprueba que el alumno entiende el código que entrega y puede explicar sus decisiones, especialmente si observas fragmentos copiados o resultados incongruentes.
4. Registra en GitHub los cambios concretos que debe realizar o aprueba la solución. Si el alumno modifica el código, revisa los resultados de los nuevos commits antes de integrarlos.
5. Integra la PR una vez satisfechos los requisitos. Deja registrada la aprobación docente; el hecho de fusionar una PR por sí solo no acredita que se haya revisado la solución.

En las entregas de código C de vuelo, comprueba que se cumplen las reglas del curso, incluida la prohibición de utilizar la sentencia `break`. Distingue las sentencias de C de los comentarios y de los comandos del depurador GDB.

## Cambio de profesor

Al cambiar el equipo docente, revisad las PR abiertas, las revisiones anteriores, las actividades en curso y sus comprobaciones. El nuevo profesor debe poder localizar el enunciado, la versión del recurso oficial, el commit revisado y las correcciones solicitadas a partir del historial del repositorio.

Conservad las calificaciones y las observaciones confidenciales en el registro autorizado por el equipo docente, fuera del repositorio público. Evitad publicar datos académicos innecesarios.

## Comprobaciones automáticas

La CI ejecuta las pruebas de los proyectos oficiales en el ordenador y las simulaciones SPICE. En las PR con cambios en carpetas personales, también comprueba las rutas y compila y ejecuta las pruebas de los proyectos afectados. El profesor debe contrastar esos resultados con los requisitos de cada actividad. La compilación ARM, las medidas de laboratorio y las comprobaciones temporales sobre hardware requieren sus propias pruebas.
