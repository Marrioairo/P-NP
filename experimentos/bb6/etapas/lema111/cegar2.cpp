// refinamiento guiado: saturacion (pre*) con costos minimos; el testigo es el camino falso mas corto; se parte la clase que lo confunde.
// uso: cegar2 entrada salida MAXN SEG
#include <bits/stdc++.h>
using namespace std;
const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";int W[6][2],Lm[6][2],X[6][2];
vector<array<int,2>>d;
struct T{int p,x,t;};struct Rz{char k;int a,b;}; // k: 0 alto/fuera,1 izquierda,2 derecha(a,b transiciones; b=-1 si TOP)
int main(int c,char**v){double Tm=atof(v[4]);size_t MX=atoi(v[3]);
 for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*a=M+q*6+x*3;W[q][x]=a[0]-'0';Lm[q][x]=a[1]=='L';X[q][x]=a[2]=='-'?-1:a[2]-'A';}
 {ifstream in(v[1]);int n;in>>n;d.resize(n);for(auto&x:d)in>>x[0]>>x[1];}
 auto now=[]{return clock()/(double)CLOCKS_PER_SEC;};int it=0;string fin="limite";
 while(d.size()<MX&&now()<Tm){it++;int n=d.size(),S=6*n,TOP=S;
  vector<T>tr;vector<double>co;vector<Rz>rz;unordered_map<long,int>id;vector<char>done;
  priority_queue<pair<double,int>,vector<pair<double,int>>,greater<>>pq;
  auto add=[&](int p,int x,int t,double k,Rz r){long key=((long)p*2+x)*(S+1)+t;auto f=id.find(key);if(f==id.end()){int i=tr.size();id[key]=i;tr.push_back({p,x,t});co.push_back(k);rz.push_back(r);done.push_back(0);pq.push({k,i});}
    else if(!done[f->second]&&k<co[f->second]){co[f->second]=k;rz[f->second]=r;pq.push({k,f->second});}};
  for(int s=0;s<n;s++)for(int q=0;q<6;q++)for(int x=0;x<2;x++){if(X[q][x]<0)add(s*6+q,x,TOP,1,{0,0,0});else if(Lm[q][x]){int z=d[s][W[q][x]];if(z<0)add(s*6+q,x,TOP,1,{0,0,0});else add(s*6+q,x,z*6+X[q][x],1,{1,0,0});}}
  vector<vector<int>>in(S+1);vector<array<vector<int>,2>>out(S+1);
  while(!pq.empty()){auto[k,i]=pq.top();pq.pop();if(done[i])continue;done[i]=1;T a=tr[i];in[a.t].push_back(i);out[a.p][a.x].push_back(i);
   auto comb=[&](int i1,int i2){T a=tr[i1];int s=a.p/6,Q=a.p%6,z=d[s][a.x];if(z<0)return;for(int q=0;q<6;q++)for(int x=0;x<2;x++)if(X[q][x]==Q&&!Lm[q][x]){
       if(i2<0)add(z*6+q,x,TOP,1+co[i1],{2,i1,-1});else if(W[q][x]==tr[i2].x)add(z*6+q,x,tr[i2].t,1+co[i1]+co[i2],{2,i1,i2});}};
   if(a.t==TOP)comb(i,-1);else for(int y=0;y<2;y++)for(size_t j=0;j<out[a.t][y].size();j++)comb(i,out[a.t][y][j]);
   for(size_t j=0;j<in[a.p].size();j++)if(in[a.p][j]!=i)comb(in[a.p][j],i);
  }
  // camino minimo desde (0,q0) leyendo sin 111
  vector<double>D(3*(S+1),1e300);vector<pair<int,int>>pa(3*(S+1),{-1,-1});priority_queue<pair<double,int>,vector<pair<double,int>>,greater<>>q2;for(int q:{0,2,3,4}){D[3*q]=0;q2.push({0,3*q});}
  int bad=-1;while(!q2.empty()){auto[k,u]=q2.top();q2.pop();if(k>D[u])continue;int p=u/3,r=u%3;if(p==TOP){bad=u;break;}for(int b=0;b<2;b++){if(b&&r==2)continue;for(int i:out[p][b]){int w=3*tr[i].t+(b?r+1:0);if(k+co[i]<D[w]){D[w]=k+co[i];pa[w]={u,i};q2.push({D[w],w});}}}}
  if(bad<0){fin="CERTIFICADO";break;}
  vector<int>pila;for(int u=bad;pa[u].first>=0;u=pa[u].first)pila.push_back(pa[u].second); // tope = primero
  // reproducir con la palabra real; en cada retroceso comparar
  vector<int>pal{0},le;bool ok=false;long pasos=0;
  while(!pila.empty()){int i=pila.back();pila.pop_back();pasos++;Rz r=rz[i];int s=tr[i].p/6,q=tr[i].p%6,x=tr[i].x;if(r.k==0)break;
   if(r.k==1){int y=W[q][x];le.push_back(y);pal.push_back(d[pal.back()][y]);}
   else{int sp=pal[pal.size()-2],l=le.back(),us=tr[r.a].p/6,ub=tr[r.a].x;
     if(us!=sp||ub!=l){d.push_back(d[s]);d[sp][l]=d.size()-1;ok=true;break;}
     le.pop_back();pal.pop_back();if(r.b>=0)pila.push_back(r.b);pila.push_back(r.a);}}
  if(it%25==1||!ok){printf("it %d estados %zu costo %.0f transiciones %zu t=%.1f\n",it,d.size(),D[bad],tr.size(),now());fflush(stdout);}
  if(!ok){fin="camino sin confusion (real o fuera del lenguaje)";break;}
 }
 printf("%s it %d estados %zu\n",fin.c_str(),it,d.size());ofstream o(v[2]);o<<d.size()<<"\n";for(auto&x:d)o<<x[0]<<" "<<x[1]<<" ";o<<"\n";}
