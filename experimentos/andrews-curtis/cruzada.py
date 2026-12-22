"""Guiada vs greedy en 5 particiones, con nodos y tiempo por caso.

Uso: cruzada.py CARPETA_SALIDA. Se puede relanzar: salta lo ya calculado.
greedy no depende de la particion, asi que se corre una vez por caso.
"""
import json
import os
import random
import sys
import time
from multiprocessing import Pool

import numpy as np

from ac_search import search
from ac_verify import verify
from ms_completo import casos
import guiada

SEMILLAS = [1, 2, 3, 4, 5]


def clave(c):
    return (c["n_ms"], tuple(c["w"]))


def medir(args):
    caso, usar_modelo = args
    score = guiada.puntuar if usar_modelo else None
    t = time.perf_counter()
    movs, nodos = search(caso["relatores"], "greedy", guiada.NODOS,
                         guiada.LARGO, score)
    t = time.perf_counter() - t
    if movs is not None:
        assert verify(caso["relatores"], movs, 2)
    return {"n_ms": caso["n_ms"], "w": caso["w"], "movimientos": movs,
            "nodos": nodos, "segundos": round(t, 3)}


def correr(ruta, lista, modelo):
    hechos = set()
    if os.path.exists(ruta):
        lineas = open(ruta).read().split("\n")[:-1]  # descarta linea cortada
        hechos = {clave(json.loads(l)) for l in lineas}
        open(ruta, "w").write("".join(l + "\n" for l in lineas))
    args = [(c, modelo is not None) for c in lista if clave(c) not in hechos]
    print(f"{os.path.basename(ruta)}: faltan {len(args)}", flush=True)
    if not args:
        return
    with Pool(initializer=guiada.iniciar, initargs=(modelo,)) as pool, \
            open(ruta, "a") as f:
        for i, r in enumerate(pool.imap_unordered(medir, args), 1):
            f.write(json.dumps(r, separators=(",", ":")) + "\n")
            f.flush()
            if i % 50 == 0:
                print(f"  {i}/{len(args)}", flush=True)


def particion(todos, semilla):
    palabras = sorted({tuple(c["w"]) for c in todos})
    random.Random(semilla).shuffle(palabras)
    return set(palabras[:int(0.3 * len(palabras))])


def main(carpeta):
    os.makedirs(carpeta, exist_ok=True)
    todos = casos()
    soluciones = json.load(open("ms_resueltos.json"))
    soluciones += [json.loads(l) for l in open("ms_pasada2.jsonl")]
    correr(f"{carpeta}/greedy.jsonl", todos, None)
    for s in SEMILLAS:
        prueba_w = particion(todos, s)
        datos = [e for c in soluciones if tuple(c["w"]) not in prueba_w
                 for e in guiada.estados(c)]
        x = np.array([guiada.feats(r) for r, _ in datos])
        y = np.log1p([d for _, d in datos])
        modelo = guiada.entrenar(x, y, semilla=s)
        test = [c for c in todos if tuple(c["w"]) in prueba_w]
        correr(f"{carpeta}/guiada_{s}.jsonl", test, modelo)
    print("fin", flush=True)


if __name__ == "__main__":
    main(sys.argv[1])
