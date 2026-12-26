import pickle,collections
filas=pickle.load(open('filas.pkl','rb'))
def val(ws,m): return sum(int(c)*3**k for k,c in enumerate(ws[:m]))
def v3(x,m):
    k=0
    while k<m and x%3==0: x//=3;k+=1
    return k
def t2(ws):
    L=0
    while L<len(ws) and ws[L]=='2': L+=1
    return L
rows=[]
for i,ok,w0,w1,c0,c1,fin in filas:
    m=0
    while m<min(len(w0),len(w1)) and w0[m]!='X' and w1[m]!='X': m+=1
    if m<6: continue
    D=(val(w1,m)-val(w0,m))%3**m
    b=c0.count('T'); a=len(c0)-b
    # posicion del primer digito 1 en la cadena (lado motor) y forma
    rows.append((i,m,D,v3(D,m),t2(w0),t2(w1),a,b,''.join(c0[:12])))
print('casos',len(rows))
print('v3(N) distribucion',collections.Counter(r[3] for r in rows))
print('N mod 9',collections.Counter(r[2]%9 for r in rows))
print('N mod 27',sorted(collections.Counter(r[2]%27 for r in rows).items()))
print('N mod 3 contra bloques mod 2:',collections.Counter((r[2]%3,r[7]%2) for r in rows))
print('N mod 3 contra digitos mod 2:',collections.Counter((r[2]%3,r[6]%2) for r in rows))
for r in rows[:15]: print(r)
