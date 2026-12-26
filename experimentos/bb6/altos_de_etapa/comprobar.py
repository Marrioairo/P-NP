"""Simulador aparte: lee las cintas de los .lean y comprueba el numero de pasos hasta el alto.  python3 comprobar.py"""
import glob, os, re
mal = 0
for f in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), '*', '*.lean'))):
    s = open(f).read(); M = os.path.basename(os.path.dirname(f)); T = M.split('_')
    l, r = [[x.strip() == 'true' for x in g.split(',')] for g in re.search(r'FCfg St := ⟨\[(.*?)\], \[(.*?)\], \.A⟩', s).groups()]
    n = int(re.search(r'steps (\d+) cinta', s).group(1))
    t = {i: int(v) for i, v in enumerate(r)}; t.update({-1 - i: int(v) for i, v in enumerate(l)})
    q, p, k = 0, 0, 0
    while k <= n + 5:
        a = T[q][3 * t.get(p, 0):][:3]
        if a == '---': break
        t[p] = int(a[0]); p += 1 if a[1] == 'R' else -1; q = 'ABCDEF'.index(a[2]); k += 1
    bien = k == n; mal += not bien
    print('bien' if bien else 'MAL', M, os.path.basename(f), 'pasos', k)
raise SystemExit(mal)
