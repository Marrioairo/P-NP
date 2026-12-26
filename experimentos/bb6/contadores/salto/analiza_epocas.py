import sys,collections
E=[]
for l in open(sys.argv[1]):
    f=l.split()
    if len(f)<10 or f[1]!='b': continue
    E.append(dict(zip(['k']+f[1::2],[int(f[0])]+[int(x) for x in f[2::2]])))
print('epocas',len(E))
m=[(e['tope']-4*e['bloq']-2,e['k']) for e in E]
for a,b in((1,20),(20,200),(200,500),(500,1000),(1000,3000),(3000,10000),(10000,10**9)):
    s=[x for x in m if a<=x[1]<b]
    if s: print('margen k-4t-2 en desbordes',a,'-',b,': minimo',min(s),'| bloques max',max(e['bloq'] for e in E if a<=e['k']<b))
print('desborde con tope-desborde minimo',min((e['tope']-e['k'],e['k']) for e in E if e['k']>20))
ret=[(E[i-1]['h']-E[i]['h'],i) for i in range(1,len(E)) if E[i-1]['h']-E[i]['h']>45]
print('retrocesos >45 celdas',len(ret),'max',max(ret))
# recuperacion: cuantos desbordes hasta volver a h previo
rec=collections.Counter()
for d,i in ret:
    if d<200: continue
    j=i
    while j<len(E) and E[j]['h']<E[i-1]['h']-45: j+=1
    rec[j-i]+=1
print('duracion del retroceso (>=200 celdas) en desbordes',sorted(rec.items())[:15])
adv=[E[i]['h']-E[i-1]['h'] for i in range(1,len(E))]
print('minimo de tokens de cadena',min((e['nuevos'],e['k']) for e in E if e['k']>50), 'cadenas de un solo tramo:',[e['k'] for e in E if e['nuevos']<=2 and e['k']>50][:20])
