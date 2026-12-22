"""Escribe una solucion por caso resuelto, en el formato de lean/Main.lean.

Uso: python3 exportar_lean.py | lean/.lake/build/bin/comprobar
"""
import json

from ms_completo import casos


def clave(c):
    return (c["n_ms"], tuple(c["w"]))


def lineas(ruta):
    return [json.loads(l) for l in open(ruta)]


def main():
    rels = {clave(c): c["relatores"] for c in casos()}
    registros = json.load(open("ms_resueltos.json"))
    for ruta in ["ms_pasada2.jsonl", "rust_10000.jsonl"] + [
            f"cruzada/guiada_{s}.jsonl" for s in range(1, 6)]:
        registros += lineas(ruta)
    sol = {}
    for r in registros:
        if r["movimientos"] is not None:
            sol.setdefault(clave(r), r["movimientos"])
    for k, movs in sol.items():
        r, s = rels[k]
        print(" ".join(map(str, r)), " ".join(map(str, s)),
              ",".join(" ".join(map(str, m)) for m in movs), sep=";")


if __name__ == "__main__":
    main()
