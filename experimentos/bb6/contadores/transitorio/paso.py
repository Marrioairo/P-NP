import sys
T={('A',0):(1,1,'B'),('A',1):(0,-1,'D'),('B',0):(0,-1,'C'),('B',1):(0,1,'E'),('C',0):(1,-1,'A'),('C',1):(0,1,'D'),('D',0):(0,1,'B'),('D',1):(0,-1,'D'),('E',0):(1,1,'C'),('E',1):(1,1,'F'),('F',0):(1,1,'A'),('F',1):None}
RW={'0':'010','1':'110','2':'100','X':'1010'}
def run(ph,ws,K=6,show=True):
    s='10'+'1010'*K+'1'; e=len(s); s+=ph; b=[len(s)]
    for c in ws: s+=RW[c]; b.append(len(s))
    s+='1'; t={i:int(c) for i,c in enumerate(s)}; p=e;q='C';mx=p;j=0;st=0;out=[]
    while st<200000:
        x=t.get(p,0); tr=T[(q,x)]
        if tr is None: return 'ALTO'
        if p>mx:
            mx=p
            while j<len(b) and p>=b[j]:
                lo=min(t);seg=''.join(str(t.get(i,0)) for i in range(p-14,p+10))
                out.append('palabra %d paso %d estado %s | ...%s[%s]%s'%(j,st,q,seg[:14],seg[14],seg[15:]));j+=1
        t[p]=tr[0];p+=tr[1];q=tr[2];st+=1
        if p<2: break
    return out
for ph,ws in (('100','2222100000'),('100','2222200000'),('010','2222000000')):
    print(ph,ws); [print('  ',l) for l in run(ph,ws)[:8]]
