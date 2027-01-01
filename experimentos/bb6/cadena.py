"""Comprueba que resultados.jsonl es una sola orbita desde A(2, 9) hasta el alto.

uso: python3 cadena.py [--parcial]
"""
import sys
from lanzar import leer_resultados


def comprobar(res):
    """Sigue la cadena desde (0, 2, 9). Devuelve (ultimo estado, alto, pasos, tramos)."""
    sig = {}
    for r in res:
        k = tuple(r["ini"])
        if k in sig and sig[k] != r:
            raise ValueError(f"dos resultados distintos desde {k}")
        sig[k] = r
    z, alto, pasos, n = (0, 2, 9), False, 52, 0
    while not alto and z in sig:
        r = sig[z]
        fin = tuple(r["fin"])
        if fin[0] <= z[0] and not r["alto"]:
            raise ValueError(f"tramo sin avance en {z}")
        z, alto = fin, r["alto"]
        pasos += int(r["pasos"])
        n += 1
    if alto and z[2] != 3:
        raise ValueError("alto fuera de A(a, 3)")
    return z, alto, pasos, n


if __name__ == "__main__":
    res = leer_resultados()
    hechas = sum(r["fin"][0] - r["ini"][0] for r in {tuple(r["ini"]): r for r in res}.values())
    print(f"visitas calculadas en total: {hechas:,}")
    z, alto, pasos, n = comprobar(res)
    print(f"cadena continua desde A(2, 9): {n} tramos, hasta la visita {z[0]:,}: A({z[1]}, {z[2]})")
    if alto:
        print(f"SE DETIENE tras {pasos:,} pasos desde la cinta en blanco")
    else:
        print("La cadena aun no llega al alto.")
        sys.exit(0 if "--parcial" in sys.argv else 1)
