# Herramientas de entrega

`check_delivery_paths.py` verifica que los archivos modificados por una entrega permanecen dentro de la carpeta personal acordada y siguen la organización general de las prácticas y los proyectos.

Desde la raíz del repositorio, después de hacer commit de tus cambios:

```bash
python3 26-27/B3/tools/check_delivery_paths.py --student Nombre_Apellidos --base upstream/master
```

Sustituye el identificador por el acordado con el profesor. La referencia `upstream/master` debe corresponder al repositorio principal actualizado; también puedes indicar otra referencia local válida. El script examina los cambios ya confirmados en Git y no ejecuta código de las entregas.

Para probar el propio validador:

```bash
python3 -m unittest discover -s 26-27/B3/tools -p 'test_*.py'
```

Esta comprobación no valida los identificadores contra un catálogo definitivo, los contenidos ni las pruebas técnicas. El equipo docente deberá contrastar la ruta con la actividad oficial. No se utiliza todavía como check requerido de GitHub Actions; se integrará con los validadores oficiales al publicar el bloque.
