import unittest
from check_delivery_paths import validate_paths


class DeliveryPathsTest(unittest.TestCase):
    student = "Nombre_Apellidos"

    def test_valid_personal_and_exercises(self):
        paths = [
            "25-26/B3/students/Nombre_Apellidos/README.md",
            "25-26/B3/students/Nombre_Apellidos/progress.md",
            "25-26/B3/students/Nombre_Apellidos/exercises/software/C01/main.c",
            "25-26/B3/students/Nombre_Apellidos/exercises/electronics/ELEC01/sim.cir",
            "25-26/B3/students/Nombre_Apellidos/exercises/pcb/PCB01/board.kicad_sch",
            "25-26/B3/students/Nombre_Apellidos/exercises/integration/INT01/report.md",
            "25-26/B3/students/Nombre_Apellidos/projects/P01_programacion_c/src/sample_validation.c",
        ]
        self.assertEqual(validate_paths(self.student, paths), [])

    def test_reject_other_student(self):
        self.assertTrue(validate_paths(self.student, ["25-26/B3/students/Otro_Estudiante/README.md"]))

    def test_reject_official_b3_file(self):
        self.assertTrue(validate_paths(self.student, ["25-26/B3/docs/curso.pdf"]))

    def test_reject_other_blocks(self):
        self.assertTrue(validate_paths(self.student, ["25-26/B0/README.md"]))
        self.assertTrue(validate_paths(self.student, ["25-26/B1/README.md"]))
        self.assertTrue(validate_paths(self.student, ["25-26/B2/docs/README.md"]))

    def test_reject_26_27_cohort(self):
        self.assertTrue(validate_paths(self.student, ["26-27/B3/students/Nombre_Apellidos/README.md"]))


if __name__ == "__main__":
    unittest.main()
