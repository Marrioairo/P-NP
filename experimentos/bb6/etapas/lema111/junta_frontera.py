from frontlib import corre
from collections import defaultdict
act={(q,(),'') for q in(0,2,3,4)};F=defaultdict(set);ex=defaultdict(list)
for d in range(int(__import__("os").environ.get("DD","17"))):
    n=set()
    for q,w,u in act:
        F[d].add((q,w,u))
        for s in(0,1):
            if s and u.endswith('11'):continue
            r=corre(w,q,s)
            W=''.join(map(str,w))[::-1]
            if r[0]=='A': 
                n.add((r[1],tuple(r[2]),(u+str(s))[-2:]))
                ex['ABCDEF'[q],s,'ABCDEF'[r[1]]].append((r[3],W,''.join(map(str,r[2]))[::-1]))
            else: ex['ABCDEF'[q],s,'sale'].append((d,W,'ABCDEF'[r[1]]))
    act=n
# tablas: palabra leida desde la frontera hacia la entrada
for k in sorted(ex):
    v=sorted(ex[k],key=lambda x:(x[0],len(x[1]),x[1]));dist=sorted({x[0] for x in v})
    print('==',k,len(v),'retrocesos',dist)
    vist=set()
    for r,W,Z in v:
        key=(r,W[:r+2])
        if key in vist or r>9:continue
        vist.add(key)
        if len([1 for x in vist if x[0]==r])<=6: print('   r=%d  %s  ->  %s'%(r,W[:14],Z[:15]))
import pickle;pickle.dump(dict(F),open('F.pkl','wb'))
