import unittest
from cadena import comprobar
from maquina import TRANS, desde, en_dominio, forma, regla


class Regla(unittest.TestCase):
    def test_arranque(self):
        # Desde la cinta en blanco, A(2, 9) aparece en el paso 52.
        cinta, t = {}, 0
        pos, estado = 0, "A"
        while t < 52:
            r = TRANS[estado, cinta.get(pos, 0)]
            cinta[pos] = r[0]
            pos += r[1]
            estado = r[2]
            t += 1
        self.assertEqual(forma(cinta, pos, estado), (2, 9))

    def test_regla_contra_maquina(self):
        n = 0
        for a in range(1, 41):
            for b in range(2, 91):
                if not en_dominio(a, b):
                    continue
                sig, dt = regla(a, b)
                # La maquina puede pasar por otros A(.,.) intermedios.
                # Se exige llegar a `sig` exactamente en dt pasos.
                self.assertEqual(self.avanzar(a, b, dt), sig, (a, b))
                n += 1
        self.assertGreater(n, 3400)

    def avanzar(self, a, b, dt):
        while dt > 0:
            tipo, v, t = desde(a, b, dt)
            dt -= t
            if tipo == "alto":
                self.assertEqual(dt, 0)
                return None
            if tipo == "limite":
                return "sin forma"
            a, b = v
        return a, b


class Cadena(unittest.TestCase):
    def tramos(self, cortes):
        """Orbita corta calculada con la regla y cortada en `cortes`."""
        res, v, i = [], (2, 9), 0
        for c in cortes:
            ini, t = [i, *v], 0
            while i < c:
                v, dt = regla(*v)
                t += dt
                i += 1
            res.append({"ini": ini, "fin": [i, *v], "alto": False, "pasos": str(t)})
        return res

    def test_acepta_y_suma(self):
        r = self.tramos([10, 25, 60])
        uno = self.tramos([60])
        self.assertEqual(comprobar(r)[2], comprobar(uno)[2])
        self.assertEqual(comprobar(r)[3], 3)
        # Los pasos sumados son los de la maquina literal (paso 52 + ...).
        r = self.tramos([12])
        z, _, pasos, _ = comprobar(r)
        cinta, pos, estado = {}, 0, "A"
        for _ in range(pasos):
            t = TRANS[estado, cinta.get(pos, 0)]
            cinta[pos] = t[0]
            pos += t[1]
            estado = t[2]
        self.assertEqual(forma(cinta, pos, estado), z[1:])

    def test_punto_falso_rompe_la_cadena(self):
        r = self.tramos([10, 25, 60])
        r[1]["ini"][1] += 1
        z, alto, _, n = comprobar(r)
        self.assertEqual((n, alto), (1, False))

    def test_contradiccion(self):
        r = self.tramos([10])
        otro = dict(r[0], pasos="1")
        with self.assertRaises(ValueError):
            comprobar(r + [otro])


if __name__ == "__main__":
    unittest.main()
