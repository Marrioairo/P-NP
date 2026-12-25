from collections import Counter
import itertools,sys
M='1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---'
tr={(i,j):(None if M[i*7+3*j]=='-' else (int(M[i*7+3*j]),1 if M[i*7+3*j+1]=='R' else -1,ord(M[i*7+3*j+2])-65)) for i in range(6) for j in (0,1)}
def vis(T,q=0,lim=5000):
    """T: cinta izquierda leida hacia afuera (blanco despues). Entra en la celda 0 en estado q. -> (estado al salir a la derecha, T') o HALT"""
    t=list(T)+[0]*8;p=0
    for _ in range(lim):
        if p<0: 
            while t and t[-1]==0:t.pop()
            return 'ABCDEF'[q],tuple(t)
        if p>=len(t): t+= [0]*8
        y=tr[q,t[p]]
        if y is None: return 'HALT',tuple(t)
        t[p]=y[0];p+= -y[1];q=y[2]
    return 'LIM',tuple(t)
if __name__=='__main__':
    C=Counter();H=[]
    for n in range(0,15):
        for T in itertools.product((0,1),repeat=n):
            if n and T[-1]==0: continue
            r,U=vis(T);C[r]+=1
            if r=='HALT':H.append(''.join(map(str,T)))
    print(C);
    mn=[];
    for h in H:
        if not any(m in h for m in mn): mn.append(h)
    print('subpalabras minimas de las que se detienen',mn[:20]); print(sum('1111' in h for h in H),len(H))
    # prefijo decisivo
    def run(T): return max((len(x) for x in ''.join(map(str,T)).split('0')),default=0)
    K=Counter()
    for n in range(0,16):
        for T in itertools.product((0,1),repeat=n):
            if n and T[-1]==0: continue
            r,U=vis(T)
            if r!='HALT': K[run(T),run(U)]+=1
    print('(racha antes, despues)',sorted(K.items()))
