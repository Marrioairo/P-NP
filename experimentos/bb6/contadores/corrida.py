"""Sigue el espacio en los desbordes reales: python3 corrida.py CARPETA_MAQUINA

Lineas E y P de py/budget/results/events_5.4e279.txt (del otro equipo): E es la cadena real en un desborde y P la que
predice su propia dinamica para el siguiente. La diferencia entre P y la E siguiente la pone el extremo del motor.
"""
import sys, os, math, collections
from fractions import Fraction
def espacio(k, w):
    r = 2 ** k
    for c in w: r = r // 3 if c == 'T' else 2 * r
    return r
E, P = {}, {}
FILAS_E, FILAS_P = {}, {}
for l in open(os.path.join(sys.argv[1], 'py/budget/results/events_5.4e279.txt')):
    f = l.split()
    if f and f[0] == 'E': E[int(f[1])] = espacio(int(f[2]), f[7].replace('-', '')); FILAS_E[int(f[1])] = int(f[2]) + len(f[7].replace('-', ''))
    if f and f[0] == 'P': P[int(f[1])] = espacio(int(f[2]), f[3].replace('-', '')); FILAS_P[int(f[1])] = int(f[2]) + len(f[3].replace('-', ''))
lg = lambda x: math.log2(x)
print('dinamica propia: espacio baja en %d de %d' % (sum(P[i] < E[i] for i in P), len(P)))
pares = [i for i in P if i + 1 in E]
m = {i: lg(E[i + 1]) - lg(P[i]) for i in pares}
t = {i: lg(E[i + 1]) - lg(E[i]) for i in pares}
print('extremo del motor, log2 del cambio de espacio en %d pares: min %.2f, max %.2f, media %.2f; baja en %d' % (len(m), min(m.values()), max(m.values()), sum(m.values()) / len(m), sum(v < -1e-9 for v in m.values())))
print('desborde a desborde: min %.2f, media %.2f' % (min(t.values()), sum(t.values()) / len(t)))
rel = min(E, key=lambda i: lg(E[i]) / (i + 1))
print('log2 del espacio: primero %.1f, ultimo %.1f; menor cociente log2(espacio)/(desborde+1): %.2f (desborde %d)' % (lg(E[min(E)]), lg(E[max(E)]), lg(E[rel]) / (rel + 1), rel))
peor = sorted(m, key=m.get)[:6]
print('peores pares:', [(i, round(m[i], 2), 'espacio 2^%.0f' % lg(E[i])) for i in peor])
# Las cadenas E se leen desde la cabeza del ultimo acarreo, que solo en algunos desbordes esta en el motor: en los
# demas faltan las filas mas cercanas al motor. engine_end.txt (del otro equipo) lista los pares leidos enteros.
import re
L = {}
for l in open(os.path.join(sys.argv[1], 'py/budget/results/engine_end.txt')):
    f = re.match(r'^\s*(\d+)\s+(brk|abs)\S*\s', l)
    if f and '/' not in l: L[int(f.group(1))] = None
ent = [i for i in L if i in P and i + 1 in E]
print('pares leidos enteros: %d; el motor baja el espacio en %d; media log2 %.2f' % (len(ent), sum(m[i] < 0 for i in ent), sum(m[i] for i in ent) / len(ent)))
baja = [i for i in pares if m[i] < -1e-9]
corta = [i for i in baja if FILAS_E[i + 1] < FILAS_P[i]]
print('bajadas: %d, de ellas con la cadena real registrada mas corta que la predicha: %d; resto: %s' % (len(baja), len(corta), sorted(set(baja) - set(corta))))
