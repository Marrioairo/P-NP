# Compara la cinta justo antes de cada desborde (v1.txt) con la cinta cuando el motor se asienta despues (v0.txt).
# Genera los archivos con: VOL0=v0.txt VOL=v1.txt ./salto_vuelca 400 100     uso: python3 par.py DESDE HASTA
import sys
def leer(line,hasst):
    p=line.split(); lo=int(p[0]); h=int(p[1]); s=p[-1]; return lo,h,s
def der(s,i):
    out=[]
    while i<len(s):
        if s[i:i+4]=='1010': out.append('X');i+=4;continue
        w=s[i:i+3]
        if w in('010','110','100'): out.append({'010':'0','110':'1','100':'2'}[w]);i+=3;continue
        break
    return out,s[i:]
def izq(s,i): # desde i hacia la izquierda
    out=[]
    while i>=0 and s[i]=='0':
        if i>=3 and s[i-3]=='1' and s[i-2]=='0': out.append('d'+s[i-1]); i-=4
        elif i>=3 and s[i-3:i]=='111': out.append('Y'); i-=4
        elif i>=2 and s[i-2:i]=='11': out.append('T'); i-=3
        else: break
    return out
v0=[l for l in open('v0.txt')]; v1=[l for l in open('v1.txt')]
if __name__=="__main__":
 for i in range(int(sys.argv[1]),int(sys.argv[2])):
     lo,h,s=leer(v1[i],0); lo2,h2,s2=leer(v0[i+1],1)
     a=h-lo; b=h2-lo2
     R,_=der(s,a+3); R2,_=der(s2,b+3)
     C=izq(s,a-2); C2=izq(s2,b-2)
     print('ov',i,'motor',s[a:a+3],'->',s2[b:b+3],'dh',h2-h,'| der',''.join(R[:14]),'->',''.join(R2[:14]),'| izq cerca del motor', ' '.join(C[:8]),'->',' '.join(C2[:8]))
