#!/usr/bin/env python3
"""Compara tabla_onda.json (aprendida solo con cintas construidas) con los cambios de etapa de la corrida real de M.
uso: BBE=<repo> MOTOR=motor.so python3 contra_real.py salida_de_clasifica.jsonl"""
import sys,json,os
from collections import Counter
import regla as G
T={tuple(x[:5]):x[5] for x in json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'tabla_onda.json')))}
C=Counter();et=0
def primera(w): return w[1] if w[:1]=='<' else '-'
for l in open(sys.argv[1]):
    try: r=json.loads(l)
    except ValueError: continue
    et=r['etapa']
    if r['clase'][0]!='R': C['acarreo por la izquierda (la tabla no aplica)','',r['tipo']]+=1;continue
    p=G.predice(T,[([0]*a,[0]*b) for a,b in r['detalle']['items']],[tuple(t[0]) for t in r['tipos']]);out=[]
    for t in reversed(r['tipos']):
        out.append(primera(t[4]))
        if out[-1] in 'EC-': break
    ok='falta renglon' if p is None else 'coincide' if p[2]==out else 'coincide hasta donde llega el evento nuevo' if out[-1]=='-' and p[2][:len(out)-1]==out[:-1] else 'DISTINTO'
    C[ok,p and p[0],r['tipo']]+=1
print('hasta etapa',et)
for k,v in C.most_common(): print('  ',v,k)
