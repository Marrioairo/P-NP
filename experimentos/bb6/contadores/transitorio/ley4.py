import numpy as np,collections
n=11;N=4**n;dep=np.load('dep11.npy').astype(int)
dd=np.zeros((N,4),np.int16);db=np.zeros((N,4),np.int16)
for p in range(3):
    x=np.fromfile('e%d.bin'%p,dtype=np.uint8).reshape(-1,4,4); dd[p::3]=x[:,:,1].astype(int)-60; db[p::3]=x[:,:,2].astype(int)-60
F=['010','110','000','100'];S='012X'
w=np.arange(N,dtype=np.int64); ws=np.stack([(w>>(2*i))&3 for i in range(n)],1)
L=np.zeros(N,int); alive=np.ones(N,bool)
for i in range(n): alive&=ws[:,i]==2; L+=alive
for conX in (False,True):
  sel=np.ones(N,bool) if conX else (ws!=3).all(1)
  for V in (1,2,3,4,5):
    ok=sel&(L>=1)&(L+V<=n-1)
    idx=np.where(ok)[0]; tail=np.zeros(len(idx),np.int64)
    for v in range(V): tail=tail*4+ws[idx,L[idx]+v]
    malos=0;claves=0;res=collections.Counter();ej=[]
    for f in range(4):
        rr=dep[idx,f]-L[idx]<=V   # resuelto dentro de la ventana
        k=tail[rr];l=L[idx][rr];a=dd[idx[rr],f];b=db[idx[rr],f];d=dep[idx[rr],f]-l
        for s in (0,1):
            pass
        arr=np.stack([k,a,b-l,d],1);arr0=np.stack([k,a,b,d],1)
        u1=np.unique(arr,axis=0);u0=np.unique(arr0,axis=0)
        c1=collections.Counter(u1[:,0]);c0=collections.Counter(u0[:,0])
        for kk in set(k):
            claves+=1
            if c1[kk]==1: res['bloques=L+c']+=1
            elif c0[kk]==1: res['bloques=c']+=1
            else:
                malos+=1
                if len(ej)<3: ej.append((F[f],''.join(S[(int(kk)>>(2*(V-1-i)))&3] for i in range(V)),sorted(set(zip(l.tolist(),a.tolist(),b.tolist())))[:6]))
    print('con X' if conX else 'sin X','L>=1, V',V,'claves',claves,dict(res),'no cumplen',malos,ej)
