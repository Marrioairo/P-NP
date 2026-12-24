// Refinamiento dirigido por fantasmas. uso: dirig base.txt m SEG salida
#include <bits/stdc++.h>
using namespace std;const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";int W[6][2],R[6][2],X[6][2];double TL;double now(){return clock()/(double)CLOCKS_PER_SEC;}
typedef vector<array<int,2>> Dfa;Dfa d;vector<string>rep; // rep: borde->cabeza
int cls(const string&w){int s=0;for(char c:w)s=d[s][c-'0'];return s;} // w borde->cabeza
// ejecuta entrada en q sobre w (borde->cabeza, cabeza al final); devuelve estado de salida o 6 (sale) o 7 (alto) y la palabra
int corre(int q,string&w){int l=w.size(),p=0;while(p>=0&&p<l){char&ch=w[l-1-p];int x=ch-'0';if(X[q][x]<0)return 7;ch='0'+W[q][x];p+=R[q][x]?1:-1;q=X[q][x];}return p<0?q:6;}
vector<array<int,3>>XA[6];map<pair<int,int>,vector<array<int,3>>>LA;
bool acc(const vector<array<int,3>>&T,const string&w){int s=0;for(size_t i=w.size();i-->0;){s=T[s][w[i]-'0'];if(s<0)return false;}return T[s][2];}
struct Nd{int cl;bool acc;vector<int>e[2],eps;};vector<Nd>G;
bool ins(vector<int>&v,int x){auto p=lower_bound(v.begin(),v.end(),x);if(p!=v.end()&&*p==x)return false;v.insert(p,x);return true;}
int nn(int cl){G.push_back({cl,false,{},{}});return G.size()-1;}
int main(int c,char**v){int m=atoi(v[2]);TL=atof(v[3]);for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*a=M+q*6+x*3;W[q][x]=a[0]-'0';R[q][x]=a[1]=='R';X[q][x]=a[2]=='-'?-1:a[2]-'A';}
 {ifstream f("X.txt");int q,N;while(f>>q>>N){XA[q].resize(N);for(auto&t:XA[q])f>>t[0]>>t[1]>>t[2];}}{ifstream f("L.txt");int q,u,n;while(f>>q>>u>>n){auto&B=LA[{q,u}];B.resize(n);for(auto&t:B)f>>t[0]>>t[1]>>t[2];}}

 // nivel 0: pertenencia exacta de todos los sufijos a X y L (subconjuntos del reverso)
 {vector<vector<array<int,3>>*>au;for(int q:{0,1,4,5})au.push_back(&XA[q]);for(auto&k:LA)au.push_back(&k.second);typedef vector<char> V;map<V,int>id;vector<V>o;V z;for(auto*a:au)for(auto&s:*a)z.push_back(s[2]);id[z]=0;o.push_back(z);rep.push_back("");
  for(size_t i=0;i<o.size();i++){array<int,2>r;for(int b=0;b<2;b++){V n;size_t off=0;for(auto*a:au){for(auto&s:*a)n.push_back(s[b]>=0?o[i][off+s[b]]:0);off+=a->size();}auto g=id.insert({n,(int)o.size()});if(g.second){o.push_back(n);rep.push_back(rep[i]+char('0'+b));}r[b]=g.first->second;}d.push_back(r);}}
 Dfa d0=d;vector<string>rep0=rep;set<pair<int,int>>mk0;set<string>Ex{""};for(int j=1;j<=m;j++)for(int y=0;y<(1<<j);y++){string z;for(int i=0;i<j;i++)z+=char('0'+(y>>i&1));Ex.insert(z);}
 auto cls0=[&](const string&w){int s=0;for(char c:w)s=d0[s][c-'0'];return s;};
 auto val=[&](const string&z,int t)->long{if(!acc(XA[t],z))return -1;string u=z;int e=corre(t,u);long r=e;if(e<6&&mk0.count({t,cls0(z)}))r=10+cls0(u)*10L+e;return r;};
 auto constr=[&]()->bool{auto sig=[&](const string&w){vector<long>s{cls0(w)};for(auto&y:Ex){string z=w+y;for(int t:{0,1,4,5})s.push_back(val(z,t));}return s;};
  map<vector<long>,int>id;Dfa nd;vector<string>nr{""};id[sig("")]=0;for(size_t i=0;i<nr.size();i++){if(nr.size()>5000||now()>TL)return false;array<int,2>r;for(int b=0;b<2;b++){string w=nr[i]+char('0'+b);auto g=id.insert({sig(w),(int)nr.size()});if(g.second)nr.push_back(w);r[b]=g.first->second;}nd.push_back(r);}d=nd;rep=nr;return true;};
 // contraejemplo: palabra z con valor distinto al de su representante -> experimento
 auto contra=[&](const string&z)->bool{for(int t:{0,1,4,5}){long a=val(z,t),b=val(rep[cls(z)],t);if(a!=b){long pv=a;for(size_t i=1;i<=z.size();i++){string h=rep[cls(z.substr(0,i))]+z.substr(i);long x=val(h,t);if(x!=pv){string y=z.substr(i);if(Ex.insert(y).second)return true;}pv=x;}}}return false;};
 if(!constr()){puts("nivel 1 explota");return 0;}int nivel=1;long nce=0;
 for(int vuelta=0;;vuelta++){
  G.clear();struct Ky{int q,s,arg;map<int,map<int,int>>S;};vector<Ky>K;map<pair<int,int>,int>kid;bool ch=true;set<pair<int,int>>marca,camino;string razon;
  auto key=[&](int q,int s){auto f=kid.find({q,s});if(f!=kid.end())return f->second;ch=true;K.push_back({q,s,nn(s),{}});return kid[{q,s}]=(int)K.size()-1;};
  int FIN=nn(0);G[FIN].acc=true;map<pair<int,int>,map<int,int>>FL;
  for(auto&k:LA){auto&T=k.second;map<pair<int,int>,int>nd;vector<pair<int,int>>o;for(size_t s=0;s<T.size();s++)if(T[s][2]){pair<int,int>z{(int)s,0};int n=nn(0);nd[z]=n;G[n].eps.push_back(FIN);o.push_back(z);}
   for(size_t i=0;i<o.size();i++){auto[s,cl]=o[i];for(size_t r=0;r<T.size();r++)for(int b=0;b<2;b++)if(T[r][b]==s){pair<int,int>z{(int)r,d[cl][b]};if(!nd.count(z)){int n=nn(z.second);nd[z]=n;o.push_back(z);}ins(G[nd[z]].e[b],nd[{s,cl}]);}}
   for(auto&n:nd)if(n.first.first==0)FL[k.first][n.first.second]=n.second;}
  vector<int>mk;int tm=0;auto ab=[&](int Z){vector<int>o{Z};mk.resize(G.size()+1,0);tm++;mk[Z]=tm;set<pair<int,int>>h;for(size_t j=0;j<o.size();j++){for(int b=0;b<2;b++)for(int z:G[o[j]].e[b])h.insert({b,z});for(int z:G[o[j]].eps)if(mk[z]!=tm){mk[z]=tm;o.push_back(z);}}return h;};
  // celda con rastro; exits: (estado,w,Z)
  auto celda=[&](int q0,int y0,int Z0,function<bool(int,int,int)> legal,function<void(int,int,int)> out,const string&quien){map<array<int,3>,pair<array<int,3>,pair<int,int>>>pa;set<array<int,3>>vis;deque<array<int,3>>st{{q0,y0,Z0}};
   auto fantasma=[&](array<int,3>a,const char*r){vector<pair<int,int>>cs;auto b=a;while(pa.count(b)){cs.push_back(pa[b].second);b=pa[b].first;}for(auto&z:cs)camino.insert(z);for(auto&z:cs){auto&k=K[kid[z]];set<int>oc;for(auto&m:k.S)for(auto&n:m.second)oc.insert(n.first);if(oc.size()>1)marca.insert(z);}if(marca.empty())for(auto&z:cs)marca.insert(z);razon=string(r)+" "+quien+" llamadas "+to_string(cs.size());};
   while(st.size()){auto a=st.front();st.pop_front();if(!vis.insert(a).second)continue;int q=a[0],y=a[1],Z=a[2];if(X[q][y]<0){fantasma(a,"alto");return;}int t=X[q][y],w=W[q][y];
    if(!R[q][y]){if(!legal(t,w,Z)){fantasma(a,"salida");return;}out(t,w,Z);}
    else{int cz=G[Z].cl;if(!acc(XA[t],rep[cz])){fantasma(a,"argumento");return;}int k=key(t,cz);if(ins(G[K[k].arg].eps,Z))ch=true;for(auto&mm:K[k].S)for(auto&n:mm.second){array<int,3>z{mm.first,w,n.second};if(!vis.count(z)&&!pa.count(z)&&z!=array<int,3>{q0,y0,Z0})pa[z]={a,{t,cz}};st.push_back(z);}}}};
  int ro=0;while(ch&&razon.empty()&&now()<TL){ch=false;ro++;
   for(auto&k:FL){for(auto&n:k.second){int q=k.first.first,u=k.first.second;for(int x=0;x<2;x++){if(u==2&&x)continue;celda(q,x,n.second,[&](int e,int w,int Z){int cl=d[G[Z].cl][w];vector<pair<int,int>>ds;if(e!=3)ds={{e,0}};else if(q==0)ds={{3,x?-1:0}};else if(q==2)ds={{3,1},{3,2}};else if(q==3)ds={{3,u+1}};else ds={{3,-1}};for(auto&z:ds)if(z.second<0||!acc(LA[z],rep[cl]))return false;return true;},[&](int,int,int){},string("frontera ")+char('A'+q)+to_string(u)+" x="+to_string(x));if(razon.size())break;}if(razon.size())break;}if(razon.size())break;}
   for(size_t i=0;i<K.size()&&razon.empty()&&now()<TL;i++){string w=rep[K[i].s];int ex=corre(K[i].q,w);int q=K[i].q;auto h=ab(K[i].arg);for(auto&z:h){celda(q,z.first,z.second,[&](int e,int,int){return ex==6||e==ex;},[&](int t,int w,int Z){int cs=d[G[Z].cl][w];auto&mm=K[i].S[t];auto f=mm.find(cs);int S;if(f==mm.end()){S=nn(cs);K[i].S[t][cs]=S;ch=true;}else S=f->second;if(ins(G[S].e[w],Z))ch=true;},string("llamada ")+char('A'+q)+" clase "+to_string(K[i].s));if(razon.size())break;}}}
  if(razon.empty()){printf("vuelta %d clases %zu llaves %zu nodos %zu rondas %d t=%.1f %s\n",vuelta,d.size(),K.size(),G.size(),ro,now(),ch?"tiempo":"CERTIFICADO");if(!ch){ofstream o(v[4]);o<<d.size()<<"\n";for(auto&r:d)o<<r[0]<<" "<<r[1]<<" ";o<<"\n";}break;}
  if(vuelta<6||vuelta%10==0)printf("vuelta %d clases %zu ronda %d %s marcas %zu t=%.1f\n",vuelta,d.size(),ro,razon.c_str(),marca.size(),now());fflush(stdout);
  if(marca.empty()){puts("sin marcas");break;}if(now()>TL||d.size()>6000)break;
  // 1) muestreo de palabras de los argumentos de todas las llaves: ¿la clase las confunde?
  {bool ce=false;int add=0;double t0=now();for(size_t i=0;i<K.size()&&now()-t0<2&&add<40;i++){deque<pair<int,string>>Q{{K[i].arg,""}};set<int>v;int out=0;map<int,int>vis;while(Q.size()&&out<12){auto[a,s]=Q.front();Q.pop_front();if(++vis[a]>4)continue;if(G[a].acc){out++;string z(s.rbegin(),s.rend());if(contra(z)){ce=true;add++;nce++;}}if(s.size()>60)continue;for(int z:G[a].eps)Q.push_front({z,s});for(int b=0;b<2;b++)for(int z:G[a].e[b])Q.push_back({z,s+char('0'+b)});}}
   if(ce){if(!constr()){printf("explota en nivel %d con %zu experimentos\n",nivel,Ex.size());break;}continue;}}
  // 2) sin contraejemplos: nuevo nivel, exigir la clase de salida en las llamadas marcadas
  {printf("  nivel %d cerrado: clases %zu experimentos %zu; %s; marco %zu\n",nivel,d.size(),Ex.size(),razon.c_str(),marca.size());set<pair<int,int>>nm;for(size_t s=0;s<d.size();s++)for(int t:{0,1,4,5})if(mk0.count({t,cls0(rep[s])}))nm.insert({t,(int)s});for(auto&z:marca)nm.insert(z);d0=d;rep0=rep;mk0=nm;nivel++;size_t a=d.size();if(!constr()){printf("explota en nivel %d con %zu experimentos\n",nivel,Ex.size());break;}if(a==d.size()){puts("sin cambio");  if(nm.size()&&nivel>60)break;}}
 }
}
