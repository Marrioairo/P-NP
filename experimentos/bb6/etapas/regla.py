#!/usr/bin/env python3
"""Tabla de la onda de regreso de M: aprende con cintas construidas y se prueba con otras (otra semilla, palabras mas largas).
Clase de un item: fases (a,b), si Q es vacia, y |P| en {0,1,2,3 o mas}. Entrada: fin | A | D (a de la derecha <=2) | D3 (a=3).
uso: BBE=<repo> MOTOR=motor.so python3 regla.py APRENDE PRUEBA LARGO_MAX [tabla.json]"""
import sys,random,json
from collections import Counter,defaultdict
import onda as O
def clase(ent,ph,q,p): return (ent if ent[0]!='D' else 'D3' if ent=='D3' else 'D',ph[0],ph[1],int(q>0),min(p,3))
def casos(n,sem,mi,mx,s,e=8192):
    rg=random.Random(sem)
    for _ in range(n):
        its,ph=O.cadena(rg,mi,mx);us=[rg.choice([0,1,2,2,'sep']) for _ in range(rg.randint(1,12))]
        O.monta(s,e,us,its);r,sal=O.paso(s,e,its); yield us,its,ph,r,sal
def filas(its,ph,sal):
    for k,o,j in O.renglones(its,ph,sal): yield clase(k[0],k[1],len(its[j][0]),len(its[j][1])),o,j
def predice(T,its,ph):
    """(que hace la onda, lista de salidas) segun la tabla; None si falta un renglon"""
    ent='fin';out=[]
    for k in range(len(its)-1,-1,-1):
        o=T.get(clase(ent,ph[k],len(its[k][0]),len(its[k][1])))
        if o is None: return None
        out.append(o)
        if o in 'EC': return ('gira',k,out)
        ent=o if o=='A' else o+str(ph[k][0])
    return ('cruza',-1,out)
if __name__=='__main__':
    n,m,mx=map(int,sys.argv[1:4]); s=O.Sim(O.ptab(O.M),16384); D=defaultdict(Counter); h=[];marca=1000;i=0;R=Counter()
    for us,its,ph,r,sal in casos(n,1,5,5,s):
        i+=1;R[r]+=1
        for c,o,_ in filas(its,ph,sal): D[c][o]+=1
        if i==marca: h.append((i,len(D),sum(len(v)>1 for v in D.values()))); marca*=2
    print('aprende: casos',n,'desenlaces',dict(R),'(casos,renglones,ambiguos)',h,(i,len(D),sum(len(v)>1 for v in D.values())))
    for c,v in D.items():
        if len(v)>1: print('AMBIGUO',c,dict(v))
    T={c:v.most_common(1)[0][0] for c,v in D.items()}
    C=Counter();mal=[]
    for us,its,ph,r,sal in casos(m,99,8,mx,s):
        p=predice(T,its,ph)
        real=[o for _,o,_ in filas(its,ph,sal)]
        ok='falta renglon' if p is None else 'bien' if p[2]==real and (r==1)==(p[0]=='gira') else 'MAL'
        C[ok]+=1; C['r%d'%r]+=1
        if ok=='MAL' and len(mal)<3: mal.append((us,its,ph,p,real,r))
    print('prueba: casos',m,'palabras hasta',mx,'items hasta 8 ->',dict(C),mal)
    if len(sys.argv)>4: json.dump([list(c)+[o] for c,o in sorted(T.items())],open(sys.argv[4],'w'))
