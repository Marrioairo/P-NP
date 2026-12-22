"""Linea base: busqueda greedy y BFS sobre presentaciones de 2 generadores."""
import heapq
import itertools
import json
import sys
import time
from collections import deque

from ac_verify import apply_move, inverse, is_trivial, reduce_word, verify

X, Y = 1, 2


def ak(n):
    """Akbulut-Kirby: x^n = y^(n+1), xyx = yxy."""
    return ((X,) * n + (-Y,) * (n + 1), (X, Y, X, -Y, -X, -Y))


def words_w(max_len):
    """Palabras reducidas con suma de exponentes 0 en x."""
    for length in range(1, max_len + 1):
        for w in itertools.product((X, -X, Y, -Y), repeat=length):
            if reduce_word(w) == w and w.count(X) == w.count(-X):
                yield w


def miller_schupp(n, w):
    """MS(n, w): x^-1 y^n x = y^(n+1), x = w."""
    r1 = (-X,) + (Y,) * n + (X,) + (-Y,) * (n + 1)
    return (r1, reduce_word((-X,) + tuple(w)))


def cyclic_moves(rels, i):
    """Reduce ciclicamente r_i registrando las conjugaciones usadas."""
    moves = []
    while len(rels[i]) >= 2 and rels[i][0] == -rels[i][-1]:
        m = ("conj", i, -rels[i][0])
        rels = apply_move(rels, m)
        moves.append(m)
    return rels, moves


def rotations(rels, i):
    """Todas las rotaciones de r_i (ya ciclicamente reducido)."""
    moves = []
    for _ in range(max(1, len(rels[i]))):
        yield rels, list(moves)
        if not rels[i]:
            return
        m = ("conj", i, -rels[i][0])
        rels = apply_move(rels, m)
        moves.append(m)


def key(rels):
    """Clave canonica salvo rotacion, inverso y orden."""
    def canon(w):
        return min(v[k:] + v[:k] for v in (w, inverse(w)) for k in range(len(v) or 1))
    return tuple(sorted(canon(r) for r in rels))


def neighbors(rels, max_len):
    seen = set()
    for i in (0, 1):
        j = 1 - i
        for base_i, mi in rotations(rels, i):
            for base, mj in rotations(base_i, j):
                for s in (1, -1):
                    m = ("mul", i, j, s)
                    new, red = cyclic_moves(apply_move(base, m), i)
                    if len(new[i]) <= max_len and new not in seen:
                        seen.add(new)
                        yield new, mi + mj + [m] + red


def search(start, method="greedy", max_nodes=20000, max_len=24, score=None):
    """score(rels) -> prioridad (menor primero); por defecto, el largo total."""
    score = score or (lambda r: sum(map(len, r)))
    # Devuelve (movimientos o None, nodos expandidos).
    rels = tuple(reduce_word(r) for r in start)
    prefix = []
    for i in (0, 1):
        rels, red = cyclic_moves(rels, i)
        prefix += red
    visited = {key(rels)}
    tie = itertools.count()
    frontier = deque() if method == "bfs" else []
    push = (frontier.append if method == "bfs"
            else lambda item: heapq.heappush(frontier, item))
    push((score(rels), next(tie), rels, prefix))
    expanded = 0
    while frontier and expanded < max_nodes:
        _, _, rels, path = (frontier.popleft() if method == "bfs"
                            else heapq.heappop(frontier))
        if is_trivial(rels, 2):
            return path, expanded
        expanded += 1
        for new, moves in neighbors(rels, max_len):
            k = key(new)
            if k not in visited:
                visited.add(k)
                item = (score(new), next(tie), new, path + moves)
                if is_trivial(new, 2):
                    return item[3], expanded
                push(item)
    return None, expanded


def main(max_nodes, max_n, max_w, bfs_nodes):
    cases = [(f"AK({n})", ak(n)) for n in (2, 3)]
    cases += [(f"MS({n},{list(w)})", miller_schupp(n, w))
              for n in range(1, max_n + 1) for w in words_w(max_w)]
    results = {}
    budget = {"greedy": max_nodes, "bfs": bfs_nodes}
    for method in budget:
        solved, t = [], time.time()
        for name, start in cases:
            moves, _ = search(start, method, budget[method])
            if moves is not None:
                assert verify(start, moves, 2), name
                solved.append({"caso": name, "n": 2, "relatores": start,
                               "movimientos": moves})
        results[method] = solved
        names = {s["caso"] for s in solved}
        print(f"{method}: {len(solved)}/{len(cases)} resueltos; "
              f"AK(2)={'AK(2)' in names} AK(3)={'AK(3)' in names}; "
              f"{time.time() - t:.0f}s", flush=True)
        with open("resultados_linea_base.json", "w") as f:
            json.dump({"parametros": {"max_nodos": budget, "max_largo": 24,
                                      "ms_n": max_n, "ms_largo_w": max_w},
                       "total_casos": len(cases), "resueltos": results}, f,
                      separators=(",", ":"))


if __name__ == "__main__":
    main(*(int(a) for a in (sys.argv[1:] or [500, 2, 5, 50])))
