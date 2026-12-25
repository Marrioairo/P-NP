import random,re
M="1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---".split('_')
R=random.Random(5); rb=lambda n:[R.randint(0,1) for _ in range(n)]
LU=[[0,1,0],[1,1,0],[1,0,0],[1,0,1,0]]
W=lambda f,n:[x for _ in range(n) for x in f(R.randint(0,1))]
Z=lambda b:[b,0,1,0];Q=lambda b:[0,b,0,1];P=lambda b:[1,0,b,0]
def corre(l,r,n,st='A'):
    t={i:v for i,v in enumerate(r)};t.update({-1-i:v for i,v in enumerate(l)});p=0
    for k in range(n):
        a=M['ABCDEF'.index(st)][3*t.get(p,0):][:3]
        if a=='---':return None
        t[p]=int(a[0]);p+=1 if a[1]=='R' else -1;st=a[2]
    return t,p,st
def ev(t,p,st,lim=400):
    # Ev del otro equipo: estado A, 0 a la izquierda, 0 bajo la cabeza, Z* 11 Q* 01 y cualquier cosa (us=[rest], sin items)
    s=''.join(str(t.get(p+i,0)) for i in range(-1,lim))
    return st=='A' and re.match(r'00(?:[01]010)*11(?:0[01]01)*01',s) is not None
c={'Z vacia, >=2 items, 5 pasos':[0,0],'Z empieza en 1, 8 pasos':[0,0],'Z vacia, 1 item, 5 pasos':[0,0],'Z empieza en 0, 8 pasos':[0,0]}
for _ in range(80000):
    l=[0]+[x for _ in range(R.randint(0,5)) for x in R.choice(LU)]+rb(20)
    z=rb(R.randint(0,3)); n=R.randint(1,3)
    r=[0]+[x for b in z for x in Z(b)]
    for i in range(n):
        r+=[1,1]+W(Q,R.randint(0,3))+[0,1]+W(P,R.randint(0,3))
        if i<n-1:r+=[1,0]
    r+=rb(20)
    k=('Z vacia, >=2 items, 5 pasos' if n>1 else 'Z vacia, 1 item, 5 pasos') if not z else ('Z empieza en 1, 8 pasos' if z[0] else 'Z empieza en 0, 8 pasos')
    x=corre(l,r,5 if not z else 8); c[k][0]+=1; c[k][1]+= x is not None and ev(*x)
for k,v in c.items():print(k,v[1],'de',v[0])
