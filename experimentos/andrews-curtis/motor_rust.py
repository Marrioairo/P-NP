"""Puente con el motor en Rust: exporta casos, lee movimientos y los verifica.

Uso: motor_rust.py NODOS LARGO SALIDA.jsonl [--pendientes]
     motor_rust.py --comparar   (exige identidad con cruzada/greedy.jsonl)
Antes: cargo build --release --manifest-path rust/Cargo.toml
"""
import json
import subprocess
import sys

from ac_verify import verify
from ms_completo import casos

BINARIO = "rust/target/release/ac_motor"


def correr(lista, nodos, largo):
    entrada = "".join(
        f"{k};{' '.join(map(str, c['relatores'][0]))};"
        f"{' '.join(map(str, c['relatores'][1]))}\n"
        for k, c in enumerate(lista))
    proc = subprocess.Popen([BINARIO, str(nodos), str(largo)], text=True,
                            stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    proc.stdin.write(entrada)
    proc.stdin.close()
    for linea in proc.stdout:
        k, expandidos, segundos, texto = linea.rstrip("\n").split(";")
        caso = lista[int(k)]
        movs = None
        if texto != "-":
            movs = []
            for t in texto.split(","):
                p = t.split()
                nums = [int(a) for a in p[1:]]
                movs.append(["mul" if p[0] == "m" else "conj", *nums])
            assert verify(caso["relatores"], movs, 2), caso
        yield {"n_ms": caso["n_ms"], "w": caso["w"], "movimientos": movs,
               "nodos": int(expandidos), "segundos": float(segundos)}
    assert proc.wait() == 0


def clave(c):
    return (c["n_ms"], tuple(c["w"]))


def comparar():
    py = {clave(r): r for r in map(json.loads, open("cruzada/greedy.jsonl"))}
    rs = {clave(r): r for r in correr(casos(), 500, 24)}
    assert set(py) == set(rs)
    distintos = [k for k in py if py[k]["movimientos"] != rs[k]["movimientos"]
                 or py[k]["nodos"] != rs[k]["nodos"]]
    tp = sum(r["segundos"] for r in py.values())
    tr = sum(r["segundos"] for r in rs.values())
    print(f"casos={len(py)} distintos={len(distintos)} "
          f"resueltos={sum(r['movimientos'] is not None for r in rs.values())} "
          f"python={tp:.0f}s rust={tr:.1f}s aceleracion={tp / tr:.0f}x")


def main():
    if sys.argv[1] == "--comparar":
        return comparar()
    nodos, largo, salida = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    lista = casos()
    if "--pendientes" in sys.argv:
        hechos = {clave(c) for c in json.load(open("ms_resueltos.json"))}
        hechos |= {clave(json.loads(l)) for l in open("ms_pasada2.jsonl")}
        for s in range(1, 6):
            hechos |= {clave(r) for r in map(json.loads, open(f"cruzada/guiada_{s}.jsonl"))
                       if r["movimientos"] is not None}
        lista = [c for c in lista if clave(c) not in hechos]
    print("casos:", len(lista), flush=True)
    n = 0
    with open(salida, "w") as f:
        for i, r in enumerate(correr(lista, nodos, largo), 1):
            if r["movimientos"] is not None:
                n += 1
                f.write(json.dumps(r, separators=(",", ":")) + "\n")
                f.flush()
            if i % 50 == 0:
                print(f"{i}/{len(lista)} resueltos={n}", flush=True)
    print(f"fin: resueltos={n} de {len(lista)}")


if __name__ == "__main__":
    main()
