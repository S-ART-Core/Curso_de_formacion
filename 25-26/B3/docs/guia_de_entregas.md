# Guía de entregas de B3

Las soluciones de cada estudiante se conservan dentro del repositorio común, en una carpeta personal. El equipo docente revisa las pull requests (PR) y mantiene un registro de la evolución de cada entrega.

## Carpeta de trabajo

Antes de empezar, acuerda con el equipo docente el identificador de tu carpeta. Utiliza el nombre y los apellidos separados por guiones bajos, con letras ASCII para que las rutas funcionen en las distintas herramientas. Si existen dos personas con el mismo nombre, se acordará un identificador distinto.

El repositorio es público: las carpetas, las entregas y las conversaciones de las PR serán visibles. El equipo docente podrá acordar un identificador no identificativo cuando sea necesario. No incluyas correos personales, números de identificación, calificaciones privadas ni otros datos innecesarios.

```text
25-26/B3/students/Nombre_Apellidos/
  README.md
  progress.md
  exercises/
    software/
    hardware/
    electronics/
    pcb/
    integration/
  projects/
```

Dentro de `exercises/`, reproduce la organización del material oficial de cada actividad. Dentro de `projects/`, utiliza el nombre de la carpeta del proyecto correspondiente. Crea estas carpetas a medida que se abran las actividades; no necesitas preparar todas de antemano.

## Preparar una PR

1. Sincroniza tu fork con la rama `master` del repositorio principal antes de comenzar una actividad.
2. Crea una rama propia y copia los archivos de partida necesarios a tu carpeta personal. Conserva los ejemplos, pruebas y contratos oficiales.
3. Completa la actividad, ejecuta las comprobaciones indicadas y registra cómo has obtenido el resultado.
4. Abre una PR hacia `master` con los códigos de las actividades que entregas. Puedes agrupar ejercicios de una misma unidad si el profesor lo indica; mantén cada solución localizable.
5. Atiende los comentarios en la misma rama y vuelve a ejecutar las pruebas después de cada modificación.

Incluye el código fuente, las instrucciones de compilación o ejecución y las evidencias que pida el enunciado. En electrónica, conserva las fuentes originales de KiCad y las justificaciones pertinentes. Utiliza la [plantilla de memoria](../templates/memoria.md) cuando corresponda.

## Aceptación

La entrega se acepta cuando las comprobaciones automáticas exigidas por la actividad han terminado con éxito y el profesor ha revisado la solución. El código de prueba oficial permanece separado del trabajo del estudiante.

Consulta los [criterios de revisión](../evaluation/README.md). La comprobación de rutas que se incluye en B3 ayuda a detectar archivos fuera de tu carpeta, pero no sustituye las pruebas funcionales ni la aprobación docente. La CI comprueba los materiales oficiales y, cuando una PR modifica proyectos de una carpeta personal, ejecuta las comprobaciones de compilación de los proyectos afectados. La revisión docente sigue siendo necesaria para aceptar los requisitos de cada actividad.
