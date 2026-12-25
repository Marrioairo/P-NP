import json,itertools
from F import *
import F as M
from collections import Counter,defaultdict
nivel(24);m=M.memo;D=json.load(open('aut_26_5_8.json'))['Dom'];n=len(D['tr'])
def tipo(w):
    t=frozenset(i for i in range(n) if D['ac'][i])
    for c in reversed(w): t=frozenset(i for i in range(n) if D['tr'][i].get(c) in t)
    return t
tp={};nom={}
C=Counter();comp=Counter();sale=Counter();ej={}
for v in m:
    x=v;s='';ts=[]
    for _ in range(4000):
        if x not in m: s+='?';break
        t=tipo(x);nom.setdefault(t,len(nom));ts.append(nom[t])
        r=m[x]
        if r[0]=='S': s+='.';break
        s+=r[0] if r[1]=='' else r[0].lower();
        if r[1]=='o': break
        x=r[2]
    c=''.join(k for k,_ in itertools.groupby(s));comp[c]+=1;C[s]+=1;ej.setdefault(c,(v,s))
print('tipos',len(nom),'sucesiones comprimidas',len(comp))
for c,k in sorted(comp.items(),key=lambda z:(len(z[0]),z[0]))[:60]: print(c,k,ej[c][0],ej[c][1][:70])
