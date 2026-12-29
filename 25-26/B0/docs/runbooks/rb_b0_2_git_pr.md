# B0.2 · Git y pull requests

En esta actividad aprenderás a presentar tu trabajo mediante una PR: creas una rama, haces commits, publicas los cambios y respondes a la revisión.

## 1. Clonar tu fork

Desde GitHub, crea un fork del repositorio del curso. Sustituye `tu_usuario` por tu usuario de GitHub en los comandos siguientes.

```bash
git clone https://github.com/tu_usuario/Curso_de_formacion.git
cd Curso_de_formacion
git status
```

## 2. Crear una rama

```bash
git checkout -b feature/25-26-tu_usuario-b01
git branch
```

## 3. Añadir la entrega

```bash
mkdir -p 25-26/B0/submissions/tu_usuario/B0.1
```

Guarda en esa carpeta los documentos, presentación y demás materiales que correspondan a B0.1 según la [guía](../block0_guide.pdf). Si añades un diagrama como archivo separado, guárdalo también aquí.

## 4. Commit y push

```bash
git add 25-26/B0/submissions/tu_usuario/B0.1/
git commit -m "docs: entrega B0.1"
git push -u origin feature/25-26-tu_usuario-b01
```

## 5. Abrir la pull request

En GitHub abre una PR desde tu rama hacia `master` del repositorio S-ART-Core/Curso_de_formacion. Utiliza un título como `25-26 | B0.1 | tu_usuario`. Describe lo que has añadido, completa la plantilla y solicita una revisión al equipo docente.

## 6. Responder a la revisión

Si te piden cambios, edita los archivos de la misma rama, haz commit y push y responde indicando qué has corregido.

## 7. Integración

El equipo docente integra la PR cuando cuenta con al menos una aprobación, se han resuelto las conversaciones y se ha completado la lista de comprobaciones.
