"""Maquina BB(6) 8084: simulacion literal y regla A(a, b).

A(a, b) es la configuracion 1^a 0 C> 1^b: a unos, un cero, y la cabeza en
estado C sobre el primero de b unos (el resto de la cinta en blanco).
"""

TABLA = "1RB1LC_1LC1RD_1LA0LB_0RB1RE_1RF0RA_---0RC"


def leer(tabla):
    trans = {}
    for i, fila in enumerate(tabla.split("_")):
        for s in (0, 1):
            t = fila[3 * s:3 * s + 3]
            trans["ABCDEF"[i], s] = None if t == "---" else (
                int(t[0]), 1 if t[1] == "R" else -1, t[2])
    return trans


TRANS = leer(TABLA)


def forma(cinta, pos, estado):
    """Devuelve (a, b) si la configuracion es exactamente A(a, b)."""
    if estado != "C" or not cinta.get(pos):
        return None
    unos = {p for p, s in cinta.items() if s}
    if pos - 1 in unos:
        return None
    a = 0
    while pos - 2 - a in unos:
        a += 1
    b = 0
    while pos + b in unos:
        b += 1
    return (a, b) if a >= 1 and a + b == len(unos) else None


def correr(cinta, pos, estado, limite):
    """Avanza hasta el siguiente A(a, b) o hasta detenerse.

    Devuelve ("A", (a, b), pasos), ("alto", None, pasos) o ("limite", None, pasos).
    La transicion que se detiene cuenta como un paso.
    """
    for t in range(1, limite + 1):
        r = TRANS[estado, cinta.get(pos, 0)]
        if r is None:
            return "alto", None, t
        cinta[pos] = r[0]
        pos += r[1]
        estado = r[2]
        # Filtro barato antes de mirar toda la cinta.
        if estado == "C" and cinta.get(pos) and not cinta.get(pos - 1):
            v = forma(cinta, pos, estado)
            if v:
                return "A", v, t
    return "limite", None, limite


def desde(a, b, limite):
    cinta = {i: 1 for i in range(a)}
    cinta.update({a + 1 + i: 1 for i in range(b)})
    return correr(cinta, a + 1, "C", limite)


def regla(a, b):
    """Siguiente visita y pasos: ((a', b'), dT). a' = None si se detiene."""
    if b == 3:
        return None, 11
    if b == 2:
        return (a - 3, 7), 25
    if a >= b:
        return (a - b + 1, 2 * b + 3), 2 * b * b + b + 5
    if b == a + 1:
        return (4, 2 * a + 4), 2 * a * a + 5 * a + 7
    if b == a + 2:
        return (1, 2 * a + 7), 2 * a * a + 9 * a + 23
    if a % 2 and b == a + 3:
        return (2 * a + 1, 9), 2 * a * a + 12 * a + 39
    if a % 2 == 0:
        return (2 * a + 4, b - a - 1), 2 * a * a + 12 * a - 1
    return (2 * a + 3, b - a), 2 * a * a + 12 * a + 13


def en_dominio(a, b):
    return a >= 1 and b >= 2 and (b != 2 or a >= 4) and (b != 3 or a >= 2)
