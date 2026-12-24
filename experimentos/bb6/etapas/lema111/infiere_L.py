import pickle,sys
from collections import defaultdict,Counter
from frontlib import corre
F=pickle.load(open('F.pkl','rb'));k=int(sys.argv[1]);MX=30
def infer(W,mx,k=k):
    pre=defaultdict(set)
    for x in W:
        x+='#'
        for i in range(len(x)): pre[x[:i]].add(x[i:i+k])
    cl={frozenset(pre['']):0};rep=[''];T=[{}];fin=['#' in pre['']];i=c=0
    while i<len(rep):
        for b in '01':
            w=rep[i]+b
            if w in pre:
                if len(w)+k>mx: c+=1;continue
                t=frozenset(pre[w])
                if t not in cl: cl[t]=len(rep);rep.append(w);T.append({});fin.append('#' in t)
                T[i][b]=cl[t]
        i+=1
    print('clases',len(T),'cortos',c,file=sys.stderr);return T,fin
def words(A,n):
    T,f=A;lay=[(0,'')];out=[]
    for _ in range(n+1):
        out+=[W for s,W in lay if f[s]];lay=[(T[s][b],W+b) for s,W in lay for b in T[s]]
    return out
def acc(A,W):
    T,f=A;s=0
    for c in W:
        if c not in T[s]: return False
        s=T[s][c]
    return f[s]
def paso(W,q,x):
    r=corre([int(c) for c in W[::-1]],q,x);return r[0],r[1],''.join(map(str,r[2]))[::-1]
L={}
for q in(0,2,4): L[q]=infer({''.join(map(str,w))[::-1] for d in F for p,w,u in F[d] if p==q},max(F))
n=MX-1
C1=[paso(W,2,1)[2] for W in words(L[2],n)]
D0={r[2] for W in words(L[0],n) for r in[paso(W,0,0)] if r[0]=='A' and r[1]==3}
D1=set(C1)|{paso(W,3,1)[2] for W in D0 if len(W)<=n}
D2=set(C1)|{r[2] for W in D1 if len(W)<=n for r in [paso(W,3,1)] if r[0]=='A'}
for i,D in enumerate((D0,D1,D2)): L[3,i]=infer(D,MX-3+i)
# cierre exhaustivo hasta largo 28
f=Counter();ej={};tot=0
def dest(q,x,q2):
    if q2!=3: return [q2]
    if q==0: return [(3,0)]
    if q==2: return [(3,1),(3,2)]
    return [(3,q[1]+1)]
for q in L:
    for W in words(L[q],27):
        for x in(0,1):
            if q==(3,2) and x: continue
            r=paso(W,3 if isinstance(q,tuple) else q,x);tot+=1
            if r[0]=='A':
                for z in dest(q,x,r[1]):
                    if not acc(L[z],r[2]): f[q,x,z]+=1;ej.setdefault((q,x,z),(W,r[2]))
            elif r[0]!='S': f[r[0],q,x]+=1;ej.setdefault((r[0],q,x),W)
print('pares',tot,'fallos',dict(f),ej)
pickle.dump(L,open('L.pkl','wb'))
# DFA borde->frontera: subconjuntos del reverso
au=[];fn=[]
for q in L:
    T,g=L[q];b0=len(au);au+=[{int(b):b0+t for b,t in s.items()} for s in T];fn+=g
N=len(au);s0=frozenset(i for i in range(N) if fn[i]);st={s0:0};Q=[s0];D=[];i=0
while i<len(Q):
    r=[]
    for b in(0,1):
        t=frozenset(x for x in range(N) if au[x].get(b,-1) in Q[i])
        if not t: r.append(-2);continue
        if t not in st: st[t]=len(Q);Q.append(t)
        r.append(st[t])
    D.append(r);i+=1
open('dd.txt','w').write('%d\n%s\n'%(len(D),' '.join('%d %d'%tuple(x) for x in D)));print('DFA',len(D))
with open('L_nuevo.txt','w') as f:   # mismo formato que L.txt: estado, unos recien leidos (solo D), numero de estados, (con 0, con 1, final)...
    for q,(T,g) in L.items():
        a,b=q if isinstance(q,tuple) else (q,0)
        f.write('%d %d %d '%(a,b,len(T))+' '.join('%d %d %d'%(s.get('0',-1),s.get('1',-1),h) for s,h in zip(T,g))+'\n')
