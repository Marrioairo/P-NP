"""Segunda pasada sobre los casos sin resolver; guarda cada resultado al momento."""
import json
import sys
from multiprocessing import Pool

from ms_completo import resolver

NODOS, LARGO = 2000, 40

if __name__ == "__main__":
    casos = json.load(open("ms_sin_resolver.json"))["casos"]
    # Uso: ms_pasada2.py [desde] [salida]  (para retomar una corrida cortada)
    desde = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    salida = sys.argv[2] if len(sys.argv) > 2 else "ms_pasada2.jsonl"
    args = [(c, NODOS, LARGO) for c in casos[desde:]]
    n = 0
    with Pool() as pool, open(salida, "a") as f:
        for i, (caso, movs) in enumerate(pool.imap_unordered(resolver, args), 1):
            if movs is not None:
                n += 1
                f.write(json.dumps({**caso, "nodos": NODOS, "movimientos": movs},
                                   separators=(",", ":")) + "\n")
                f.flush()
            if i % 10 == 0:
                print(f"{i}/{len(args)} nuevos={n}", flush=True)
    print(f"fin: nuevos={n} sin_resolver={len(args) - n}")
