// Aprende un invariante regular que demuestre que una maquina no se detiene (FAR guiado por contraejemplos, estilo L*).
//  - Un AFD D clasifica la media cinta izquierda (leida desde el infinito en blanco hacia la cabeza).
//  - La media cinta derecha se trata EXACTA, como la pila de un sistema de pila: control = (estado, clase izquierda).
//  - Se satura post*. Si ningun alto es alcanzable, D es un certificado. Si no, el camino abstracto al alto da un
//    contexto (q, derecha) que separa dos cintas izquierdas de la misma clase (Rivest-Schapire) y D se refina.
// uso: aprende MAQUINA ESPEJO(0/1) ESTADO_INICIAL T0 TSIM SEGUNDOS [archivo_salida]
// El certificado NO se da por bueno aqui: falta escribir un verificador aparte (hasta hoy no ha salido ninguno).
#include <bits/stdc++.h>
#include <chrono>
using namespace std;
typedef unsigned long long u64; typedef unsigned int u32;
int W[6][2],Mv[6][2],Nx[6][2]; long TSIM; double LIMITE;
static auto t0c=chrono::steady_clock::now();
double seg(){return chrono::duration<double>(chrono::steady_clock::now()-t0c).count();}
long nq=0;
const int CT=1<<18; static unsigned char ct[CT];
// alto? cinta = izq (izq.back() junto a la cabeza) , der (der[0] bajo la cabeza, tras u celdas)
bool alto(const string&izq,const string&u,int q,const string&der){
  nq++;int o=CT/2;int a=o-(int)izq.size()-(int)u.size();
  memcpy(ct+a,izq.data(),izq.size());memcpy(ct+a+izq.size(),u.data(),u.size());memcpy(ct+o,der.data(),der.size());
  int lo=a,hi=o+der.size(),p=o;bool h=false;
  for(long i=0;i<TSIM;i++){int s=ct[p];if(Nx[q][s]<0){h=true;break;}ct[p]=W[q][s];int m=Mv[q][s];q=Nx[q][s];p+=m;if(p<lo)lo=p;else if(p>hi)hi=p;if(p<4||p>CT-4)break;}
  memset(ct+lo,0,hi-lo+1);return h;}
struct Ctx{string u,der;int q;};
vector<Ctx> E; struct Nodo{int e;int h[2];int cl;}; vector<Nodo> A; // arbol de discriminacion
vector<string> rep; vector<array<int,2>> D; vector<int> hoja;
int cribar(const string&x){int n=0;while(A[n].e>=0){Ctx&c=E[A[n].e];n=A[n].h[alto(x,c.u,c.q,c.der)];}return A[n].cl;}
struct Tr{int p;int g;int q;};
struct Info{long d;int raz;int a,b;bool fin;};// d = longitud total de corrida (orden BFS) con que se descubrio
// // raz 0 inicial,1 pop (a=eps,b=trans),2 push(fresca),3 push abajo(a=trans)
int main(int c,char**v){
  string m=v[1];int esp=atoi(v[2]);int q0=v[3][0]-'A';long T0=atol(v[4]);TSIM=atol(v[5]);LIMITE=atof(v[6]);
  for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*p=m.c_str()+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=((p[1]=='R')^esp)?1:-1;Nx[i][j]=p[2]-'A';}
  string L0,S0;int qi=q0;{vector<char>t(1<<20,0);int p=1<<19,lo=p,hi=p;for(long i=0;i<T0;i++){int s=t[p];if(Nx[qi][s]<0){puts("alto real");return 0;}t[p]=W[qi][s];p+=Mv[qi][s];qi=Nx[qi][s];lo=min(lo,p);hi=max(hi,p);}
    L0=string(&t[lo],&t[p]);S0=string(&t[p],&t[hi]+1);while(S0.size()>1&&S0.back()==0)S0.pop_back();size_t z=0;while(z<L0.size()&&!L0[z])z++;L0=L0.substr(z);}
  A.push_back({-1,{0,0},0});rep.push_back("");hoja.push_back(0);D.push_back({-1,-1});
  double ult=0;long maxcam=0;
  for(int it=0;;it++){
    int N=rep.size();
    if(seg()>LIMITE){printf("%s esp=%d: tiempo; clases=%d iter=%d\n",m.c_str(),esp,N,it);return 0;}
    if(seg()-ult>10){ult=seg();fprintf(stderr,"%s esp=%d t=%.0f clases=%d consultas=%ld camino=%ld rep=%zu\n",m.c_str(),esp,ult,N,nq,maxcam,rep.back().size());maxcam=0;}
    vector<vector<pair<int,int>>> pre(N);vector<array<char,2>> viva(N,{0,0});
    // automata: controles (q,c)=q*N+c ; m(p,b)=6N+2p+b ; iniciales I0.. ; final
    int NC=6*N,B0=NC+2*NC,k=S0.size();int F=B0+k; // estado tras leer i simbolos: B0+i (i>=1), F al final con lazo 0
    auto est=[&](int i){return i>=k?F:B0+i;};
    vector<Tr> tr;vector<Info> in;unordered_map<u64,int> id;id.reserve(1<<16);
    auto clave=[&](int p,int g,int q){return ((u64)p<<34)|((u64)(g+1)<<32)|(u32)q;};
    typedef pair<long,int> PI;priority_queue<PI,vector<PI>,greater<PI>> Q;
    vector<vector<int>> sal(F+1),eps(F+1);
    auto rel=[&](int p,int g,int q,long d,int raz,int a,int b){u64 ky=clave(p,g,q);auto r=id.emplace(ky,(int)tr.size());int i=r.first->second;
      if(r.second){tr.push_back({p,g,q});in.push_back({d,raz,a,b,false});Q.push({d,i});}
      else if(!in[i].fin&&d<in[i].d){in[i].d=d;in[i].raz=raz;in[i].a=a;in[i].b=b;Q.push({d,i});}};
    vector<vector<int>> izqs(N); // transiciones ya procesadas que mueven a la izquierda desde la clase
    auto empuja=[&](int i,int c2,int b){Tr t=tr[i];int q=t.p/N,s=t.g;long d=in[i].d;int p2=Nx[q][s]*N+c2;int mm=NC+2*p2+b;rel(p2,b,mm,d+1,2,-1,-1);rel(mm,W[q][s],t.q,d+1,3,i,-1);};
    auto delta=[&](int c1,int b){if(D[c1][b]<0)D[c1][b]=cribar(rep[c1]+(char)b);int r=D[c1][b];
      if(!viva[c1][b]){viva[c1][b]=1;pre[r].push_back({c1,b});for(size_t z=0;z<izqs[r].size();z++)empuja(izqs[r][z],c1,b);}return r;};
    delta(0,0);
    int c0=0;for(char x:L0)c0=delta(c0,x);
    rel(qi*N+c0,S0[0],est(1),0,0,-1,-1);for(int i=1;i<k;i++)rel(est(i),S0[i],est(i+1),0,0,-1,-1);rel(F,0,F,0,0,-1,-1);
    vector<int> males;static const size_t KM=getenv("KM")?atoi(getenv("KM")):40;vector<char> visto(NC,0);long dmal=0;
    while(!Q.empty()){auto [d,i]=Q.top();Q.pop();if(in[i].fin||d!=in[i].d)continue;in[i].fin=true;Tr t=tr[i];
      if(t.g<0){eps[t.q].push_back(i);for(size_t z=0;z<sal[t.q].size();z++){int j=sal[t.q][z];rel(t.p,tr[j].g,tr[j].q,max(d,in[j].d),1,i,j);}continue;}
      if(t.p<NC){int q=t.p/N,cl=t.p%N,s=t.g;if(Nx[q][s]<0){if(!visto[t.p]){visto[t.p]=1;males.push_back(i);if(males.size()==1)dmal=d;}if(males.size()>=KM||d>4*dmal+200)break;continue;}
        if(!males.empty()&&d>4*dmal+200)break;
        if(Mv[q][s]>0){int c9=delta(cl,W[q][s]);rel(Nx[q][s]*N+c9,-1,t.q,d+1,4,i,-1);}
        else{izqs[cl].push_back(i);for(size_t z=0;z<pre[cl].size();z++){auto [c2,b]=pre[cl][z];empuja(i,c2,b);}}
      }else{sal[t.p].push_back(i);for(size_t z=0;z<eps[t.p].size();z++){int e=eps[t.p][z];rel(tr[e].p,t.g,t.q,max(in[e].d,d),1,e,i);}}
      if((tr.size()&0xffff)==0&&seg()>LIMITE)break;
    }
    if(males.empty()&&Q.empty()){
      printf("CERRADO %s esp=%d clases=%d iter=%d transiciones=%zu consultas=%ld t=%.1f\n",m.c_str(),esp,N,it,tr.size(),nq,seg());
      if(c>7){ofstream f(v[7]);f<<m<<"\n"<<esp<<" "<<v[3]<<" "<<T0<<"\n"<<N<<"\n";for(int i=0;i<N;i++)f<<(viva[i][0]?D[i][0]:-1)<<" "<<(viva[i][1]?D[i][1]:-1)<<"\n";}
      return 0;}
    if(males.empty())continue;
    // cada alto alcanzable da un camino; se desenrolla hacia atras con los testigos
    int l0=L0.size();vector<int> cl0(l0+1);cl0[0]=0;for(int i=0;i<l0;i++)cl0[i+1]=D[cl0[i]][(int)L0[i]];
    vector<vector<int>> sa(F+1);for(size_t i=0;i<tr.size();i++)if(tr[i].g>=0&&tr[i].p>=NC)sa[tr[i].p].push_back(i);
    int hechos=0;
    for(int mal:males){
    vector<int> cam;vector<int> cs;vector<signed char> bs;
    {int q=tr[mal].q;unordered_map<int,pair<long,int>> ds;priority_queue<PI,vector<PI>,greater<PI>> P;ds[q]={0,-1};P.push({0,q});
      while(!P.empty()){auto [d,x]=P.top();P.pop();if(d!=ds[x].first)continue;if(x==F)break;for(int i:sa[x]){auto r=ds.find(tr[i].q);if(r==ds.end()||d+in[i].d<r->second.first){ds[tr[i].q]={d+in[i].d,i};P.push({d+in[i].d,tr[i].q});}}}
      for(int x=F;x!=q;){int i=ds[x].second;cam.push_back(i);x=tr[i].p;}cam.push_back(mal);}
    cs.push_back(tr[mal].p);bs.push_back(tr[mal].g);
    while(in[cam.back()].raz){int i=cam.back();Info&f=in[i];cam.pop_back();
      if(f.raz==1){cam.push_back(f.b);cam.push_back(in[f.a].a);}else{int y=cam.back();cam.pop_back();cam.push_back(in[y].a);}
      cs.push_back(tr[cam.back()].p);bs.push_back(tr[cam.back()].g);if(cs.size()>50000000){puts("camino enorme");return 0;}}
    reverse(cs.begin(),cs.end());reverse(bs.begin(),bs.end());long n=cs.size();maxcam=max(maxcam,n);
    auto pila2=[&](long i){string s(S0.rbegin(),S0.rend());for(long j=0;j<i;j++){int q=cs[j]/N;int x=bs[j];if(!s.empty())s.pop_back();
        if(Mv[q][x]<0){s.push_back(W[q][x]);s.push_back(bs[j+1]);}}
      if(s.empty())s.push_back(0);reverse(s.begin(),s.end());return s;};
    auto haltea=[&](long i){ if(i<=l0)return alto(rep[cl0[i]],L0.substr(i),qi,S0); i-=l0; return alto(rep[cs[i]%N],"",cs[i]/N,pila2(i));};
    long lo=0,hi=l0+n-1; if(haltea(0)){puts("el inicio se detiene?");return 0;}
    while(hi-lo>1){long md=(lo+hi)/2;if(haltea(md))hi=md;else lo=md;}
    string x;int cla;Ctx e; bool xh; // x = extension de un representante, en clase cla, con respuesta xh en e
    if(hi<=l0){x=rep[cl0[lo]]+L0[lo];cla=cl0[hi];e={L0.substr(hi),S0,qi};}
    else{long j=lo-l0;int q=cs[j]/N,s=bs[j];if(Mv[q][s]>0){x=rep[cs[j]%N]+(char)W[q][s];cla=cs[j+1]%N;e={"",pila2(j+1),cs[j+1]/N};}
      else{x=rep[cs[j+1]%N]+(char)bs[j+1];cla=cs[j]%N;e={"",pila2(j),q};}}
    if(hechos&&cribar(x)!=cla)continue;
    xh=alto(x,e.u,e.q,e.der);bool rh=alto(rep[cla],e.u,e.q,e.der);
    if(xh==rh){if(hechos)continue;printf("%s: sin separacion (TSIM corto?) clases=%d\n",m.c_str(),N);return 0;}
    if(getenv("VER")){auto P=[](string z){for(char&c:z)c+='0';return z;};printf("%d de %d: x=%s rep=%s | %s %c %s  x_alto=%d cam=%ld en %ld\n",N,cla,P(x).c_str(),P(rep[cla]).c_str(),P(e.u).c_str(),'A'+e.q,P(e.der).c_str(),(int)xh,n,hi);}
    hechos++;int nv=rep.size();E.push_back(e);int h=hoja[cla];int n1=A.size();A.push_back({-1,{0,0},cla});A.push_back({-1,{0,0},nv});
    A[h].e=E.size()-1;A[h].h[rh]=n1;A[h].h[xh]=n1+1;hoja[cla]=n1;hoja.push_back(n1+1);rep.push_back(x);
    for(int i=0;i<nv;i++)for(int b=0;b<2;b++)if(D[i][b]==cla){string y=rep[i]+(char)b;if(alto(y,e.u,e.q,e.der)==xh)D[i][b]=nv;}
    D.push_back({-1,-1});
    }
  }
}
