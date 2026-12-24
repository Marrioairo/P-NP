#!/usr/bin/env python3
"""Eventos estrictos de M (blanco en los dos lados) cuyo acarreo sale por el final: llegan a otro evento estricto?
uso: BBE=<repo> MOTOR=motor.so python3 vuelve.py CASOS SEMILLA ITEMS LARGO"""
import sys,random
import onda as O
from clasifica import lib,buf,E,I64,L,C,ent
from collections import Counter
n,sem,mi,mx=map(int,sys.argv[1:5]);rg=random.Random(sem);s=O.Sim(O.ptab(O.M),4096);e=2048
def estricto(r):
    if not(r and len(r[0])>1 and r[0][-1]=='top' and r[3][1] is not None): return False
    j=s.p+1+4*len(r[1])+sum(6+4*len(q)+4*len(p) for q,p in r[2])+4+4*len(r[3][0])+4*len(r[3][1])
    return s.t.find(1,j)<0
R=Counter();mxs=0;peor=None;mal=[];desp=Counter();fin=Counter()
for i in range(n):
    its,ph=O.cadena(rg,mi,mx);us=[rg.choice([0,1,2,2,'sep']) for _ in range(rg.randint(1,12))]
    O.monta(s,e,us,its);r0=L.read(s,e)
    r,sal=O.paso(s,e,its); w='gira' if r==1 else 'cruza'
    O.monta(s,e,us,its);tot=0;res='limite'
    abiertos=0
    while tot<3*10**6:
        x=ent(s);ok=C.c_int(0);tot+=lib.hasta(buf(s.t),C.byref(x),I64(-1),I64(10**6),C.byref(ok));s.p,s.st=x.p,x.st
        if x.alto: res='HALT';break
        if not ok.value: break
        rd=L.read(s,s.p)
        if rd is None: continue
        if estricto(rd): res='misma' if s.p==e else 'otra celda';desp[w[0],s.p-e]+=1;fin[w,r==1 and min(k for k in range(len(its)) if sal[k]>=0)==len(its)-1,len(rd[2])+1-len(its)]+=1;break
        abiertos+=1
    R[w,res]+=1
    if tot>mxs and res!='limite': mxs=tot
    if res in('limite','HALT') and len(mal)<4: mal.append((res,us,its,ph))
print(dict(R),'pasos max',mxs,'desplaz',desp.most_common(16));print(fin.most_common(12));print(mal)
