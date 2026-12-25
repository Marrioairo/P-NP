import sys
from functools import lru_cache
sys.setrecursionlimit(100000)
dom=set()
# F(v): ('S',) sale | ('H',) alto | (X,u,v') con X en D,E; u='' o 'o' pendiente a la izquierda de la cabeza
def corre(S,X,v):
    """corre con F como caja; S relativa; devuelve salida cuando S no alcanza"""
    while True:
        if X=='a':
            r=F(v)
            if r[0] in 'SH': return r
            X,u,v=r; S+=u
        if S=='' or S=='o': return (X,S,v)
        if S[-1]=='i':
            S=S[:-1]
            if X=='D': v='1'+v
            else: S+='o';X='a'
        else:
            t=S[-2];S=S[:-2]
            if X=='D':
                if t=='i': X,v='E','10'+v
                else: S+='io';X='a'
            else:
                if t=='i': X,v='D','00'+v
                else: S+='o';X='D';v='1'+v
memo={}
def F(v):
    if v in memo: return memo[v]
    if v=='' or v=='1' or v=='11': r=('S',)
    elif v[0]=='0': r=('D','','1'+v[1:])
    elif v[1]=='0': r=corre('io','a',v[2:])
    elif v[2]=='0': r=corre('ioo','a',v[3:])
    else: r=('H',)
    memo[v]=r;return r
def nivel(N):
    """estados de arriba: (X,u,v,k) k=unos seguidos recien leidos; lee celdas nuevas"""
    act={('D','','',0),('D','','0',0),('E','','',0),('E','','1',0)};todos=set(act)
    for n in range(N):
        nx=set()
        for X,u,v,k in act:
            for c in 'oi':
                kk=k+1 if c=='i' else 0
                if kk==3: continue
                S=c+u
                r=corre(S,X,v)
                if r[0]=='H': print('ALTO',X,u,v,c);sys.exit()
                if r[0]!='S': nx.add(r+(kk,))
        act=nx;todos|=nx
    return todos
if __name__=='__main__':
    N=int(sys.argv[1]);T=nivel(N);print('N',N,'arriba',len(T),'dominio F',len(memo),'max len',max(map(len,memo)))
    from collections import Counter
    print(Counter((r[0]+(r[1] if len(r)>1 else '')) for r in memo.values()))
    for v in sorted(memo,key=lambda x:(len(x),x))[:60]: print(v or '-',memo[v],end='; ')
    print()
    # clases de sufijo: prefijo p -> funcion parcial w->salida letra a letra
    for L in range(1,9):
        P={}
        for v,r in memo.items():
            if len(v)<L: continue
            p,w=v[:L],v[L:]
            if r[0] in 'SH': key=(p,'S');out='S'
            else:
                full=r[0]+r[1];q=(r[1]+r[2]);key=(p,full,q[:L]);out=q[L:]
            P.setdefault(p,{})[w]=(key,out)
        # clases por funcion parcial exacta sobre sufijos cortos
        W=6;cl=set()
        for p,f in P.items():
            cl.add(frozenset((w,k[1] if o=='S' else k[1:],o) for w,(k,o) in f.items() if len(w)<=W))
        print('L',L,'prefijos',len(P),'clases exactas suf<=6',len(cl))
