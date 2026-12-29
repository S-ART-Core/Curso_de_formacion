"""Comprueba las rutas y compila los proyectos personales afectados por una PR."""

import argparse
from pathlib import Path
import subprocess
import tempfile

from check_delivery_paths import PREFIX, PROJECT, validate_paths


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", required=True, help="Commit base de la PR")
    args = parser.parse_args()
    base = subprocess.check_output(
        ["git", "rev-parse", "--verify", "--end-of-options", args.base + "^{commit}"],
        text=True,
    ).strip()
    raw = subprocess.check_output(
        ["git", "diff", "--name-only", "--no-renames", "-z", base + "...HEAD", "--"]
    )
    paths = [p.decode("utf-8", errors="surrogateescape") for p in raw.split(b"\0") if p]
    personal = [p for p in paths if p.startswith(PREFIX) and p != PREFIX + "README.md"]
    if not personal:
        print("Sin cambios en carpetas personales; se ejecutan las pruebas oficiales.")
        return 0
    students = {p[len(PREFIX):].split("/")[0] for p in personal}
    if len(students) != 1:
        print("La entrega debe pertenecer a una única carpeta personal.")
        return 1
    student = next(iter(students))
    errors = validate_paths(student, paths)
    if errors:
        print("\n".join(errors))
        return 1

    projects = set()
    for path in personal:
        parts = path[len(PREFIX + student + "/"):].split("/")
        if len(parts) >= 3 and parts[0] == "projects" and PROJECT.fullmatch(parts[1]):
            projects.add(parts[1])

    for project in sorted(projects):
        source = Path(PREFIX) / student / "projects" / project
        if not (source / "CMakeLists.txt").is_file():
            print(f"{project}: falta CMakeLists.txt.")
            return 1
        with tempfile.TemporaryDirectory(prefix="b3-ci-") as build:
            subprocess.run(["cmake", "-S", str(source), "-B", build], check=True)
            subprocess.run(["cmake", "--build", build], check=True)
            subprocess.run(["ctest", "--test-dir", build, "--output-on-failure",
                            "--no-tests=error"], check=True)
    print("Rutas válidas. Las pruebas automáticas no sustituyen la revisión docente.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
