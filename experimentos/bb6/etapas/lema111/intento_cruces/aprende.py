# aprende de datos cortos: Dom (automata de v), G (relacion v -> (X,u,q)), T (palabras de arriba). Solo propone; no demuestra.
import sys,json
from F import *
import F as M
from collections import defaultdict
def dfa(pal,W,Lmax):
    """estado = arbol de continuaciones vivas hasta profundidad W, con marca de aceptacion"""
    kids=defaultdict(set)
    for p in pal:
        for L in range(len(p)): kids[p[:L]].add(p[L])
    from functools import lru_cache
    sigs={}
    @lru_cache(None)
    def sig(p,d):
        k=(p in pal,)+(tuple((c,sig(p+(c,),d-1)) for c in sorted(kids.get(p,()))) if d else ())
        return sigs.setdefault(k,len(sigs))
    ids={};tr=[];ac=[];rep=[]
    def nid(p):
        k=sig(p,W)
        if k not in ids: ids[k]=len(tr);tr.append(None);ac.append(p in pal);rep.append(p)
        return ids[k]
    nid(());i=0
    while i<len(tr):
        p=rep[i]
        if len(p)>Lmax: return {'ini':0,'tr':tr,'ac':ac,'mal':1}
        tr[i]={c:nid(p+(c,)) for c in sorted(kids.get(p,()))};i+=1
    return {'ini':0,'tr':tr,'ac':ac}
if __name__=='__main__':
    N=int(sys.argv[1]);W=int(sys.argv[2]);T=nivel(N);m=M.memo;SL=int(sys.argv[3]);Lm=N-W-SL
    A={}
    A['Dom']=dfa({tuple(v) for v in m},W,Lm)
    for o in('D','E','Do','Eo'):
        A['G'+o]=dfa({tuple(a+b for a,b in zip(v,r[1]+r[2])) for v,r in m.items() if r[0]!='S' and r[0]+r[1]==o},W,Lm)
    for x in sorted({(X,u,k) for X,u,v,k in T}):
        A['T%s%s%d'%x]=dfa({tuple(v) for X,u,v,k in T if (X,u,k)==x},W,Lm)
    print('N',N,'W',W,{k:str(len(a['tr']))+('!' if 'mal' in a else '') for k,a in A.items()})
    json.dump(A,open('aut_%d_%d_%d.json'%(N,W,SL),'w'))
