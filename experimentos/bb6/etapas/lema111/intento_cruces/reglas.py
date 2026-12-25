# config: S (cinta a la izquierda; o=0,i=1; ultimo = pegado a la cabeza), X en {a,D,E}, v (palabra derecha sin su primer 0)
# a[v]: cabeza en estado A sobre 0 con v a la derecha. D[v]/E[v]: cabeza en la ultima celda de S, a su derecha 0v.
def paso(S,X,v):
    """-> (S,X,v) | 'sale' (borde derecho) | 'ALTO' | 'izq' (S agotada)"""
    if X=='a':
        if v[:1]=='0': return S,'D','1'+v[1:]
        if v[:2]=='10': return S+'io','a',v[2:]
        if v[:3]=='110': return S+'ioo','a',v[3:]
        if v[:3]=='111': return 'ALTO'
        return 'sale'
    if not S: return 'izq'
    if S[-1]=='i': return (S[:-1],'D','1'+v) if X=='D' else (S[:-1]+'o','a',v)
    if len(S)<2: return 'izq'
    p,t=S[:-2],S[-2]
    if X=='D': return (p,'E','10'+v) if t=='i' else (p+'io','a',v)
    return (p,'D','00'+v) if t=='i' else (p+'o','D','1'+v)
if __name__=='__main__':
    import random
    from izq import tr
    random.seed(3);ok=0
    def cinta(S,X,v):
        s=S.replace('o','0').replace('i','1')
        return (s+'0'+v,len(s),0) if X=='a' else (s+'0'+v,len(s)-1,{'D':3,'E':4}[X])
    for _ in range(200000):
        S=''.join(random.choice('oi') for _ in range(random.randint(0,8)));v=''.join(random.choice('01') for _ in range(random.randint(0,8)));X=random.choice('aDE')
        r=paso(S,X,v)
        if r=='izq': continue
        t,p,q=cinta(S,X,v);t=list(map(int,t));obj=cinta(*r) if isinstance(r,tuple) else r;f=False
        for k in range(14):
            if p>=len(t): f=(obj=='sale');break
            y=tr[q,t[p]]
            if y is None: f=(obj=='ALTO');break
            t[p]=y[0];p+=y[1];q=y[2]
            if isinstance(r,tuple) and (''.join(map(str,t)),p,q)==obj: f=True;break
            if p<0: break
        if not f: print('MAL',S,X,v,r);break
        ok+=1
    print('reglas comprobadas contra M:',ok)
