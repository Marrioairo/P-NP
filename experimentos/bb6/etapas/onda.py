#!/usr/bin/env python3
"""Regla de la onda de regreso en M, probada en cintas construidas (no solo en la corrida real).
Una cadena de items (Q,P) cuyo acarreo sale por el final; se anota, de derecha a izquierda, el primer cruce de cada frontera.
Renglon: (entrada, (a,b), Q no vacia, P no vacia) -> salida. entrada: fin | A | Da (a = fase del item de la derecha).
uso: BBE=<repo> MOTOR=motor.so python3 onda.py CASOS SEMILLA [salida.json]   (importa stage_change.phases y stage_law.write)"""
import sys,random,json,ctypes as C
from collections import Counter,defaultdict
import clasifica as K
from clasifica import lib,buf,E,I64,SC,L,Sim,ptab,M
lib.onda.restype=C.c_int64
def bits(v,n): return [(v>>i)&1 for i in range(n)]
def cont(rg,mx,pv):
    if rg.random()<pv: return []
    n=rg.randint(1,mx); return bits((2**n-rg.choice([1,1,2,3,rg.randint(1,2**n)]))%2**n,n)
def cadena(rg,mi=5,mx=5):
    while True:
        its=[(cont(rg,mx,.25),cont(rg,mx,.25)) for _ in range(rg.randint(1,mi))]
        ph=SC.phases(its)
        if ph: return its,ph
def monta(s,e,us,its):
    s.t[:]=bytes(len(s.t)); L.write(s,e,(us,[],its[:-1],its[-1]))
    q=e-1
    for u in us: q-=4 if u=='sep' else 3
    s.t[q]=0; s.t[q-1]=1; s.p=e; s.st=0
    sp=SC.separators(e,([],[],its[:-1],its[-1]))  # write() no escribe los separadores 11, 01, 10
    for k,(a,b,_,_) in enumerate(sp):
        s.t[a:a+2]=b'\1\1'; s.t[b:b+2]=b'\0\1'
        if k: s.t[a-2:a]=b'\1\0'
def paso(s,e,its,lim=10**6):
    sp=SC.separators(e,([],[],its[:-1],its[-1])); f=(C.c_int32*len(s.t))()
    for k,x in enumerate(sp): f[x[0]]=k+1
    f[sp[-1][1]+2+4*len(its[-1][1])]=len(sp)+1
    x=K.ent(s); sal=(C.c_int32*(len(sp)+1))(); res=C.c_int32(); lib.onda(buf(s.t),C.byref(x),f,len(sp)+1,I64(lim),sal,C.byref(res)); s.p,s.st=x.p,x.st
    return res.value,list(sal)
def renglones(its,ph,sal):
    out=[]; ent='fin'
    for k in range(len(its)-1,-1,-1):
        if sal[k]<0: break
        o='ABCDEF'[sal[k]]; out.append(((ent,ph[k],bool(its[k][0]),bool(its[k][1])),o,k))
        if o in 'EC': break
        ent=o if o=='A' else o+str(ph[k][0])
    return out
def main():
    n,sem=int(sys.argv[1]),int(sys.argv[2]); rg=random.Random(sem); s=Sim(ptab(M),4096); e=2048
    D=defaultdict(Counter); ej={}; R=Counter(); h=[]; marca=250
    for i in range(1,n+1):
        its,ph=cadena(rg); us=[rg.choice([0,1,2,2,'sep']) for _ in range(rg.randint(1,12))]
        monta(s,e,us,its)
        if L.read(s,e) is None: R['no legible']+=1; continue
        r,sal=paso(s,e,its); R[r]+=1
        for k,o,j in renglones(its,ph,sal): D[k][o]+=1; ej.setdefault((k,o),(us,its,ph,j))
        if i==marca: h.append((i,len(D),sum(len(v)>1 for v in D.values()))); marca*=2
    print('casos',n,'desenlaces (0 limite,1 gira,2 cruza,3 HALT)',dict(R)); print('(casos,renglones,ambiguos)',h)
    for k,v in D.items():
        if len(v)>1: print('AMBIGUO',k,dict(v),[ej[k,o] for o in v])
    if len(sys.argv)>3: json.dump([[list(k),dict(v)] for k,v in sorted(D.items(),key=str)],open(sys.argv[3],'w'))
if __name__=='__main__': main()
