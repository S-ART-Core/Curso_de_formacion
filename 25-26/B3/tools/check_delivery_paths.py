"""Comprueba las rutas modificadas por una entrega de B3 (promocion 25-26)."""

import argparse
import re
import subprocess
import sys

PREFIX = "25-26/B3/students/"
STUDENT = re.compile(r"[A-Za-z0-9]+(?:_[A-Za-z0-9]+)+")
PROJECT = re.compile(r"P0[1-4](?:_[a-z0-9_]+)?")
EXERCISE_AREAS = ("software", "hardware", "electronics", "pcb", "integration")


def validate_paths(student, paths):
    if not STUDENT.fullmatch(student):
        return ["El identificador debe contener nombres separados por guiones bajos."]

    errors = []
    prefix = PREFIX + student + "/"
    if not paths:
        errors.append("No se han encontrado cambios confirmados en la entrega.")

    for path in paths:
        if not path.startswith(prefix):
            errors.append(f"{path}: archivo fuera de la carpeta personal de 25-26/B3.")
            continue

        parts = path[len(prefix):].split("/")
        if any(part in ("", ".", "..") or "\\" in part or any(ord(char) < 32 for char in part) for part in parts):
            errors.append(f"{path}: nombre de archivo o carpeta no admitido.")
            continue

        personal_doc = len(parts) == 1 and parts[0] in ("README.md", "progress.md")
        exercise = (
            len(parts) >= 4
            and parts[0] == "exercises"
            and parts[1] in EXERCISE_AREAS
        )
        project = len(parts) >= 3 and parts[0] == "projects" and PROJECT.fullmatch(parts[1])
        if not (personal_doc or exercise or project):
            errors.append(f"{path}: utiliza la estructura de ejercicios o proyectos de B3.")

    return errors


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--student", required=True, help="Identificador de la carpeta personal")
    parser.add_argument("--base", required=True, help="Referencia de Git del repositorio principal")
    args = parser.parse_args()

    try:
        base = subprocess.check_output(
            ["git", "rev-parse", "--verify", "--end-of-options", args.base + "^{commit}"],
            stderr=subprocess.PIPE, text=True,
        ).strip()
        raw = subprocess.check_output(
            ["git", "diff", "--name-only", "--no-renames", "-z", base + "...HEAD", "--"],
            stderr=subprocess.PIPE,
        )
        paths = [path.decode("utf-8", errors="surrogateescape") for path in raw.split(b"\0") if path]
    except (OSError, subprocess.CalledProcessError) as error:
        print(f"No se ha podido obtener el diff de Git: {error}", file=sys.stderr)
        return 2

    errors = validate_paths(args.student, paths)
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print(f"Rutas de entrega validas: {len(paths)} archivos. Queda por comprobar su contenido.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
