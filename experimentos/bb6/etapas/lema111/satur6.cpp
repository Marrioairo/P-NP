// satur2 + ejecucion exacta en linea de las primeras h celdas de cada llamada
#include <bits/stdc++.h>
using namespace std;const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
int W[6][2],R[6][2],X[6][2];vector<array<int,2>>d;int N;double TL;
struct Nd{int cl;bool acc;vector<int>e[2],eps;};vector<Nd>G;
bool ins(vector<int>&v,int x){auto p=lower_bound(v.begin(),v.end(),x);if(p!=v.end()&&*p==x)return false;v.insert(p,x);return true;}
int nn(int cl){G.push_back({cl,false,{},{}});return G.size()-1;}
map<pair<int,int>,int>PN;int P(int y,int Z){auto f=PN.find({y,Z});if(f!=PN.end())return f->second;int n=nn(d[G[Z].cl][y]);G[n].e[y].push_back(Z);return PN[{y,Z}]=n;}
struct Ky{array<int,4>k;int arg;map<int,map<int,int>>S;};vector<Ky>K;map<array<int,4>,int>kid;bool ch,alto;
int key(int tp,int q,int u,int s){array<int,4>a{tp,q,u,s};auto f=kid.find(a);if(f!=kid.end())return f->second;ch=true;K.push_back({a,nn(s),{}});return kid[a]=(int)K.size()-1;}
double now(){return clock()/(double)CLOCKS_PER_SEC;}
typedef set<pair<int,int>> Res;
vector<int>mk;int tm_=0;
set<pair<int,int>> ab(int Z){vector<int>o{Z};mk.resize(G.size()+1,0);tm_++;mk[Z]=tm_;set<pair<int,int>>h;for(size_t j=0;j<o.size();j++){for(int b=0;b<2;b++)for(int z:G[o[j]].e[b])h.insert({b,z});for(int z:G[o[j]].eps)if(mk[z]!=tm_){mk[z]=tm_;o.push_back(z);}}return h;}
map<array<int,3>,Res>memo; // por llave procesada
Res entra(int q,int Z,int h);
void celda(int q0,int y0,int Z0,int h,Res&out){ // salida a la izquierda: (estado, nodo y'.Z)
 set<array<int,3>>vis;vector<array<int,3>>st{{q0,y0,Z0}};while(st.size()&&!alto){auto a=st.back();st.pop_back();if(!vis.insert(a).second)continue;int q=a[0],y=a[1],Z=a[2];if(X[q][y]<0){alto=true;return;}
  int t=X[q][y],w=W[q][y];if(!R[q][y])out.insert({t,P(w,Z)});else for(auto&r:entra(t,Z,h))st.push_back({r.first,w,r.second});}}
Res entra(int q,int Z,int h){if(h==0){int k=key(0,q,0,G[Z].cl);if(ins(G[K[k].arg].eps,Z))ch=true;Res o;for(auto&m:K[k].S)for(auto&n:m.second)o.insert({m.first,n.second});return o;}
 auto f=memo.find({q,Z,h});if(f!=memo.end())return f->second;Res o;for(auto&z:ab(Z)){celda(q,z.first,z.second,h-1,o);if(alto)break;}return memo[{q,Z,h}]=o;}

int main(int c,char**v){int H=atoi(v[2]);TL=atof(v[3]);int CTX=atoi(v[4]);for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*a=M+q*6+x*3;W[q][x]=a[0]-'0';R[q][x]=a[1]=='R';X[q][x]=a[2]=='-'?-1:a[2]-'A';}
 vector<array<int,2>>d1,d2;auto lee=[&](const char*f,vector<array<int,2>>&e){ifstream g(f);int n;g>>n;e.resize(n+1);for(int i=0;i<n;i++){g>>e[i][0]>>e[i][1];for(int b=0;b<2;b++)if(e[i][b]<0)e[i][b]=n;}e[n]={n,n};};lee(v[1],d1);lee("dd.txt",d2);
 {map<pair<int,int>,int>id;vector<pair<int,int>>o{{0,0}};id[{0,0}]=0;for(size_t i=0;i<o.size();i++){array<int,2>r;for(int b=0;b<2;b++){pair<int,int>z{d1[o[i].first][b],d2[o[i].second][b]};auto g=id.insert({z,(int)o.size()});if(g.second)o.push_back(z);r[b]=g.first->second;}d.push_back(r);}N=-1;auto g=id.find({(int)d1.size()-1,(int)d2.size()-1});if(g!=id.end())N=g->second;}
 map<pair<int,int>,vector<array<int,3>>>A;{ifstream f("L.txt");int q,u,n;while(f>>q>>u>>n){auto&B=A[{q,u}];B.resize(n);for(auto&t:B)f>>t[0]>>t[1]>>t[2];}}
 int FIN=nn(0);G[FIN].acc=true;map<pair<int,int>,map<int,int>>FL; // (q,u) -> clase -> nodo con las palabras de L de esa clase
 map<pair<int,int>,set<int>>okc;
 for(auto&k:A){auto&T=k.second;map<pair<int,int>,int>nd;vector<pair<int,int>>o;for(size_t s=0;s<T.size();s++)if(T[s][2]){nd[{(int)s,0}]=nn(0);G[nd[{(int)s,0}]].eps.push_back(FIN);o.push_back({(int)s,0});}
   for(size_t i=0;i<o.size();i++){auto[s,cl]=o[i];for(size_t r=0;r<T.size();r++)for(int b=0;b<2;b++)if(T[r][b]==s){pair<int,int>z{(int)r,d[cl][b]};if(!nd.count(z)){nd[z]=nn(z.second);o.push_back(z);}ins(G[nd[z]].e[b],nd[{s,cl}]);}}
   for(auto&n:nd)if(n.first.first==0){FL[k.first][n.first.second]=n.second;okc[k.first].insert(n.first.second);}}
 auto okL=[&](pair<int,int>k,int cl){return okc[k].count(cl)>0;}; // la clase determina la pertenencia a L (dd)
 int ro=0,fuera=0;ch=true;string don;int NF=0;
 while(ch&&!alto&&!fuera&&now()<TL){ch=false;ro++;NF=0;
  for(auto&k:FL)for(auto&n:k.second){memo.clear();for(int x=0;x<2;x++){if(k.first.second==2&&x)continue;NF++;Res o;celda(k.first.first,x,n.second,H,o);if(alto){don="frontera";break;}
     for(auto&r:o){int q=k.first.first,e=r.first,cl=G[r.second].cl;vector<pair<int,int>>ds;if(e!=3)ds={{e,0}};else if(q==0)ds={{3,x?-1:0}};else if(q==2)ds={{3,1},{3,2}};else if(q==3)ds={{3,k.first.second+1}};else ds={{3,-1}};for(auto&z:ds)if(z.second<0||!okL(z,cl)){fuera++;don=string("fuera de L desde ")+char('A'+q)+to_string(k.first.second)+" x="+to_string(x)+" a "+char('A'+e);}}}if(alto)break;}
  for(size_t i=0;i<K.size()&&!alto&&now()<TL;i++){memo.clear();auto k=K[i].k;int ar=K[i].arg;Res o;for(auto&z:ab(ar))celda(k[1],z.first,z.second,H,o);for(auto&r:o){int cs=G[r.second].cl;auto&mm=K[i].S[r.first];auto f=mm.find(cs);int S;if(f==mm.end()){S=nn(cs);K[i].S[r.first][cs]=S;ch=true;}else S=f->second;if(ins(G[S].eps,r.second))ch=true;}
   if(alto)don="llamada "+string(1,'A'+k[1])+" clase "+to_string(k[3])+(k[3]==N?" (sumidero)":"");}}
 size_t E=0;int su=0;for(auto&g:G)E+=g.e[0].size()+g.e[1].size()+g.eps.size();for(auto&k:K)su+=k.k[3]==N;
 printf("%s h=%d clases %zu rondas %d llaves %zu (sumidero %d) nodos %zu aristas %zu t=%.1f %s\n",v[1],H,d.size(),ro,K.size(),su,G.size(),E,now(),alto?("ALTO posible en "+don).c_str():fuera?don.c_str():ch?"tiempo":"CERTIFICADO: L es cerrado, ninguna visita se detiene");}
