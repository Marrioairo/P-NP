#!/usr/bin/env python3
"""M: cintas izquierdas que, visitadas en A una y otra vez (con blanco mas alla), acaban en alto. Exhaustivo hasta N celdas.
La cinta se lee hacia afuera, desde la celda junto a la del evento. Imprime las subpalabras minimas malas. uso: python3 -I mitad_izquierda.py N"""
import itertools,sys
M='1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---'
tr={(i,j):(None if M[i*7+3*j]=='-' else (int(M[i*7+3*j]),1 if M[i*7+3*j+1]=='R' else -1,ord(M[i*7+3*j+2])-65)) for i in range(6) for j in (0,1)}
def visita(T,q=0,lim=10**5):
    t=list(T)+[0]*8;p=0
    for _ in range(lim):
        if p<0:
            while t and t[-1]==0:t.pop()
            return 'ABCDEF'[q],tuple(t)
        if p>=len(t):t+=[0]*8
        y=tr[q,t[p]]
        if y is None:return 'HALT',tuple(t)
        t[p]=y[0];p-=y[1];q=y[2]
    return 'LIMITE',tuple(t)
def mala(T,lim):
    for _ in range(10**5):
        r,T=visita(T)
        if r in('HALT','LIMITE'):return r
        if len(T)>lim:return None      # el acarreo ya paso por toda la cinta inicial
    return 'LIMITE'
if __name__=='__main__':
    N=int(sys.argv[1]);mn=[];lim=0
    for n in range(1,N+1):
        for x in map(''.join,itertools.product('01',repeat=n)):
            if x[-1]=='0' or any(m in x for m in mn):continue
            r=mala(tuple(map(int,x)),n+3)
            if r=='HALT':mn.append(x)
            elif r:lim+=1
    print('hasta',N,'celdas: subpalabras minimas malas',len(mn),'| sin 111:',[m for m in mn if '111' not in m],'| limites:',lim);print(mn)
