"""Comprueba la regla de la 151878 contra la maquina literal.

B(x, y) = 0^inf 1^(2x) F> 1^y 0^inf.
"""
import unittest

TM = "1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE"
TABLA = [[None if t == "---" else (int(t[0]), 1 if t[1] == "R" else -1, "ABCDEF".index(t[2]))
          for t in (e[:3], e[3:])] for e in TM.split("_")]


def regla(x, y):
    """Siguiente (x, y), o None si se detiene."""
    d = 2 * x - y
    if d == -1:
        return None
    if d == -2:
        return 2 * x + 1, 0
    if d == 1:
        return 2, 4 * x - 2
    if d < 0:
        nx, n = 2 * x + 2, 2 * x + y + 1
    elif y % 2 == 0:
        nx, n = y + 2, 2 * x + y + 4
    else:
        nx, n = y + 3, 2 * x + y + 3
    return nx, n - 2 * nx


def como_B(cinta, pos, est):
    """(x, y) si la configuracion es B(x, y), si no None."""
    if est != 5:
        return None
    unos = [i for i, c in cinta.items() if c]
    if not unos:
        return None
    a, b = min(unos), max(unos)
    if b - a + 1 != len(unos) or not a <= pos <= b + 1 or (pos - a) % 2 or pos == a:
        return None
    return (pos - a) // 2, b + 1 - pos


def correr(cinta, pos, est, limite=10 ** 6):
    """Pasos hasta el siguiente B, o hasta el alto. Devuelve (B o None, pasos, pos)."""
    for p in range(1, limite):
        t = TABLA[est][cinta.get(pos, 0)]
        if t is None:
            return None, p, pos  # el paso que se detiene cuenta
        cinta[pos] = t[0]
        pos += t[1]
        est = t[2]
        if est == 5:
            b = como_B(cinta, pos, est)
            if b:
                return b, p, pos
    raise AssertionError("limite")


class Regla(unittest.TestCase):
    def test_arranque(self):
        self.assertEqual(correr({}, 0, 0)[:2], ((1, 0), 8))

    def test_regla(self):
        n = 0
        for x in range(1, 31):
            for y in range(0, 75):
                if (x, y) == (1, 1):  # fuera de la regla; nadie llega ahi
                    continue
                meta = regla(x, y)
                cinta = {i: 1 for i in range(2 * x + y)}
                pos, est, vistos = 2 * x, 5, []
                while True:
                    r = correr(cinta, pos, est)
                    if r[0] is None:
                        vistos.append(None)
                        break
                    vistos.append(r[0])
                    pos = r[2]
                    if r[0] == meta or len(vistos) > 3:
                        break
                self.assertEqual(vistos[-1], meta, (x, y, vistos))
                n += 1
        self.assertEqual(n, 30 * 75 - 1)

    def test_orbita_literal(self):
        """Los B que visita la maquina desde cinta en blanco son los de la regla."""
        cinta, pos, est, total, vistos = {}, 0, 0, 0, []
        while total < 10 ** 6:
            b, p, pos = correr(cinta, pos, est)
            total, est = total + p, 5
            vistos.append(b)
        z, i = (1, 0), 0
        while i < len(vistos) - 3:
            i = vistos.index(z, i)
            z = regla(*z)
        self.assertGreater(len(vistos), 100)


if __name__ == "__main__":
    unittest.main()
