# Busca las cuatro maquinas (sus 1440 formas: renombres de estados y espejo), sus ids y palabras clave en raw/*.txt.
# uso: python3 -I busca.py   (despues de baja.py)
import itertools,re,glob,json
M={'60779':'1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RE_1LA---','61234':'1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RA_0LE---',
   '66280':'1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RA_0LB---','9169':'1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RE_0LC---'}
def parse(s): return [[s[7*i+3*j:7*i+3*j+3] for j in range(2)] for i in range(6)]
def fmt(T): return '_'.join(''.join(c) for c in T)
def formas(s):
    T=parse(s); out=set()
    for perm in itertools.permutations(range(6)):   # perm[viejo]=nuevo
        for esp in (0,1):
            N=[[None,None] for _ in range(6)]
            for q in range(6):
                for b in range(2):
                    c=T[q][b]
                    if c=='---': N[perm[q]][b]='---'; continue
                    d=c[1]
                    if esp: d={'L':'R','R':'L'}[d]
                    N[perm[q]][b]=c[0]+d+'ABCDEF'[perm['ABCDEF'.index(c[2])]]
            out.add(fmt(N))
    return out
txt={f:open(f).read() for f in glob.glob('raw/*.txt')}
norm={f:t.replace('-','-') for f,t in txt.items()}
for idn,m in M.items():
    F=formas(m); hits=[]
    for f,t in txt.items():
        for x in F:
            if x in t: hits.append((f,x))
        if re.search(r'(?<![0-9])%s(?![0-9])'%idn,t): hits.append((f,'id '+idn))
    print(idn,m,'formas',len(F),'coincidencias',hits)
# familia: prefijo comun en todas sus formas (5 transiciones fijas): buscar subcadenas de la familia
fam='1RB0LE_1LC0RE_0RA0LD_1LA'
for kw in ['two-word','two word','sweeper','F02','stage','Stage','G11','1RB0LE_1LC0RE','0RA0LD_1LA']:
    h=[(f.split('/')[-1],t.count(kw)) for f,t in txt.items() if kw in t]
    print(repr(kw),h[:20])
