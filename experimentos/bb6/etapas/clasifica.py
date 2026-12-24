#!/usr/bin/env python3
"""Clasifica los cambios de etapa de M (primera maquina, en espejo) y mide si la lista de casos se cierra al doblar etapas.

Importa el seguidor de etapas de fractal-geometry-explorer/busy-beaver-explorer (stage_law.py, stage_change.py: lectura, ley y
saltos; de sus autores) y pone motor.c debajo para correr celda por celda. La clasificacion es de aqui.
uso: BBE=<repo> MOTOR=motor.so python3 clasifica.py ETAPAS SEGUNDOS [salida.jsonl]"""
import os,sys,time,ctypes as C,json
from collections import Counter
sys.dont_write_bytecode=True; sys.setrecursionlimit(100000)
FAM=os.path.join(os.environ['BBE'],'holdouts','1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RA_0LB---','py'); sys.path.insert(0,FAM)
import stages as ST, stage_law as L, stage_change as SC
from wordchain import Sim,ptab
from latestage import copy_sim
M='1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---'; L.M=SC.M=M
lib=C.CDLL(os.path.abspath(os.environ['MOTOR']))
class E(C.Structure): _fields_=[('p',C.c_int64),('st',C.c_int32),('alto',C.c_int32),('lo',C.c_int64),('hi',C.c_int64)]
for f in ('corre','hasta','visitas','cruces'): getattr(lib,f).restype=C.c_int64
lib.tabla(M.encode()); I64=C.c_int64
def buf(t): return (C.c_uint8*len(t)).from_buffer(t)
def ent(s): return E(s.p,s.st,0,s.p,s.p)
def run_to_event(s,e,n):
    x=ent(s); ok=C.c_int(0); k=lib.hasta(buf(s.t),C.byref(x),I64(e),I64(n),C.byref(ok)); s.p,s.st=x.p,x.st
    return ('HALT' if x.alto else 'event' if ok.value else None),k
L.run_to_event=run_to_event
def visit_cells(s,steps=3*10**6):
    """celdas de giro (C sobre 0) mas frecuentes; mismo criterio de 100 pasadas"""
    h=(C.c_int32*len(s.t))(); x=ent(s); lib.visitas(buf(s.t),C.byref(x),I64(steps),h); s.p,s.st=x.p,x.st
    lo,hi=max(0,x.lo-1),x.hi+2
    c=[(h[i],i) for i in range(lo,hi) if h[i]>=100]
    return [i for n,i in sorted(c,key=lambda y:(-y[0],y[1]))][:40]
L.find_visit_cells=lambda s:[v for v in visit_cells(s)]
def buena(s,e): return L.good_cell(s,e)
def busca(s,e):
    """celda de evento siguiente, sin avanzar s"""
    if e is not None and buena(s,e): return e
    c=copy_sim(s)
    for _ in range(12):
        for v in visit_cells(c)[:12]:
            if buena(c,v+1): return v+1
    return None
def comp(seq):
    out=[]
    for x in seq:
        if not out or out[-1]!=x: out.append(x)
    return tuple(out)
def main():
    ETAPAS,SEG=int(sys.argv[1]),float(sys.argv[2]); fo=open(sys.argv[3],'w') if len(sys.argv)>3 else None
    t0=time.time(); s=Sim(ptab(M)); s.v=None; s.st=1; x=ent(s); lib.corre(buf(s.t),C.byref(x),I64(10**8)); s.p,s.st=x.p,x.st
    e=None; etapa=ret=nue=0; otros=Counter(); tipos=Counter(); aristas=Counter(); firmas=Counter(); simples=Counter(); palabras=Counter(); estados=Counter(); clase=Counter(); hist=[]; marca=5; end='fin'
    while etapa<ETAPAS and time.time()-t0<SEG:
        ep=e; e=busca(s,e)
        if e is None: end='sin celda de evento'; break
        # avanzar hasta un evento legible que cumpla la ley en el siguiente (o cuya lectura ya no la tenga)
        while True:
            ev,r=L.next_event(s,e)
            if ev!='event': end=str(ev); break
            if e==ep: break
            l=L.law(r)
            if l is None: continue
            c=copy_sim(s); ev2,r2=L.next_event(c,e)
            if ev2=='event' and r2==l: break
        if end!='fin': break
        if ep is not None and viejo is not None:
            kind='regreso' if e==ep else 'celda_nueva'
            if e==ep: ret+=1
            else: nue+=1
            rec=analiza(vs,ep,viejo,s,e,r,kind)
            clase[(kind,)+rec['clase']]+=1
            for a in rec['tipos']: tipos[a]+=1
            for a in rec['aristas']: aristas[a]+=1
            firmas[rec['firma']]+=1
            for a in rec['tipos']: simples[a[:4]]+=1; palabras[a[4]]+=1; palabras[a[5]]+=1
            if fo: rec.update(etapa=etapa,tipo=kind,dv=e-ep); fo.write(json.dumps({k:rec[k] for k in('etapa','tipo','dv','clase','tipos','detalle')})+'\n'); fo.flush()
        if e!=ep:
            etapa+=1
        if etapa>=marca or etapa>=ETAPAS:
            hist.append((etapa,ret,nue,len(simples),len(palabras),max(map(len,palabras),default=0)//2,len(tipos),len(aristas),len(firmas),sum(1 for k in firmas.values() if k==1))); print('etapas %d regresos %d nuevas %d | tipos simples %d, palabras de cruce %d (la mas larga %d) | tipos con cruces %d, pares contiguos %d, firmas %d (vistas una vez %d) t=%.0f'%(hist[-1]+(time.time()-t0,)),flush=True); marca*=2
        viejo=None
        while True: # dentro de la etapa: saltos por la ley
            if L.law(r) is None: viejo=r; vs=copy_sim(s); break
            j=L.longest(lambda n:L.jump(r,n))
            if j>1: L.write(s,e,L.jump(r,j-1))
            ev,r=L.next_event(s,e)
            if ev!='event': end=str(ev); break
        if viejo is None: break
    print('palabras:',sorted(palabras.items(),key=lambda x:-x[1]))
    print('termino:',end,'etapas',etapa,'regresos',ret,'nuevas',nue,'t=%.0f'%(time.time()-t0))
    for k,v in clase.most_common(60): print(v,k)
def analiza(vs,ep,viejo,s,e,r,kind):
    its=viejo[2]+[viejo[3]]; rama='R' if L.evNext(viejo[1],viejo[2],viejo[3]) is None else ''; rama+='L' if L.linc(viejo[0]) is None else ''
    its2=[(q,p if p is not None else []) for q,p in its]; ph=SC.phases(its2) or [(0,0)]*len(its)
    abierto=viejo[3][1] is None
    sp=SC.separators(ep,(viejo[0],viejo[1],[ (q,p) for q,p in its2[:-1]],its2[-1]))
    f=(C.c_int32*len(vs.t))()
    for k,x in enumerate(sp): f[x[0]]=k+1
    fin=sp[-1][1]+2+4*len(its2[-1][1]); f[fin]=len(sp)+1
    c=copy_sim(vs); reg=(I64*2000000)(); x=ent(c); n=lib.cruces(buf(c.t),C.byref(x),I64(e),I64(1),I64(10**9),f,reg,I64(2000000))
    # primera llegada a e puede no ser aun el evento leido: basta para la onda de regreso
    cr=[(reg[i]//2//64,'ABCDEF'[reg[i]//2%64],'>' if reg[i]&1 else '<') for i in range(max(0,min(n,2000000)))]
    i0=next((i for i,a in enumerate(cr) if a[0]==len(sp) and a[2]=='>'),None); post=cr[i0:] if i0 is not None else []
    porf={}
    for k,q,d in post: porf.setdefault(k,[]).append(d+q)
    pasa_fin=sum(1 for a in post if a[0]==len(sp) and a[2]=='>')
    T=[]
    for k,(q,p) in enumerate(its2):
        T.append((ph[k],int(bool(q)),int(bool(p)),int(k==len(its2)-1),''.join(porf.get(k,[]))[:400],''.join(porf.get(k+1,[]))[:400]))
    firma=comp(T)
    return {'clase':(rama,'abierto' if abierto else 'cerrado','fin x%d'%min(pasa_fin,4)),'tipos':T,'aristas':list(zip(T,T[1:])),'firma':firma,'detalle':{'z':len(viejo[1]),'us':viejo[0][:8],'items':[(len(q),len(p)) for q,p in its2],'fases':ph}}
if __name__=='__main__': main()
