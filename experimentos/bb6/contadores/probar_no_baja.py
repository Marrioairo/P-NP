"""Intenta refutar espacio_no_baja: python3 probar_no_baja.py CARPETA_MAQUINA SEMILLA N

Usa casc, el llenado y la relectura del otro equipo (refill.py) sobre cadenas al azar.
"""
import sys,os,random,collections
D=os.path.abspath(sys.argv[1]); seed=int(sys.argv[2]); N=int(sys.argv[3]); sys.path.insert(0,D+'/py/transient'); sys.argv=['x','0','0']
src=open(D+'/py/transient/refill.py').read().split('res=collections.Counter()')[0]
os.chdir(D+'/py/transient'); __file__=D+'/py/transient/refill.py'; exec(src)
import casc as C
T1=('t1',None)
def esp(rs,k):
    r=2**k; 
    for x in reversed(rs): r=r//3 if x==T1 else 2*r
    return r
rng=random.Random(seed); res=collections.Counter()
for _ in range(N):
    p=rng.random()*.7
    rs=[T1 if rng.random()<p else ('t0',rng.random()<.5) for _ in range(rng.randint(0,14))]; k=rng.randint(0,14)
    e=esp(rs,k)
    if e==0: continue
    r=C.casc(rs,k); rows=C.rows_of(r[1])
    pw,rest,cells=rr(C.pabsorb(rows,cap(rows)))
    if pw is None: res['no se relee']+=1; continue
    pw=''.join(pw); k2=len(pw)-len(pw.lstrip('1')); w=pw[k2:]
    rs2=[T1 if c=='T' else ('t0',c=='1') for c in reversed(w)]
    t,t2=rs.count(T1),rs2.count(T1); e2=esp(rs2,k2)
    res['%s: %s'%(r[1][0], 'e2>=e' if e2>=e else 'e2>0' if e2>0 else 'E2=0')]+=1
    res['%s: rows %+d bloques %+d'%(r[1][0],len(rs2)+k2-len(rs)-k,t2-t)]+=1
    if k>=2*t: res['k>=2t -> k2>=2t2: %s'%(k2>=2*t2)]+=1
for a,b in sorted(res.items()): print(b,a)
mal=sum(v for a,v in res.items() if a.endswith(('e2>0','E2=0')))
print('REFUTADO en %d'%mal if mal else 'sin fallos'); sys.exit(mal>0)
