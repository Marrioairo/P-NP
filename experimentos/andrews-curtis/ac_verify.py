"""Verificador de trivializaciones de Andrews-Curtis (AC).

Una presentacion es una lista de relatores; cada relator es una tupla de enteros
no nulos: 1..n son los generadores x1..xn y -k es el inverso de xk.

Movimientos AC:
  ("mul", i, j, s)  r_i <- r_i * r_j^s     (i != j, s = +1 o -1)
  ("inv", i)        r_i <- r_i^-1
  ("conj", i, g)    r_i <- g * r_i * g^-1  (g entero no nulo)

Meta: relatores = {x1, ..., xn} salvo orden e inversos (se permite reducir
ciclicamente, que es una secuencia de conjugaciones).
"""


def reduce_word(w):
    out = []
    for a in w:
        if out and out[-1] == -a:
            out.pop()
        else:
            out.append(a)
    return tuple(out)


def inverse(w):
    return tuple(-a for a in reversed(w))


def cyclic_reduce(w):
    w = reduce_word(w)
    while len(w) >= 2 and w[0] == -w[-1]:
        w = w[1:-1]
    return w


def apply_move(rels, move):
    rels = list(rels)
    kind = move[0]
    if kind == "mul":
        _, i, j, s = move
        if i == j or s not in (1, -1):
            raise ValueError(f"movimiento invalido: {move}")
        other = rels[j] if s == 1 else inverse(rels[j])
        rels[i] = reduce_word(rels[i] + other)
    elif kind == "inv":
        rels[move[1]] = inverse(rels[move[1]])
    elif kind == "conj":
        _, i, g = move
        if g == 0:
            raise ValueError(f"movimiento invalido: {move}")
        rels[i] = reduce_word((g,) + rels[i] + (-g,))
    else:
        raise ValueError(f"movimiento desconocido: {move}")
    return tuple(rels)


def is_trivial(rels, n):
    goal = set()
    for r in rels:
        r = cyclic_reduce(r)
        if len(r) != 1:
            return False
        goal.add(abs(r[0]))
    return goal == set(range(1, n + 1)) and len(rels) == n


def verify(start, moves, n):
    """True si aplicar `moves` a `start` deja la presentacion trivial."""
    rels = tuple(reduce_word(tuple(r)) for r in start)
    for m in moves:
        rels = apply_move(rels, m)
    return is_trivial(rels, n)


if __name__ == "__main__":
    import json
    import sys

    data = json.load(open(sys.argv[1]))
    ok = verify(
        [tuple(r) for r in data["relatores"]],
        [tuple(m) for m in data["movimientos"]],
        data["n"],
    )
    print("VALIDO" if ok else "NO VALIDO")
    sys.exit(0 if ok else 1)
