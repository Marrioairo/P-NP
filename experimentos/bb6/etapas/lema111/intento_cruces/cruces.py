# lenguajes (cerrados por prefijos) de secuencias de cruces en una frontera. minuscula = cruza a la izquierda en ese estado; mayuscula = a la derecha.
import sys,time
TM="1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---".split('_')
def T(q,b):
    x=TM[ord(q)-65][3*b:3*b+3];return None if x=='---' else (int(x[0]),x[1],x[2])
def det(ini,eps,suc,lim=40000):
    """AFD de un AFN con eps; estados frozenset. todos aceptan."""
    def cier(S):
        S=set(S);p=list(S)
        while p:
            for y in eps(p.pop()):
                if y not in S: S.add(y);p.append(y)
        return frozenset(S)
    ids={};tr=[];st=[]
    def nid(S):
        if S not in ids: ids[S]=len(tr);tr.append({});st.append(S)
        return ids[S]
    nid(cier(ini));i=0
    while i<len(tr):
        d={}
        for x in st[i]:
            for c,y in suc(x): d.setdefault(c,set()).add(y)
        for c in sorted(d): tr[i][c]=nid(cier(d[c]))
        i+=1
        if i>lim: raise MemoryError('det')
    return mini(tr)
def mini(tr):
    n=len(tr);cl=[0]*n;k=1
    while True:
        o={};nc=[o.setdefault((cl[i],tuple(sorted((c,cl[y]) for c,y in tr[i].items()))),len(o)) for i in range(n)]
        if len(o)==k: break
        cl=nc;k=len(o)
    rep={}
    for i in range(n): rep.setdefault(cl[i],i)
    ids={cl[0]:0};q=[cl[0]];R=[];j=0
    while j<len(q):
        d={}
        for c,y in sorted(tr[rep[q[j]]].items()):
            if cl[y] not in ids: ids[cl[y]]=len(q);q.append(cl[y])
            d[c]=ids[cl[y]]
        R.append(d);j+=1
    return R
no=lambda x:()
def union(A,B):
    if A is None: return B
    X=(A,B);return det([(0,0),(1,0)],no,lambda q:[(c,(q[0],y)) for c,y in X[q[0]][q[1]].items()])
def inter(A,B): return det([(0,0)],no,lambda q:[(c,(y,B[q[1]][c])) for c,y in A[q[0]].items() if c in B[q[1]]])
def filtra(A,G):
    "como inter, pero conserva '!' de A (alto en la parte derecha) aunque G no lo tenga"
    return det([(0,0)],no,lambda q:[(c,(y,G[q[1]].get(c,0))) for c,y in A[q[0]].items() if c in G[q[1]] or c=='!'] if q[0]>=0 else [])
def incl(A,B):
    vis={(0,0):''};p=[(0,0)]
    for x,y in p:
        for c,z in A[x].items():
            if c not in B[y]: return vis[x,y]+c
            w=(z,B[y][c])
            if w not in vis: vis[w]=vis[x,y]+c;p.append(w)
def Phi(R,c0):
    """agrega celda c0 a la izquierda de la parte derecha R. estado: (r,celda,donde) donde: 'R','L', o estado q en la celda"""
    def eps(x):
        r,b,w=x
        if w=='R': return [(z,b,c.upper()+'*') for c,z in R[r].items() if c.islower()]
        if w[1:]=='*':
            t=T(w[0],b)
            if t and t[1]=='R' and t[2] in R[r]: return [(R[r][t[2]],t[0],'R')]
        return ()
    def suc(x):
        r,b,w=x
        if w=='L': return [(q,(r,b,q+'*')) for q in 'ABCDEF']
        if w[1:]=='*':
            t=T(w[0],b)
            if t is None: return [('!',(0,0,'fin'))]
            if t[1]=='L': return [(t[2].lower(),(r,t[0],'L'))]
        if w=='R' and '!' in R[r]: return [('!',(0,0,'fin'))]
        return ()
    return det([(0,c0,'R')],eps,suc)
def Psi(G,c0):
    """agrega celda fresca c0 a la derecha del ambiente izquierdo G"""
    def eps(x):
        g,b,w=x
        if w=='G': return [(z,b,c+'*') for c,z in G[g].items() if c.isupper()]
        if w[1:]=='*':
            t=T(w[0],b)
            if t and t[1]=='L' and t[2].lower() in G[g]: return [(G[g][t[2].lower()],t[0],'G')]
        return ()
    def suc(x):
        g,b,w=x
        if w=='Q': return [(q.lower(),(g,b,q+'*')) for q in 'ABCDEF']
        if w[1:]=='*':
            t=T(w[0],b)
            if t is None: return [('!',(0,0,'fin'))]   # el ambiente se detiene
            if t[1]=='R': return [(t[2],(g,t[0],'Q'))]
        if w=='G' and '!' in G[g]: return [('!',(0,0,'fin'))]
        return ()
    return det([(0,c0,'Q')],eps,suc)
MOD=2;LET='aAbBcCdDeEfF'
def ens(tr,k,j):
    n=len(tr);cl=[0]*n
    for _ in range(k):
        o={};cl=[o.setdefault(tuple(sorted((c,cl[y]) for c,y in tr[i].items())),len(o)) for i in range(n)]
    def av(h,c):
        s,v=h
        if MOD>1 and c in CUENTA:
            i=CUENTA.index(c);v=v[:i]+((v[i]+1)%MOD,)+v[i+1:]
        return ((s+c)[-j:] if j else '',v)
    h0=('',(0,)*len(CUENTA));ini=(0,h0);vis={ini};p=[ini];g={}
    for x,h in p:
        g.setdefault((cl[x],h),[]).append(x)
        for c,y in tr[x].items():
            z=(y,av(h,c))
            if z not in vis: vis.add(z);p.append(z)
    def suc(K):
        for x in g[K]:
            for c,y in tr[x].items(): yield c,(cl[y],av(K[1],c))
    return det([(cl[0],h0)],no,suc)
CUENTA='abcdef'
def todo(): # alterna izquierda/derecha libre; el ambiente libre nunca se detiene
    return [{q:1 for q in 'abcdef'},{q:0 for q in 'ABCDEF'}]
def ambiente(m):
    G=[todo()]*3
    for _ in range(m):
        G=[union(Psi(G[0],0),Psi(G[min(j+1,2)],1)) if j<2 or CTRL else Psi(G[0],0) for j in range(3)]
    return G
def corre(m,k,j,seg=50,charla=False):
    t0=time.time();G=ambiente(m)
    ini=[{q:1 for q in 'acde'},{q:2 for q in 'ABCDEF'},{}]
    Lm=[inter(ini,G[0]),None,None]
    for it in range(400):
        cam=0
        N=[None]*3
        for r in range(3):
            if Lm[r] is None: continue
            N[0]=union(N[0],Phi(Lm[r],0))
            if r<2 or CTRL: N[min(r+1,2)]=union(N[min(r+1,2)],Phi(Lm[r],1))
        for r in range(3):
            if N[r] is None: continue
            A=filtra(N[r],G[r])
            if any('!' in d for d in A):
                vis={0:''};p=[0]
                for x in p:
                    if '!' in A[x]: return 'ALTO vuelta %d tipo %d: %s'%(it,r,vis[x]),Lm,G
                    for c,y in A[x].items():
                        if y not in vis: vis[y]=vis[x]+c;p.append(y)
            if Lm[r] is None or incl(A,Lm[r]) is not None: Lm[r]=ens(union(Lm[r],A),k,j);cam+=1
        if charla: print(it,[len(x) if x else 0 for x in Lm],'%.0fs'%(time.time()-t0),flush=True)
        if not cam: return '*** CERRADO vueltas %d'%it,Lm,G
        if time.time()-t0>seg: return 'tiempo vuelta %d'%it,Lm,G
CTRL=False
if __name__=='__main__':
    m,k,j,MOD=map(int,sys.argv[1:5]);CUENTA=sys.argv[5];CTRL=len(sys.argv)>6
    try: r,Lm,G=corre(m,k,j);print((m,k,j,MOD,CUENTA),r[:200],'tamanos',[len(x) if x else 0 for x in Lm],'ambiente',[len(g) for g in G])
    except MemoryError as e: print((m,k,j,MOD,CUENTA),'memoria')
