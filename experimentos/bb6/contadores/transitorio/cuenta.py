import sys
def cinta(l):
    f=l.split(); lo=int(f[2]); p=int(f[3]); s=f[6]; return {lo+i:int(c) for i,c in enumerate(s)}, lo, lo+len(s)-1, p
def derecho(t,a,hi):
    ws=[]
    while a<hi:
        w=''.join(str(t.get(a+k,0)) for k in range(4))
        if w=='1010': ws.append('X');a+=4
        elif w[:3] in ('010','110','100'): ws.append({'010':'0','110':'1','100':'2'}[w[:3]]);a+=3
        else: return ws, a
    return ws,a
def izq(t,lo,e):
    # tokens desde el motor hacia la izquierda: 1000=0,1010=1,110=T (gramatica simple Q0)
    out=[];i=e
    while i-lo+1>2:
        if t.get(i,0): break
        w4=''.join(str(t.get(i-3+k,0)) for k in range(4)); w3=w4[1:]
        if w4=='1000': out.append('0');i-=4
        elif w4=='1010': out.append('1');i-=4
        elif w3=='110': out.append('T');i-=3
        else: break
    return out,i
T=open('T.txt').read().split('\n');S=open('snaps.txt').read().split('\n')
filas=[]
for i in range(len(S)-1):
    if not S[i] or not T[i+1]: continue
    ts,lo,hi,p=cinta(S[i]); tt,lo2,hi2,_=cinta(T[i+1])
    ok=tt.get(p-1,0)==1 and tt.get(p+2,0)==0
    w0,_=derecho(ts,p+3,hi); w1,e1=derecho(tt,p+3,hi2)
    c0,_=izq(ts,lo,p-2); c1,_=izq(tt,lo2,p-2)
    filas.append((i,ok,w0,w1,c0,c1,e1==hi2))
import pickle;pickle.dump(filas,open('filas.pkl','wb'))
for i,ok,w0,w1,c0,c1,fin in filas[:6]+filas[100:103]:
    print(i,ok,fin,'| der0',''.join(w0[:25]),'| der1',''.join(w1[:25]),'| izq0',''.join(c0[:30]),len(c0),'| izq1',''.join(c1[:30]),len(c1))
print('motor en el mismo lugar:',sum(f[1] for f in filas),'de',len(filas),'| derecho completo:',sum(f[6] for f in filas))
