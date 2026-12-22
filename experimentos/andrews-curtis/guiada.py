"""Busqueda guiada por un modelo aprendido, comparada con greedy.

Los casos se separan por palabra w en entrenamiento (70 %) y prueba (30 %)
ANTES de entrenar. El modelo solo ve soluciones de casos de entrenamiento.
"""
import json
import random
import sys
from multiprocessing import Pool

import numpy as np

from ac_search import cyclic_moves, search
from ac_verify import apply_move, is_trivial, reduce_word, verify
from ms_completo import casos

NODOS, LARGO = 500, 24
LETRAS = {1: 0, -1: 1, 2: 2, -2: 3}


def feats(rels):
    """Rasgos invariantes a rotacion, inverso y orden de los relatores."""
    por_relator = []
    for r in sorted(rels, key=len):
        big, tri = np.zeros(16), np.zeros(64)
        for w in (r, tuple(-a for a in reversed(r))):
            n = len(w)
            for i in range(n):
                a, b, c = (LETRAS[w[(i + d) % n]] for d in range(3))
                big[4 * a + b] += 0.5
                tri[16 * a + 4 * b + c] += 0.5
        sx = abs(r.count(1) - r.count(-1))
        sy = abs(r.count(2) - r.count(-2))
        por_relator.append(np.concatenate(([len(r), sx, sy], big, tri)) / 8.0)
    return np.concatenate(por_relator)


def reducido(rels):
    for i in (0, 1):
        rels, _ = cyclic_moves(rels, i)
    return rels


def estados(caso):
    """Estados a lo largo de una solucion, con los pasos 'mul' que faltan."""
    rels = tuple(reduce_word(tuple(r)) for r in caso["relatores"])
    camino = []
    for m in caso["movimientos"]:
        m = tuple(m)
        if m[0] == "mul":
            camino.append(reducido(rels))
        rels = apply_move(rels, m)
    camino.append(reducido(rels))
    assert is_trivial(rels, 2)
    return [(s, len(camino) - 1 - k) for k, s in enumerate(camino)]


def entrenar(x, y, semilla=0, epocas=60):
    """Red de una capa oculta con Adam; predice log(1 + pasos restantes)."""
    rng = np.random.default_rng(semilla)
    d, h = x.shape[1], 64
    p = [rng.normal(0, 1 / np.sqrt(d), (d, h)), np.zeros(h),
         rng.normal(0, 1 / np.sqrt(h), h), np.array(y.mean())]
    m = [np.zeros_like(a) for a in p]
    v = [np.zeros_like(a) for a in p]
    t = 0
    for _ in range(epocas):
        orden = rng.permutation(len(x))
        for ini in range(0, len(x), 128):
            idx = orden[ini:ini + 128]
            xb, yb = x[idx], y[idx]
            z = xb @ p[0] + p[1]
            a = np.maximum(z, 0)
            err = (a @ p[2] + p[3] - yb) / len(idx)
            da = np.outer(err, p[2]) * (z > 0)
            g = [xb.T @ da + 1e-4 * p[0], da.sum(0), a.T @ err + 1e-4 * p[2],
                 np.array(err.sum())]
            t += 1
            for k in range(4):
                m[k] = 0.9 * m[k] + 0.1 * g[k]
                v[k] = 0.999 * v[k] + 0.001 * g[k] ** 2
                p[k] = p[k] - 2e-3 * (m[k] / (1 - 0.9 ** t)) / (
                    np.sqrt(v[k] / (1 - 0.999 ** t)) + 1e-8)
    return p


def predecir(p, x):
    return np.maximum(x @ p[0] + p[1], 0) @ p[2] + p[3]


MODELO = None


def iniciar(p):
    global MODELO
    MODELO = p


def puntuar(rels):
    if is_trivial(rels, 2):
        return -1e9
    return float(predecir(MODELO, feats(rels)))


def evaluar(caso):
    out = {"n_ms": caso["n_ms"], "w": caso["w"], "relatores": caso["relatores"]}
    for nombre, score in (("greedy", None), ("guiada", puntuar)):
        movs, nodos = search(caso["relatores"], "greedy", NODOS, LARGO, score)
        if movs is not None:
            assert verify(caso["relatores"], movs, 2)
        out[nombre] = movs
        out["nodos_" + nombre] = nodos
    return out


def main(salida):
    todos = casos()
    palabras = sorted({tuple(c["w"]) for c in todos})
    random.Random(0).shuffle(palabras)
    prueba_w = set(palabras[:int(0.3 * len(palabras))])
    soluciones = json.load(open("ms_resueltos.json"))
    soluciones += [json.loads(l) for l in open("ms_pasada2.jsonl")]
    train = [c for c in soluciones if tuple(c["w"]) not in prueba_w]
    datos = [e for c in train for e in estados(c)]
    x = np.array([feats(s) for s, _ in datos])
    y = np.log1p([d for _, d in datos])
    modelo = entrenar(x, y)
    test = [c for c in todos if tuple(c["w"]) in prueba_w]
    print(f"soluciones_train={len(train)} estados={len(datos)} "
          f"error_train={np.abs(predecir(modelo, x) - y).mean():.3f} "
          f"casos_prueba={len(test)}", flush=True)
    g = m = 0
    with Pool(initializer=iniciar, initargs=(modelo,)) as pool, \
            open(salida, "w") as f:
        for i, r in enumerate(pool.imap_unordered(evaluar, test), 1):
            f.write(json.dumps(r, separators=(",", ":")) + "\n")
            f.flush()
            g += r["greedy"] is not None
            m += r["guiada"] is not None
            if i % 25 == 0:
                print(f"{i}/{len(test)} greedy={g} guiada={m}", flush=True)
    print(f"fin: greedy={g} guiada={m} de {len(test)}")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "guiada_resultados.jsonl")
