# Herramientas de entrega

Utiliza `check_delivery_paths.py` para comprobar, antes de abrir una PR, que los archivos modificados están dentro de tu carpeta personal y siguen la estructura de las prácticas y los proyectos.

Desde la raíz del repositorio, después de registrar tus cambios con un commit:

```bash
python3 25-26/B3/tools/check_delivery_paths.py --student Nombre_Apellidos --base upstream/master
```

Sustituye el identificador por el acordado con el profesor. La referencia `upstream/master` debe corresponder al repositorio principal actualizado; también puedes indicar otra referencia local válida. El script compara los cambios que ya has registrado en Git sin ejecutar el código de las entregas.

Si necesitas comprobar el funcionamiento del validador:

```bash
python3 -m unittest discover -s 25-26/B3/tools -p 'test_*.py'
```

GitHub Actions ejecuta las comprobaciones del validador y, en las PR con cambios en carpetas personales, comprueba las rutas mediante `check_student_pr.py`. Este script también compila y ejecuta las pruebas de los proyectos afectados. El profesor debe comprobar que los identificadores corresponden a las actividades del libro y revisar el contenido y los resultados de la entrega.
