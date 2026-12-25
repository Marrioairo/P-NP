import sys,pickle
import cruces as C
from collections import deque
acu=pickle.load(open('exacto.pkl','rb'))
def acepta(A,w):
    if A is None: return False
    s=0
    for c in w:
        if c not in A[s]: return False
        s=A[s][c]
    return True
def pref(A,w):
    s=0
    for i,c in enumerate(w):
        if A is None or c not in A[s]: return i
        s=A[s][c]
    return len(w)
def interno(R,c0,w):
    """palabra interna mas corta u en R tal que la celda c0 da w afuera"""
    ini=(0,c0,'R',0);vis={ini:''};q=deque([ini])
    while q:
        x=q.popleft();r,b,h,i=x
        if i==len(w): return vis[x]
        nx=[]
        if h=='R': nx=[((z,b,c.upper()+'*',i),c) for c,z in R[r].items() if c.islower()]
        elif h=='L':
            if w[i].isupper(): nx=[((r,b,w[i]+'*',i+1),'')]
        else:
            t=C.T(h[0],b)
            if t is None:
                if w[i]=='!': return vis[x]
            elif t[1]=='R':
                if t[2] in R[r]: nx=[((R[r][t[2]],t[0],'R',i),t[2])]
            elif w[i]==t[2].lower(): nx=[((r,t[0],'L',i+1),'')]
        for z,c in nx:
            if z not in vis: vis[z]=vis[x]+c;q.append(z)
m,k,j=map(int,sys.argv[1:4]);G=C.ambiente(m)
ini=[{q:1 for q in 'acde'},{q:2 for q in 'ABCDEF'},{}];L=[C.inter(ini,G[0]),None,None];H=[]
fin=None
for it in range(100):
    N=[None]*3
    for r in range(3):
        if L[r] is None: continue
        N[0]=C.union(N[0],C.Phi(L[r],0))
        if r<2: N[r+1]=C.union(N[r+1],C.Phi(L[r],1))
    A=[C.filtra(N[r],G[r]) if N[r] else None for r in range(3)]
    H.append((L,A));L2=list(L)
    for r in range(3):
        if A[r] is None: continue
        if any('!' in d for d in A[r]): fin=(it,r);break
        L2[r]=C.ens(C.union(L[r],A[r]),k,j) if L[r] is None or C.incl(A[r],L[r]) else L[r]
    if fin: break
    L=L2
it,r=fin;A=H[it][1][r];vis={0:''};q=deque([0]);w=None
while q:
    x=q.popleft()
    if '!' in A[x]: w=vis[x]+'!';break
    for c,y in A[x].items():
        if y not in vis: vis[y]=vis[x]+c;q.append(y)
print('vuelta',it,'tipo',r,w)
# w en A[it][r]
while True:
    Lp=H[it][0];best=None
    for r2 in range(3):
        for c0 in (0,1):
            if Lp[r2] is None or (0 if c0==0 else r2+1)!=r: continue
            u=interno(Lp[r2],c0,w)
            if u is not None and (best is None or (pref(acu[r2],u)==len(u),-len(u))>(best[3],-len(best[2]))): best=(r2,c0,u,pref(acu[r2],u)==len(u))
    r2,c0,u,_=best;p=pref(acu[r2],u)
    print(' <- vuelta',it,'celda',c0,'tipo',r2,'u=',u,'| exacta hasta',p,'de',len(u))
    if p==len(u): break
    # primera vuelta en que u esta en L o en A
    i=it
    while i>0 and acepta(H[i-1][0][r2],u): i-=1
    # u entro a L[i] desde union(L[i-1],A[i-1]) por ensanchar
    if i==0: print('inicial');break
    enA=acepta(H[i-1][1][r2],u) 
    print('    entro a L en vuelta',i,'; venia ya en A sin ensanchar:',enA)
    it,r,w=i-1,r2,u
    if not enA:
        # mayor prefijo compartido
        print('    ENSANCHE: prefijo en A',pref(H[i-1][1][r2],u),'en L previo',pref(H[i-1][0][r2],u));break
