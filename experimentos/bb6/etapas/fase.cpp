// Invariante regular con AFD "ventana con fase": la clase de la media cinta izquierda es una palabra w (a lo mas n celdas);
//   delta(w,b) = recorta_n(reduce(w b)), donde reduce quita 4 celdas de una racha final de periodo 2 con mas de c2+3 celdas
//   y 3 celdas de una racha final de periodo 3 con mas de c3+2: se olvida lo lejano, pero no la fase de las rachas.
// La media cinta derecha es exacta (pila): se satura post* de forma perezosa. Cualquier delta sirve: la solidez no depende de el.
// uso: fase MAQUINA ESPEJO ESTADO0 n c2 c3 MAXTR(millones) [certificado]
#include <bits/stdc++.h>
#include <chrono>
using namespace std; typedef unsigned long long u64; typedef unsigned u32;
int W[6][2],Mv[6][2],Nx[6][2];int n,c2,c3;
static bool per(const string&w,int p,int l){int k=w.size();if(k<l)return false;for(int i=k-l;i+p<k;i++)if(w[i]!=w[i+p])return false;return true;}
string paso(string w,char b){
  if(w.empty()&&b=='0')return w; // "" = todo blanco
  w+=b;
  if(c2&&per(w,2,c2+4)&&!per(w,1,2))w.resize(w.size()-4);
  if(c3&&per(w,3,c3+3)&&!per(w,1,3))w.resize(w.size()-3);
  if((int)w.size()>n){w=w.substr(w.size()-n);} // '.' marca "no blanco" cuando ya se recorto
  return w;}
// tabla hash abierta u64->int
struct H{vector<u64>k;vector<int>v;size_t m,c=0;H(size_t b=1<<20):k(b,~0ull),v(b),m(b-1){}
  static u64 h(u64 x){x^=x>>31;x*=0x9E3779B97F4A7C15ull;return x^(x>>29);}
  int*get(u64 x,bool&nu){if(c*10>k.size()*6){H g(k.size()*2);for(size_t i=0;i<k.size();i++)if(k[i]!=~0ull){bool z;*g.get(k[i],z)=v[i];}swap(k,g.k);swap(v,g.v);m=g.m;}
    size_t i=h(x)&m;while(k[i]!=~0ull&&k[i]!=x)i=(i+1)&m;nu=k[i]==~0ull;if(nu){k[i]=x;c++;}return &v[i];}};
struct Tr{int p,q,a,b;signed char g,raz;};
vector<Tr> tr;H id;vector<string> cw;unordered_map<string,int> ci;vector<array<int,2>> D;vector<vector<pair<int,char>>> pre;vector<vector<int>> izqs;
vector<vector<int>> sal,eps;deque<int> Q;
int clase(const string&w){auto r=ci.emplace(w,cw.size());if(r.second){cw.push_back(w);D.push_back({-1,-1});pre.emplace_back();izqs.emplace_back();}return r.first->second;}
// nodos: 0 = F, 1..k-1 pila inicial, luego control (q,c) = K0+18c+q ; m(q,c,b) = K0+18c+6+2q+b
int K0;
void rel(int p,int g,int q,int raz,int a,int b){bool nu;int*x=id.get(((u64)p<<34)|((u64)(g+1)<<32)|(u32)q,nu);if(nu){*x=tr.size();tr.push_back({p,q,a,b,(signed char)g,(signed char)raz});Q.push_back(*x);}}
void asg(int x){if((int)sal.size()<=x){sal.resize(x+x/2+64);eps.resize(x+x/2+64);}}
void empuja(int i,int c,int b){int q=(tr[i].p-K0)%18,s=tr[i].g;int p2=K0+18*c+Nx[q][s];int m=K0+18*c+6+2*Nx[q][s]+b;int w=W[q][s],tq=tr[i].q;rel(p2,b,m,2,i,-1);rel(m,w,tq,3,i,-1);}
int delta(int c,int b){if(D[c][b]<0){int r=clase(paso(cw[c],'0'+b));D[c][b]=r;pre[r].push_back({c,(char)b});for(size_t z=0;z<izqs[r].size();z++)empuja(izqs[r][z],c,b);}return D[c][b];}
int main(int ac,char**v){
  string m=v[1];int esp=atoi(v[2]);int qi=v[3][0]-'A';n=atoi(v[4]);c2=atoi(v[5]);c3=atoi(v[6]);size_t MX=atof(v[7])*1e6;
  for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*p=m.c_str()+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=((p[1]=='R')^esp)?1:-1;Nx[i][j]=p[2]-'A';}
  long T0=getenv("T0")?atol(getenv("T0")):0;string L0,S0="0";
  {vector<char>t(1<<20,0);int p=1<<19,lo=p,hi=p,q=qi;for(long i=0;i<T0;i++){int s=t[p];if(Nx[q][s]<0){puts("alto real");return 0;}t[p]=W[q][s];p+=Mv[q][s];q=Nx[q][s];lo=min(lo,p);hi=max(hi,p);}
    if(T0){S0="";for(int i=lo;i<p;i++)if(!L0.empty()||t[i])L0+=char('0'+t[i]);for(int i=p;i<=hi;i++)S0+=char('0'+t[i]);while(S0.size()>1&&S0.back()=='0')S0.pop_back();qi=q;}}
  K0=S0.size();clase("");delta(0,0);{int c=0;for(char x:L0)c=delta(c,x-'0');int k=S0.size();rel(K0+18*c+qi,S0[0]-'0',k==1?0:1,0,-1,-1);for(int i=1;i<k;i++)rel(i,S0[i]-'0',i+1==k?0:i+1,0,-1,-1);}rel(0,0,0,0,-1,-1);int mal=-1;
  while(!Q.empty()){int i=Q.front();Q.pop_front();Tr t=tr[i];asg(max(t.p,t.q));
    if(t.g<0){eps[t.q].push_back(i);for(size_t z=0;z<sal[t.q].size();z++){int j=sal[t.q][z];rel(t.p,tr[j].g,tr[j].q,1,i,j);}continue;}
    if(t.p>=K0&&(t.p-K0)%18<6){int q=(t.p-K0)%18,c=(t.p-K0)/18,s=t.g;if(Nx[q][s]<0){mal=i;break;}
      if(Mv[q][s]>0){int c9=delta(c,W[q][s]);rel(K0+18*c9+Nx[q][s],-1,t.q,4,i,-1);}
      else{izqs[c].push_back(i);for(size_t z=0;z<pre[c].size();z++){auto [cc,b]=pre[c][z];empuja(i,cc,b);}}
    }else{sal[t.p].push_back(i);for(size_t z=0;z<eps[t.p].size();z++){int e=eps[t.p][z];rel(tr[e].p,t.g,t.q,1,e,i);}}
    if(tr.size()>MX){printf("n=%d c2=%d c3=%d esp=%d: limite, clases=%zu tr=%zu\n",n,c2,c3,esp,cw.size(),tr.size());return 0;}}
  if(mal<0){printf("CERRADO %s n=%d c2=%d c3=%d esp=%d clases=%zu tr=%zu\n",m.c_str(),n,c2,c3,esp,cw.size(),tr.size());
    if(ac>8){ofstream f(v[8]);f<<m<<"\n"<<esp<<" "<<v[3]<<" "<<T0<<"\n"<<cw.size()<<"\n";for(auto&x:D)f<<x[0]<<" "<<x[1]<<"\n";}return 0;}
  // reconstruir el camino abstracto
  vector<int> cam;{int q=tr[mal].q;unordered_map<int,int> por;deque<int> P{q};por[q]=-1;while(!P.empty()&&!por.count(0)){int x=P.front();P.pop_front();if(x<(int)sal.size())for(int i:sal[x])if(!por.count(tr[i].q)){por[tr[i].q]=i;P.push_back(tr[i].q);}
      if(P.empty()&&!por.count(0)){for(size_t i=0;i<tr.size();i++)if(tr[i].g>=0&&por.count(tr[i].p)&&!por.count(tr[i].q)){por[tr[i].q]=i;P.push_back(tr[i].q);}}}
    for(int x=0;x!=q;){cam.push_back(por[x]);x=tr[por[x]].p;}cam.push_back(mal);}
  string fin;for(size_t i=cam.size();i--;)fin+='0'+tr[cam[i]].g;
  vector<array<int,2>> cs;auto pon=[&]{cs.push_back({tr[cam.back()].p,tr[cam.back()].g});};pon();
  while(tr[cam.back()].raz&&cs.size()<30000000){Tr f=tr[cam.back()];cam.pop_back();if(f.raz==1){cam.push_back(f.b);cam.push_back(tr[f.a].a);}else{int y=cam.back();cam.pop_back();cam.push_back(tr[y].a);}pon();}
  reverse(cs.begin(),cs.end());
  {string p(S0.rbegin(),S0.rend());long mal2=0;for(size_t j=0;j<cs.size();j++){int q=(cs[j][0]-K0)%18,c=(cs[j][0]-K0)/18,s=cs[j][1];int top=p.empty()?0:p.back()-'0';if(top!=s)mal2++;if(j+1==cs.size())break;if(!p.empty())p.pop_back();
      int q2=(cs[j+1][0]-K0)%18,cc=(cs[j+1][0]-K0)/18,b=cs[j+1][1];if(q2!=Nx[q][s])mal2++;if(Mv[q][s]>0){if(D[c][W[q][s]]!=cc)mal2++;}else{if(D[cc][b]!=c)mal2++;p+=char('0'+W[q][s]);p+=char('0'+b);}}
    printf("comprobacion del camino: %ld errores\n",mal2);}
  printf("n=%d c2=%d c3=%d esp=%d: ALTO abstracto clases=%zu tr=%zu camino=%zu\n",n,c2,c3,esp,cw.size(),tr.size(),cs.size());
  if(getenv("VER")){string p(S0.rbegin(),S0.rend());long k=atol(getenv("VER"));for(size_t j=0;j<cs.size();j++){int q=(cs[j][0]-K0)%18,c=(cs[j][0]-K0)/18,s=cs[j][1];if((long)(cs.size()-j)<=k){string r(p.rbegin(),p.rend());printf("%7zu %*s %c %s\n",j,n+2,cw[c].c_str(),'A'+q,r.c_str());}
      if(j+1==cs.size())break;if(!p.empty())p.pop_back();if(Mv[q][s]<0){p+=char('0'+W[q][s]);p+=char('0'+cs[j+1][1]);}if(p.empty())p="0";}}
  if(getenv("DIAG")){ // sufijo mas largo del camino realizable con una cinta concreta
    long N=cs.size();auto prueba=[&](long j,string&L)->long{ // devuelve -1 si es realizable desde j; L = izquierda concreta en j (lejos->cerca)
      L="";string base;string st;// st pila conocida; base bits determinados (cerca->lejos)
      string w=cw[(cs[j][0]-K0)/18];st=w;bool bl=false;
      for(long i=j;i+1<N;i++){int q=(cs[i][0]-K0)%18,x=cs[i][1];
        if(Mv[q][x]>0)st+=char('0'+W[q][x]);
        else{char b='0'+cs[i+1][1];if(!st.empty()){if(st.back()!=b){reverse(base.begin(),base.end());L=base+w;return i;}st.pop_back();}else base+=b;}}
      reverse(base.begin(),base.end());L=base+w;(void)bl;return -1;};
    long lo=-1,hi=N-1;string L;while(hi-lo>1){long md=(lo+hi)/2;if(prueba(md,L)<0)hi=md;else lo=md;}
    prueba(hi,L);string p(S0.rbegin(),S0.rend());for(long j=0;j<hi;j++){int q=(cs[j][0]-K0)%18,s=cs[j][1];if(!p.empty())p.pop_back();if(Mv[q][s]<0){p+=char('0'+W[q][s]);p+=char('0'+cs[j+1][1]);}if(p.empty())p="0";}
    string r(p.rbegin(),p.rend());int q=(cs[hi][0]-K0)%18;string z;printf("REALIZABLE desde %ld de %ld: %s %c %s\n",hi,N,L.c_str(),'A'+q,r.c_str());
    // comprobacion concreta con blanco mas alla
    vector<char>t(1<<18,0);int o=1<<17;for(size_t i=0;i<L.size();i++)t[o-L.size()+i]=L[i]-'0';for(size_t i=0;i<r.size();i++)t[o+i]=r[i]-'0';int P=o;long k=0;for(;k<10000000;k++){int s=t[P];if(Nx[q][s]<0)break;t[P]=W[q][s];P+=Mv[q][s];q=Nx[q][s];}
    printf("  concreto: %s en %ld (quedaban %ld)\n",k<10000000?"se detiene":"no se detiene",k,N-1-hi);
    auto halt=[&](string L,int q,string r){vector<char>t(1<<17,0);int o=1<<16;for(size_t i=0;i<L.size();i++)t[o-L.size()+i]=L[i]-'0';for(size_t i=0;i<r.size();i++)t[o+i]=r[i]-'0';int P=o;for(long k=0;k<200000;k++){int s=t[P];if(Nx[q][s]<0)return true;t[P]=W[q][s];P+=Mv[q][s];q=Nx[q][s];if(P<3||P>(1<<17)-3)break;}return false;};
    // en cada tramo del camino hay una cinta concreta; busca el salto de "no alto" a "alto"
    vector<string> R(N);{string p(S0.rbegin(),S0.rend());for(long j=0;j<N;j++){R[j]=string(p.rbegin(),p.rend());if(j+1==N)break;int q=(cs[j][0]-K0)%18,s=cs[j][1];if(!p.empty())p.pop_back();if(Mv[q][s]<0){p+=char('0'+W[q][s]);p+=char('0'+cs[j+1][1]);}if(p.empty())p="0";}}
    auto est=[&](long j){string L;prueba(j,L);return halt(L,(cs[j][0]-K0)%18,R[j]);};
    long a=0,b=hi;while(b-a>1){long md=(a+b)/2;if(est(md))b=md;else a=md;}
    string La,Lb;prueba(a,La);prueba(b,Lb);printf("  salto en %ld:\n   %s %c %s (sigue)\n   %s %c %s (alto)\n",b,La.c_str(),'A'+(cs[a][0]-K0)%18,R[a].c_str(),Lb.c_str(),'A'+(cs[b][0]-K0)%18,R[b].c_str());
    if(getenv("FONDO")){int f=atoi(getenv("FONDO"));string ant;for(long j=0;j<N;j++){string r=R[j];if((int)r.size()>f+1)continue;/* cabeza cerca del fondo */ string L;prueba(j,L);printf("   %6ld %s %c %s\n",j,L.c_str(),'A'+(cs[j][0]-K0)%18,r.c_str());}}
    if(getenv("LOC")){int h=atoi(getenv("LOC"));unordered_set<u64> V;{ifstream f(getenv("LOCF"),ios::binary);u64 k;while(f.read((char*)&k,8))V.insert(k);}
      int nn=0;for(long j=0;j<N&&nn<3;j++){const string&w=cw[(cs[j][0]-K0)/18];const string&r=R[j];auto l=[&](int i){return i<(int)w.size()?w[w.size()-1-i]-'0':0;};auto rr=[&](int i){return i<(int)r.size()?r[i]-'0':0;};
        u64 k=(cs[j][0]-K0)%18;if(esp){for(int z=h;z>=0;z--)k=k*2+rr(z);for(int z=0;z<h;z++)k=k*2+l(z);}else{for(int z=h-1;z>=0;z--)k=k*2+l(z);for(int z=0;z<=h;z++)k=k*2+rr(z);}
        if(!V.count(k)){nn++;printf("  local no vista en %ld:\n",j);for(long t=max(0L,j-6);t<=j;t++){string L;prueba(t,L);printf("   %6ld [%s] %s %c %s\n",t,cw[(cs[t][0]-K0)/18].c_str(),L.c_str(),'A'+(cs[t][0]-K0)%18,R[t].c_str());}}}}
  }
}
