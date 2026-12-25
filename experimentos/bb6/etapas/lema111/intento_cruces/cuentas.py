import itertools
from F import *
import F as M
from collections import Counter,defaultdict
nivel(26);m=M.memo;C=defaultdict(Counter)
for v in m:
    x=v;s=''
    while x in m and m[x][0]!='S':
        r=m[x];s+=r[0] if r[1]=='' else r[0].lower()
        if r[1]: break
        x=r[2]
    else: s+='.' if x in m else '?'
    if s.endswith('?'): continue
    g=[(k,len(list(z))) for k,z in itertools.groupby(s)]
    C[''.join(k for k,_ in g)][tuple(n for _,n in g[:-1])]+=1
for p in sorted(C,key=lambda p:(len(p),p)): print(p,sorted(C[p].items())[:45])
