import sys,pickle
import cruces as C
from collections import deque
def exacto(prof,m):
    G=C.ambiente(m);ini=[{q:1 for q in 'acde'},{q:2 for q in 'ABCDEF'},{}]
    act=[C.inter(ini,G[0]),None,None];acu=list(act);print('ambiente',[len(g) for g in G])
    for n in range(prof):
        N=[None]*3
        for r in range(3):
            if act[r] is None: continue
            N[0]=C.union(N[0],C.Phi(act[r],0))
            if r<2: N[r+1]=C.union(N[r+1],C.Phi(act[r],1))
        for r in range(3):
            if N[r] is not None:
                A=C.filtra(N[r],G[r]);
                if any('!' in d for d in A): print('ALTO exacto',n,r)
                N[r]=A;acu[r]=C.union(acu[r],A)
        act=N;print(n+1,[len(x) if x else 0 for x in act],[len(x) if x else 0 for x in acu],flush=True)
    return acu
if __name__=='__main__':
    acu=exacto(int(sys.argv[1]),int(sys.argv[2]));pickle.dump(acu,open('exacto.pkl','wb'))
    # palabras cortas
    for r in range(3):
        W=[('',0)];tot=[]
        for L in range(6):
            W=[(w+c,y) for w,x in W for c,y in acu[r][x].items()];
            if L==4: print('tipo',r,'largo 5:',len(W),' '.join(sorted(w for w,_ in W))[:900])
            if L==5: print('  empiezan aBdBc:',[w for w,_ in W if w.startswith('aBdBc')])
