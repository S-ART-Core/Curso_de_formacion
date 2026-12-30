# Guía de entregas de B3

Trabaja dentro de tu carpeta personal y utiliza las pull requests (PR) para presentar tus actividades. Así podremos revisar tu trabajo y consultar su evolución a lo largo del curso.

## Carpeta de trabajo

Antes de empezar, acuerda con el profesor el nombre de tu carpeta. Separa el nombre y los apellidos con guiones bajos y utiliza letras ASCII para evitar problemas con las rutas. Si dos estudiantes tienen el mismo nombre, acordaremos identificadores distintos.

El repositorio es público: tanto los archivos que subas como los comentarios de las PR serán visibles. Si necesitas preservar tu identidad puedes acordar otro identificador con el profesor. Evita incluir correos personales, números de identificación, calificaciones privadas u otros datos innecesarios.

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

En `exercises/`, conserva la organización de los ejercicios oficiales. En `projects/`, utiliza el nombre de la carpeta del proyecto que estés realizando. Puedes crear estas carpetas a medida que avances.

## Preparar una PR

1. Sincroniza tu fork con la rama `master` del repositorio principal antes de comenzar una actividad.
2. Crea una rama propia y copia a tu carpeta los archivos de partida que necesites. Conserva los ejemplos, pruebas y contratos oficiales.
3. Resuelve la actividad, ejecuta las comprobaciones del enunciado y explica cómo has obtenido el resultado.
4. Abre una PR hacia `master` e indica los identificadores de las actividades que entregas. Puedes agrupar ejercicios de una misma unidad si el profesor lo indica; guarda cada solución en su carpeta.
5. Si el profesor te pide cambios, hazlos en la misma rama y vuelve a ejecutar las pruebas después de cada modificación.

Incluye el código fuente, los pasos para compilarlo o ejecutarlo y las evidencias del enunciado. En electrónica, conserva los archivos fuente de KiCad y explica tus decisiones de diseño. Puedes utilizar la [plantilla de memoria](../templates/memoria.md) cuando corresponda.

## Aceptación

La entrega se acepta una vez superadas las comprobaciones automáticas que exige la actividad y revisada la solución por el profesor. Las pruebas oficiales se mantienen separadas del código del estudiante.

Consulta los [criterios de revisión](../evaluation/README.md). GitHub Actions comprueba los materiales oficiales. Cuando una PR modifica una carpeta personal, comprueba también las rutas y compila y ejecuta las pruebas de los proyectos afectados. El profesor revisará además los requisitos del enunciado, tus resultados y las decisiones que has tomado.
