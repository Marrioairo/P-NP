import pickle,collections
filas=pickle.load(open('filas.pkl','rb'))
def val(ws,m): return sum(int(c)*3**k for k,c in enumerate(ws[:m]))
def passes(rs,x):
    for r in rs:
        x = 3*x if r=='T' else (int(r)+x)//2
        if x==0: return False
    return True
def thr(rs):
    hi=1
    while not passes(rs,hi): hi*=2
    lo=hi//2
    while lo+1<hi:
        mid=(lo+hi)//2
        if passes(rs,mid): hi=mid
        else: lo=mid
    return hi
res=collections.Counter();ej=[]
for i,ok,w0,w1,c0,c1,fin in filas:
    m=0
    while m<min(len(w0),len(w1)) and w0[m]!='X' and w1[m]!='X': m+=1
    if m<6: continue
    D=(val(w1,m)-val(w0,m))%3**m; x=thr(c0)
    off=[(D-((x+r)//3))%3**m for r in range(3)]
    o=min(((D-(x+r)//3+3**m//2)%3**m-3**m//2) for r in range(3))
    for r in range(3):
        o2=(D-(x+r)//3)%3**m; o2=o2 if o2<3**m//2 else o2-3**m
        res[(r,o2)]+=1
print(sorted(res.items(),key=lambda z:-z[1])[:12])
print()
buenos=0;malos=[]
for i,ok,w0,w1,c0,c1,fin in filas:
    m=0
    while m<min(len(w0),len(w1)) and w0[m]!='X' and w1[m]!='X': m+=1
    if m<6: continue
    D=(val(w1,m)-val(w0,m))%3**m; x=thr(c0)
    o=[(D-(x+r)//3)%3**m for r in range(3)]; o=[a if a<3**m//2 else a-3**m for a in o]
    if 0 in o: buenos+=1
    else: malos.append((i,m,o,''.join(w0[:8]),''.join(w1[:8]),len(c0),x%3))
print('N = umbral/3 (redondeo) en',buenos,'de',buenos+len(malos)); [print(z) for z in malos]
