"""Lanza el motor sobre lo que falte de la orbita y agrega a resultados.jsonl.

puntos.txt trae "visita a b" publicados por otro equipo. Solo sirven para
repartir el trabajo: cada tramo se recalcula entero y cadena.py exige que
termine justo donde empieza el siguiente. Un punto falso romperia la cadena.
"""
import json
import os
import subprocess
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
SALIDA = os.path.join(AQUI, "resultados.jsonl")
MOTOR = os.path.join(AQUI, "rust", "target", "release", "orbita")
SIN_FIN = 10 ** 15  # el ultimo tramo corre hasta detenerse


def leer_resultados(ruta=SALIDA):
    if not os.path.exists(ruta):
        return []
    res = []
    with open(ruta) as f:
        for linea in f:
            if linea.endswith("\n"):
                res.append(json.loads(linea))
    return res


def pendientes(puntos, res):
    """Lineas "n i0 a0 b0 i1" que faltan, siguiendo lo ya calculado."""
    sig = {tuple(r["ini"]): r for r in res}
    cola = []
    for n, p in enumerate(puntos):
        meta = puntos[n + 1][0] if n + 1 < len(puntos) else SIN_FIN
        z, alto = p, False
        while z in sig and z[0] < meta and not alto:
            alto = sig[z]["alto"]
            z = tuple(sig[z]["fin"])
        if not alto and z[0] < meta:
            cola.append((n, *z, meta))
    # El tramo del alto va primero, y los de numeros chicos (n < 2), que no
    # aprovechan AVX-512 y frenarian a los otros carriles, al final.
    ultimo = len(puntos) - 1
    cola.sort(key=lambda c: (c[0] != ultimo, c[0] < 2, c[1] - c[4]))
    return cola


def main():
    hilos = sys.argv[1] if len(sys.argv) > 1 else "4"
    with open(os.path.join(AQUI, "puntos.txt")) as f:
        puntos = [tuple(map(int, l.split())) for l in f]
    # Descarta una linea cortada a medias por un reinicio.
    if os.path.exists(SALIDA):
        with open(SALIDA, "rb+") as f:
            d = f.read()
            f.truncate(d.rfind(b"\n") + 1)
    cola = pendientes(puntos, leer_resultados())
    print(len(cola), "tramos pendientes", flush=True)
    if not cola:
        return
    entrada = os.path.join(AQUI, "cola.tmp")
    with open(entrada, "w") as f:
        f.writelines(" ".join(map(str, c)) + "\n" for c in cola)
    subprocess.run([MOTOR, entrada, SALIDA, hilos], check=True)


if __name__ == "__main__":
    main()
