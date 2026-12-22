"""Verifica los resultados de cruzada/ e imprime la tabla."""
import json
import statistics as st

from ac_verify import verify
from cruzada import SEMILLAS, clave, particion
from ms_completo import casos


def leer(nombre):
    return {clave(r): r for r in map(json.loads, open(f"cruzada/{nombre}.jsonl"))}


todos = casos()
rels = {clave(c): c["relatores"] for c in todos}
G = leer("greedy")
assert len(G) == len(todos)
difs = []
print("| particion | casos | greedy | guiada | solo guiada | solo greedy |"
      " seg totales greedy | seg totales guiada | seg por resuelto g/guiada |")
print("|---|---|---|---|---|---|---|---|---|")
for s in SEMILLAS:
    M = leer(f"guiada_{s}")
    test = [clave(c) for c in todos if tuple(c["w"]) in particion(todos, s)]
    assert set(M) == set(test)
    for k in test:
        for r in (G[k], M[k]):
            if r["movimientos"] is not None:
                assert verify(rels[k], r["movimientos"], 2)
    g = {k for k in test if G[k]["movimientos"] is not None}
    m = {k for k in test if M[k]["movimientos"] is not None}
    tg = sum(G[k]["segundos"] for k in test)
    tm = sum(M[k]["segundos"] for k in test)
    difs.append(100 * (len(m) - len(g)) / len(test))
    print(f"| {s} | {len(test)} | {len(g)} | {len(m)} | {len(m - g)} | "
          f"{len(g - m)} | {tg:.0f} | {tm:.0f} | "
          f"{tg / len(g):.1f} / {tm / len(m):.1f} |")
    both = g & m
    print(f"<!-- s={s} mediana nodos {st.median(G[k]['nodos'] for k in both)}/"
          f"{st.median(M[k]['nodos'] for k in both)} seg "
          f"{st.median(G[k]['segundos'] for k in both):.3f}/"
          f"{st.median(M[k]['segundos'] for k in both):.3f} por n " +
          " ".join(f"{n}:{sum(k[0]==n for k in m)-sum(k[0]==n for k in g):+d}"
                   for n in range(1, 8)) + " -->")
print(f"diferencia en puntos porcentuales: media {st.mean(difs):.1f}, "
      f"min {min(difs):.1f}, max {max(difs):.1f}")
