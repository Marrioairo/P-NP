# Descarga todos los temas del foro de bbchallenge (discuss.bbchallenge.org) en raw/, con /latest.json y /raw/ID.
# uso: python3 -I baja.py   (en una carpeta vacia)
import json,urllib.request,time,os,sys
B='https://discuss.bbchallenge.org'
def get(u):
    for k in range(4):
        try:
            r=urllib.request.urlopen(urllib.request.Request(B+u,headers={'User-Agent':'bb-research-reader/1.0'}),timeout=60); return r.read()
        except Exception as e:
            if getattr(e,'code',0)==404: return None
            time.sleep(3*(k+1))
    raise SystemExit('fallo '+u)
temas={}
p=0
while True:
    d=json.loads(get('/latest.json?no_definitions=true&page=%d'%p)); ts=d['topic_list']['topics']
    if not ts: break
    for t in ts: temas[t['id']]=(t['title'],t['posts_count'],t.get('last_posted_at'))
    p+=1; time.sleep(0.5)
    if not d['topic_list'].get('more_topics_url'): break
json.dump(temas,open('temas.json','w'),indent=0)
print('temas',len(temas))
os.makedirs('raw',exist_ok=True)
for i,(tit,n,_) in temas.items():
    out=[]
    for pg in range(1,n//100+2):
        x=get('/raw/%d?page=%d'%(i,pg))
        if not x: break
        out.append(x.decode('utf8','replace'))
        time.sleep(0.4)
    open('raw/%d.txt'%i,'w').write(tit+'\n'+'\n'.join(out))
print('listo')
