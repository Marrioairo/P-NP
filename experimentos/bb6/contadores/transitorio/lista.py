import numpy as np
n=11;dep=np.load('dep11.npy')
k=np.arange(3**n); I=np.zeros(3**n,np.int64); r=k.copy()
for i in range(n): I+=(r%3)*4**i; r//=3
D=dep[I]; F=['010','110','000','100']
for j in (4,5,6):
    P=3**j; d=D.reshape(-1,P,4)          # resto, prefijo, fase
    un=(d>j).any(0)                       # hay algun resto que lo hace pasar de j
    out=[]
    for p in range(P):
        for f in range(4):
            if un[p,f]: out.append(''.join(str((p//3**i)%3) for i in range(j))+'/'+F[f])
    print('j',j,len(out),out)
# ley: palabras tocadas vs largo del primer tramo de 2 (contando desde el motor)
import collections
for f in range(4):
    c=collections.defaultdict(lambda:[99,0])
    for kk in range(0,3**n,7):
        w=[(kk//3**i)%3 for i in range(n)]
        L=0
        while L<n and w[L]==2: L+=1
        if L>=n-3: continue
        x=int(D[kk,f]); c[L][0]=min(c[L][0],x-L); c[L][1]=max(c[L][1],x-L)
    print('fase',F[f],'(tocadas - tramo inicial de 2s) por largo del tramo: ',{L:tuple(v) for L,v in sorted(c.items())})
