import sys,re,collections,math,random
B=sys.argv[1]
T={('A',0):(1,1,'B'),('A',1):(0,-1,'D'),('B',0):(0,-1,'C'),('B',1):(0,1,'E'),('C',0):(1,-1,'A'),('C',1):(0,1,'D'),('D',0):(0,1,'B'),('D',1):(0,-1,'D'),('E',0):(1,1,'C'),('E',1):(1,1,'F'),('F',0):(1,1,'A'),('F',1):None}
eng={int(f[0]):int(f[1]) for f in (l.split() for l in open(B+'/py/transient/results/engpos_5.4e279.txt')) if len(f)==2 and f[0].isdigit()}
L=[l.split() for l in open('T.txt')]; J=[];cnt=collections.Counter();mal=0;frac=[]
for l in open('reales.txt'):
    m=re.match(r'(\d+) tov=(-?\d+) lset=(-?\d+)',l); i,tov,ls=map(int,m.groups())
    if ls<0 or i-1 not in eng: continue
    f=L[i]; lo=int(f[2]);p=int(f[3]);q=f[4];t={lo+k:1 for k,c in enumerate(f[6]) if c=='1'};hi=max(t)
    e=eng[i-1]; s=0;mr=-10**9;lim=tov+ls
    # palabras del contador en el momento del desborde
    fin=None
    while s<lim:
        if s==tov:
            a=e+3;fin=[];ok=1
            while a<hi:
                w=''.join(str(t.get(a+k,0)) for k in range(4))
                if w=='1010': a+=4;c='X'
                elif w[:3] in('010','110','100'): c={'010':'0','110':'1','100':'2'}[w[:3]];a+=3
                else: ok=0;break
                fin.append((a,c))
            if not ok: fin=None;break
        x=t.get(p,0);w,d,q2=T[(q,x)]
        if w:t[p]=1
        else:t.pop(p,None)
        p+=d;q=q2;s+=1
        if s>tov:mr=max(mr,p)
        if p>hi and x: hi=p
        if t: pass
    if fin is None: mal+=1;continue
    j=sum(1 for k in range(len(fin)) if mr>=(fin[k-1][0] if k else e+3)); J.append(j);cnt.update(c for _,c in fin);frac.append((j/len(fin),i,j,len(fin)))
n=sum(cnt.values());print('desbordes reales medidos',len(J),'sin leer',mal,'| frecuencia de palabras',{k:round(v/n,3) for k,v in sorted(cnt.items())})
print('palabras tocadas: max',max(J),'media',round(sum(J)/len(J),2)); c=collections.Counter(J)
print('fraccion con j> 1..12: ',[round(sum(v for k,v in c.items() if k>x)/len(J),3) for x in range(1,13)])
print('mayor fraccion del contador tocada con desborde>=30:',sorted((x for x in frac if x[1]>=30),reverse=True)[:4])
