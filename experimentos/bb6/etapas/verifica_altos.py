#!/usr/bin/env python3
"""Segundo simulador, escrito aparte de enumera.cpp: cinta en diccionario y evento construido desde la definicion de Lean
(lenc, enc zd/qd/pd, encT de busy-beaver-explorer), con listas de digitos en vez de cadenas."""
D={'d0':[0,1,0],'d1':[1,1,0],'d2':[1,0,0],'sep':[1,0,1,0]}
zd=lambda b:[b,0,1,0]; qd=lambda b:[0,b,0,1]; pd=lambda b:[1,0,b,0]
def evento(us,z,its,l):
    izq=[0]
    for u in us: izq+=D[u]
    izq+=[1]                                  # .top, y blanco mas alla
    der=[0]
    for b in z: der+=zd(b)
    for q,p in its:
        der+=[1,1]
        for b in q: der+=qd(b)
        der+=[0,1]
        for b in p: der+=pd(b)
        der+=[1,0]
    der+=[1,1]
    for b in l[0]: der+=qd(b)
    der+=[0,1]
    for b in l[1]: der+=pd(b)
    return izq,der
def corre(m,izq,der,tope=10**6):
    filas=m.split('_'); cinta={i:x for i,x in enumerate(der) if x}
    cinta.update({-1-i:x for i,x in enumerate(izq) if x}); pos,est,n=0,'A',0
    while n<tope:
        x=cinta.get(pos,0); r=filas[ord(est)-65][3*x:3*x+3]
        if r=='---': return n,est,x,pos
        cinta[pos]=int(r[0]); pos+=1 if r[1]=='R' else -1; est=r[2]; n+=1
    return None
P='1RB0LE_1LC0RE_0RA0LD_1LA1LF_'
CASOS=[ # maquina, us, z, its, l, pasos dados antes de leer la transicion de alto
 (P+'0LC0RE_0LC---',['sep','d2','d2','d1'],[],[],([],[]),135),
 (P+'0LC0RE_0LC---',['d2','d2','d1'],[],[],([0],[1]),199),
 (P+'0LC0RE_1LA---',['d1','d0'],[],[],([],[]),74),
 (P+'0LC0RE_1LA---',['d1','d1'],[],[],([0],[1]),166),
 (P+'0LC0RA_0LE---',['d1','d2','d1'],[],[],([],[]),87),
 (P+'0LC0RA_0LE---',['d2','d1'],[],[],([0],[0]),140)]
if __name__=='__main__':
    ok=True
    for m,us,z,its,l,n in CASOS:
        i,d=evento(us,z,its,l); r=corre(m,i,d); b=r is not None and r[0]==n; ok&=b
        print('OK ' if b else 'MAL',m,'cinta',''.join(map(str,reversed(i)))+'['+str(d[0])+']'+''.join(map(str,d[1:])),'estado A; alto tras',r[0],'pasos, leyendo',r[2],'en',r[1],'pos',r[3])
    print('TODO OK' if ok else 'HAY FALLOS'); raise SystemExit(not ok)
