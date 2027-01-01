# Cuantas veces el motor avanza un numero entero de palabras del contador derecho y que le suma al resto.
# Necesita v0.txt y v1.txt (ver par.py) en la carpeta actual.   uso: python3 come.py
import collections
from par import leer,der,izq
v0=[l for l in open('v0.txt')]; v1=[l for l in open('v1.txt')]
L={'0':3,'1':3,'2':3,'X':4}; V={'0':0,'1':1,'2':2}
res=collections.Counter(); ej=collections.defaultdict(list)
for i in range(20,len(v1)-1):
    lo,h,s=leer(v1[i],0); lo2,h2,s2=leer(v0[i+1],1)
    R,_=der(s,h-lo+3); R2,_=der(s2,h2-lo2+3); dh=h2-h
    # palabras comidas: prefijo de R cuya longitud en celdas es dh
    acc=0;m=0
    while m<len(R) and acc<dh: acc+=L[R[m]]; m+=1
    if acc!=dh or dh<0: res['no alinea (dh=%d)'%dh if dh<0 else 'no alinea']+=1; continue
    a=R[m:]; b=R2
    # comparar hasta la primera X en cualquiera
    k=0
    while k<min(len(a),len(b),12) and a[k]!='X' and b[k]!='X': k+=1
    if k<3: res['X pronto']+=1; continue
    va=sum(V[a[j]]*3**j for j in range(k)); vb=sum(V[b[j]]*3**j for j in range(k))
    d=(vb-va)%3**k; d=d if d<3**k//2 else d-3**k
    key='comidas=%s  suma=%d'%(''.join(R[:m]),d)
    res['alinea, suma %d'%d]+=1; ej[d].append((i,''.join(R[:m]),''.join(R[m:m+8]),''.join(R2[:8])))
for k,v in res.most_common(): print(v,k)
for d in sorted(ej): print(d,ej[d][:6])
