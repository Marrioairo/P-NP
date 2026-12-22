"""Greedy sobre MS(n, w) con n <= 7 y |w| <= 7, en dos pasadas."""
import json
import time
from multiprocessing import Pool

from ac_search import cyclic_moves, key, miller_schupp, search, words_w
from ac_verify import verify

PASADAS = [(500, 24), (10000, 40)]  # (max_nodos, max_largo_relator)


def casos():
    """Una presentacion por clase (rotacion, inverso, orden de relatores)."""
    vistos, out = set(), []
    for n in range(1, 8):
        for w in words_w(7):
            rels = miller_schupp(n, w)
            red = rels
            for i in (0, 1):
                red, _ = cyclic_moves(red, i)
            k = key(red)
            if k not in vistos:
                vistos.add(k)
                out.append({"n_ms": n, "w": list(w), "relatores": rels})
    return out


def resolver(args):
    caso, nodos, largo = args
    movs, _ = search(caso["relatores"], "greedy", nodos, largo)
    if movs is not None:
        assert verify(caso["relatores"], movs, 2)
    return caso, movs


if __name__ == "__main__":
    pendientes = casos()
    total = len(pendientes)
    print("casos:", total, flush=True)
    resueltos = []
    with Pool() as pool:
        for nodos, largo in PASADAS:
            t, quedan = time.time(), []
            args = [(c, nodos, largo) for c in pendientes]
            for i, (caso, movs) in enumerate(pool.imap_unordered(resolver, args), 1):
                if movs is None:
                    quedan.append(caso)
                else:
                    resueltos.append({**caso, "nodos": nodos, "movimientos": movs})
                if i % 200 == 0:
                    print(f"  {i}/{len(args)} sin resolver={len(quedan)} "
                          f"{time.time() - t:.0f}s", flush=True)
            pendientes = sorted(quedan, key=lambda c: (c["n_ms"], len(c["w"]), c["w"]))
            print(f"pasada {nodos}/{largo}: quedan {len(pendientes)}/{total} "
                  f"en {time.time() - t:.0f}s", flush=True)
            with open("ms_sin_resolver.json", "w") as f:
                json.dump({"total": total, "pasada": [nodos, largo],
                           "casos": pendientes}, f, separators=(",", ":"))
            with open("ms_resueltos.json", "w") as f:
                json.dump(resueltos, f, separators=(",", ":"))
