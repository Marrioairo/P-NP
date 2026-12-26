"""python3 ventana.py CARPETA_MAQUINA CINTAS.log   (usa entera.py y, del otro equipo, engpos_5.4e279.txt)

Movimiento del motor en el desborde li contra (palabra del motor, primeras w palabras del contador derecho), leidas en el
ultimo momento antes del desborde con la cabeza en el motor en C. Cuenta claves con dos movimientos distintos."""
import sys,collections
B=sys.argv[1]
exec(open('entera.py').read().split('for li in range')[0])
def rparse(tape,a,lim=6000):
    w=[];p=a
    while p<a+lim:
        s=''.join(str(tape.get(p+i,0)) for i in range(4))
        if s=='1010': w.append('X');p+=4;continue
        if s[:3] in ('010','110','100'): w.append({'010':'0','110':'1','100':'2'}[s[:3]]);p+=3;continue
        w.append('F' if s=='1000' else '?');break
    return w
D=[]
for li in range(1,len(lines)):
    if li not in eng or li-1 not in eng: continue
    e=eng[li-1]; tape,p,s,lo=load(li); last,tov=run(tape,p,s,3*10**6,lo,e)
    if tov is None or last is None: continue
    t0,c=last; tape,p,s,lo=load(li); run(tape,p,s,t0,lo-10**9,None)
    D.append((li,''.join(str(tape.get(c+i,0)) for i in range(3)),rparse(tape,c+3),eng[li]-e))
print('desbordes leidos',len(D),'| movimientos',collections.Counter(d for *_,d in D).most_common(12))
for w in (1,2,3,4,6,8,10,12,16,20):
    g=collections.defaultdict(set)
    for li,m,r,d in D: g[(m,''.join(r[:w]))].add(d)
    malas=[k for k,v in g.items() if len(v)>1]
    print('w',w,'claves',len(g),'con dos o mas movimientos',len(malas),(malas[0],sorted(g[malas[0]])) if malas else '')
