# Regla exacta: W = 3*V + fi(motor); W1 = W0 + umbral. Ademas simula T hasta el desborde y lee W ahi mismo.
import pickle,collections
exec(open('cuenta.py').read().split("T=open(")[0]); exec(open('umbral.py').read().split('res=')[0])
FI={'010':0,'110':1,'100':2,'000':1}
R={('A',0):(1,1,'B'),('A',1):(0,-1,'D'),('B',0):(0,-1,'C'),('B',1):(0,1,'E'),('C',0):(1,-1,'A'),('C',1):(0,1,'D'),('D',0):(0,1,'B'),('D',1):(0,-1,'D'),('E',0):(1,1,'C'),('E',1):(1,1,'F'),('F',0):(1,1,'A')}
T=open('T.txt').read().split('\n');S=open('snaps.txt').read().split('\n')
def m_(a,b):
    m=0
    while m<min(len(a),len(b)) and a[m]!='X' and b[m]!='X': m+=1
    return m
import sys
for i,ok,w0,w1,c0,c1,fin in filas:
    ts,lo,hi,p=cinta(S[i]); tt,lo2,hi2,p2=cinta(T[i+1]); m=m_(w0,w1)
    if m<6: continue
    e0=''.join(str(ts.get(p+k,0)) for k in range(3)); e1=''.join(str(tt.get(p+k,0)) for k in range(3))
    if e0 not in FI or e1 not in FI: print('fase rara',i,e0,e1);continue
    M=3**(m+1); x=thr(c0); d=(3*val(w1,m)+FI[e1]-3*val(w0,m)-FI[e0]-x)%M; d=d if d<M//2 else d-M
    # simular T: valor de W cada vez que cambia hasta salir por la izquierda de lo2
    t=dict(tt);q=T[i+1].split()[4];h=p2;n=0;vis=[];
    while h>=lo2 and n<3000000:
        a=t.get(h,0);w,dd,q2=R[(q,a)];t[h]=w;h+=dd;q=q2;n+=1
        if h==p and q=='C' and t.get(p-1,0)==0: pass
        if h==p-1 : vis.append(n)
    ws,_=derecho(t,p+3,max(hi2,h)); eF=''.join(str(t.get(p+k,0)) for k in range(3)); mm=min(m,m_(w0,ws)); MM=3**(mm+1)
    dF=(3*val(ws,mm)+FI.get(eF,-99)-3*val(w0,mm)-FI[e0]-x)%MM; dF=dF if dF<MM//2 else dF-MM
    print(i,'m',m,'x~2^%d'%x.bit_length(),'en T:',d,'| al salir por la izquierda: pasos',n,'motor',eF,'m',mm,'dif',dF)
