import unittest

from check_delivery_paths import validate_paths


class DeliveryPathsTest(unittest.TestCase):
    def setUp(self):
        self.student = "Nombre_Apellidos"
        self.prefix = "26-27/B3/students/" + self.student + "/"

    def test_correct_delivery(self):
        paths = [
            self.prefix + "README.md",
            self.prefix + "progress.md",
            self.prefix + "exercises/software/C01_variables/C01_01/main.c",
            self.prefix + "exercises/hardware/PCB01_01/primer_circuito.kicad_sch",
            self.prefix + "projects/P01_programacion_c/src/main.c",
        ]
        self.assertEqual(validate_paths(self.student, paths), [])

    def test_unicode_filename(self):
        self.assertEqual(validate_paths(self.student, [self.prefix + "projects/P01/memoria de ejecución.md"]), [])

    def test_official_material_changed(self):
        self.assertTrue(validate_paths(self.student, ["26-27/B3/exercises/software/test.c"]))

    def test_other_student(self):
        self.assertTrue(validate_paths(self.student, ["26-27/B3/students/Otra_Persona/README.md"]))

    def test_other_cohort(self):
        self.assertTrue(validate_paths(self.student, ["25-26/B3/students/Nombre_Apellidos/README.md"]))

    def test_shared_workflow_changed(self):
        self.assertTrue(validate_paths(self.student, [".github/workflows/b3-tests.yml"]))

    def test_invalid_project(self):
        self.assertTrue(validate_paths(self.student, [self.prefix + "projects/P05/src/main.c"]))

    def test_unsafe_path(self):
        self.assertTrue(validate_paths(self.student, [self.prefix + "exercises/software/../main.c"]))

    def test_missing_activity_folder(self):
        self.assertTrue(validate_paths(self.student, [self.prefix + "exercises/software/main.c"]))

    def test_empty(self):
        self.assertTrue(validate_paths(self.student, []))

    def test_invalid_student(self):
        self.assertTrue(validate_paths("usuario", ["26-27/B3/students/usuario/README.md"]))


if __name__ == "__main__":
    unittest.main()
