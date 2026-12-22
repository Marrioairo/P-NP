"""Segunda pasada sobre los casos sin resolver; guarda cada resultado al momento."""
import json
from multiprocessing import Pool

from ms_completo import resolver

NODOS, LARGO = 2000, 40

if __name__ == "__main__":
    casos = json.load(open("ms_sin_resolver.json"))["casos"]
    args = [(c, NODOS, LARGO) for c in casos]
    n = 0
    with Pool() as pool, open("ms_pasada2.jsonl", "w") as f:
        for i, (caso, movs) in enumerate(pool.imap_unordered(resolver, args), 1):
            if movs is not None:
                n += 1
                f.write(json.dumps({**caso, "nodos": NODOS, "movimientos": movs},
                                   separators=(",", ":")) + "\n")
                f.flush()
            if i % 50 == 0:
                print(f"{i}/{len(args)} nuevos={n}", flush=True)
    print(f"fin: nuevos={n} sin_resolver={len(args) - n}")
