"""Intenta refutar el teorema del espacio (ver README) antes y despues de demostrarlo en Lean.

    python3 probar_espacio.py CARPETA_MAQUINA SEMILLA N

CARPETA_MAQUINA: holdouts/1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA--- de busy-beaver-explorer (commit a2d812c0).
`casc`, `check_chain` y el registro de desbordes son del otro equipo; `espacio` y las comprobaciones son nuestras.
"""
import os, sys, random, collections
base, semilla, n = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
sys.path.insert(0, os.path.join(base, 'py', 'transient'))
sys.argv = sys.argv[:1]
import casc as C

T1 = ('t1', None)

def espacio(rs, k):
    """2^k; cada digito duplica; cada bloque 110 divide entre 3 (hacia abajo)."""
    r = 2 ** k
    for x in reversed(rs):
        r = r // 3 if x == T1 else 2 * r
    return r

def cabe(rows, n): return C.pabsorb(rows, n) is not None

def capacidad(rows):
    if not rows: return 0
    lo, hi = 0, 1
    while cabe(rows, hi): lo, hi = hi, 2 * hi
    while hi - lo > 1:
        m = (lo + hi) // 2
        if cabe(rows, m): lo = m
        else: hi = m
    return lo

res = collections.Counter()
rng = random.Random(semilla)
for _ in range(n):
    p = rng.random()
    rs = [T1 if rng.random() < p else ('t0', rng.random() < .5) for _ in range(rng.randint(0, 30))]
    k = rng.randint(0, 25)
    e, r = espacio(rs, k), C.casc(rs, k)
    if e == 0:
        res['espacio 0: ' + ('casc falla' if r is None else 'casc funciona igual')] += 1; continue
    if r is None: res['REFUTADO: espacio > 0 y casc falla'] += 1; continue
    cap = capacidad(C.rows_of(r[1]))
    res['espacio > 0: ' + ('bien' if cap >= e - 1 else 'REFUTADO en la capacidad') + (', cota exacta' if cap == e - 1 else '')] += 1
    # la cota anterior y la densidad deben implicar espacio > 0
for _ in range(n // 20):          # contra la maquina, celda por celda, en cadenas que la cota anterior no cubria
    rs = [rng.choice([T1, ('t0', False), ('t0', True)]) for _ in range(rng.randint(1, 9))]
    t = rs.count(T1); k = rng.randint(0, 4 * t + 1)
    if espacio(rs, k) == 0 or k >= 4 * t + 2: continue
    kind, ok = C.check_chain(rs, k, 300)
    res['maquina, fuera de k >= 4t+2: ' + ('no comparada' if ok is None else 'coincide' if ok else 'REFUTADO')] += 1
viejo = nuevo = tot = 0; menor = None
for l in open(os.path.join(base, 'py', 'budget', 'results', 'events_5.4e279.txt')):
    f = l.split()
    if not f or f[0] != 'E': continue
    k, t, w = int(f[2]), int(f[3]), f[7].replace('-', '')
    rs = [T1 if c == 'T' else ('t0', c == '1') for c in reversed(w)]
    e = espacio(rs, k); tot += 1; viejo += k >= 4 * t + 2; nuevo += e > 0
    m = e.bit_length() - (k - 4 * t)
    if menor is None or e < menor[0]: menor = (e, int(f[1]), k, t)
for a, b in sorted(res.items()): print('%7d  %s' % (b, a))
print('desbordes reales: %d; cumplen k >= 4t+2: %d; espacio > 0: %d; menor espacio %d (desborde %d, k=%d, t=%d)' % ((tot, viejo, nuevo) + menor))
sys.exit(any('REFUTADO' in a for a in res))
