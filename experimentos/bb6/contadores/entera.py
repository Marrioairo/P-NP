"""Espacio de la cadena entera justo antes de cada desborde.

    python3 entera.py CARPETA_MAQUINA CINTAS.log DESDE HASTA [v]

CINTAS.log: lineas T del acelerador del otro equipo (py/blockjump/run.py), una cinta poco antes de cada desborde:
    python3 py/blockjump/run.py 1e140 CINTAS.log          (unos 15 minutos)
Se corre la cinta hasta la ultima vez que la cabeza esta en el motor (celda de engpos_5.4e279.txt, del otro equipo)
en estado C antes del desborde, y se lee la cinta a su izquierda con la gramatica de conteo (wf_tokens, del otro
equipo). Solo cuentan las lecturas completas (resto 0). Salida: desborde, resto, regiones, multiplicadores,
log2(espacio), distancia al motor y, con v, las regiones.
"""
import sys,os
B=sys.argv[1]; sys.path.insert(0,B+'/py/transient')
from parse import wf_tokens
T={('A',0):(1,1,'B'),('A',1):(0,-1,'D'),('B',0):(0,-1,'C'),('B',1):(0,1,'E'),('C',0):(1,-1,'A'),('C',1):(0,1,'D'),
   ('D',0):(0,1,'B'),('D',1):(0,-1,'D'),('E',0):(1,1,'C'),('E',1):(1,1,'F'),('F',0):(1,1,'A'),('F',1):None}
eng={}
for l in open(B+'/py/transient/results/engpos_5.4e279.txt'):
    f=l.split()
    if len(f)==2 and f[0].isdigit(): eng[int(f[0])]=int(f[1])
lines=[l for l in open(sys.argv[2]) if l.startswith('T ')]
DIG={'d0','d1','d2'}
def load(li):
    f=lines[li].split(); lo=int(f[2]); p=int(f[3]); s=f[4]
    return {lo+i:1 for i,c in enumerate(f[6]) if c=='1'},p,s,lo
def run(tape,p,s,n,lo,e):
    last=None; t=0
    while t<n:
        if s=='C' and e is not None and p==e: last=(t,p)
        w,m,s2=T[(s,tape.get(p,0))]
        if w: tape[p]=1
        else: tape.pop(p,None)
        p+=m; s=s2; t+=1
        if p<lo: return last,t
    return last,None
for li in range(int(sys.argv[3]),int(sys.argv[4])):
    if li>=len(lines) or li-1 not in eng: continue
    e=eng[li-1]
    tape,p,s,lo=load(li)
    last,tov=run(tape,p,s,3*10**6,lo,e)
    if tov is None or last is None: print(li,'?'); continue
    t0,c=last
    tape,p,s,lo=load(li); run(tape,p,s,t0,lo-10**9,None)
    r,toks=wf_tokens(tape,lo,c-2,0)
    g=1
    far=list(reversed(toks))
    if far and far[0].split(':')[0] not in DIG: far=far[1:]   # las celdas del extremo lejano
    for tk in far:
        g=2*g if tk.split(':')[0] in DIG else g//3
    nb=sum(1 for tk in toks if tk.split(':')[0] not in DIG)
    print(li,r,len(toks),nb,g.bit_length()-1,c-e,(" ".join(reversed(toks)) if len(sys.argv)>5 else ""),sep="\t",flush=True)
