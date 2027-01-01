"""Compila lean/Regla.lean y comprueba que su regla es la que usa el programa.

Necesita Lean 4 (probado con 4.34.0) en el PATH; sin el, la prueba se omite.
"""
import os
import shutil
import subprocess
import tempfile
import unittest

from test_regla import regla

AQUI = os.path.dirname(os.path.abspath(__file__))
NX, NY = 60, 200


@unittest.skipUnless(shutil.which("lean"), "falta lean")
class Lean(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with open(os.path.join(AQUI, "lean", "Regla.lean")) as f:
            cls.fuente = f.read()
        extra = f"""
#eval do
  for x in List.range {NX} do
    for y in List.range {NY} do
      IO.println (match M151878.regla x y with
        | none => s!"R {{x}} {{y}} alto" | some (a, b) => s!"R {{x}} {{y}} {{a}} {{b}}")
"""
        with tempfile.TemporaryDirectory() as d:
            ruta = os.path.join(d, "Prueba.lean")
            with open(ruta, "w") as f:
                f.write(cls.fuente + extra)
            cls.r = subprocess.run(["lean", ruta], capture_output=True, text=True, timeout=300)

    def test_compila_sin_huecos(self):
        self.assertEqual(self.r.returncode, 0, self.r.stdout[:2000] + self.r.stderr[:2000])
        ax = [l for l in self.r.stdout.splitlines() if "depends on axioms" in l]
        self.assertEqual(len(ax), 3)
        for l in ax:
            usados = set(l.split("[")[1].rstrip("]").split(", "))
            self.assertLessEqual(usados, {"propext", "Classical.choice", "Quot.sound"}, l)

    def test_misma_regla(self):
        casos = [l.split() for l in self.r.stdout.splitlines() if l.startswith("R ")]
        self.assertEqual(len(casos), NX * NY)
        for _, x, y, *z in casos:
            esperado = regla(int(x), int(y))
            self.assertEqual(None if z == ["alto"] else tuple(map(int, z)), esperado, (x, y))


if __name__ == "__main__":
    unittest.main()
