# visita de la mitad izquierda; en cada llegada a profundidad nueva d: (estado, region ya pisada w[0..d-1]); mide cuanto vuelve a la derecha antes de volver a avanzar
from izq import tr
from collections import Counter,defaultdict
import sys

def corre(w,q,s1,lim=10**5):
    """w: region pisada (w[-1]=celda junto al frente), cabeza en celda nueva con valor s1, estado q. -> ('A',q',w') avanza | ('S',q') sale | HALT ; con retroceso maximo"""
    t=list(w)+[s1];p=len(w);mn=p;d=len(w)
    for k in range(lim):
        y=tr[q,t[p]]
        if y is None: return 'HALT',q,t,d-mn
        t[p]=y[0];p-=y[1];q=y[2]
        if p<0: return 'S',q,t,d+1
        if p>d: return 'A',q,t,d-mn
        mn=min(mn,p)
    return 'LIM',q,t,d-mn
