// Cierre concreto de la abstraccion "ventana con fase": intercambia mitades izquierdas de la misma clase entre corridas y
// busca un alto. Si aparece, imprime el ultimo intercambio: las dos mitades izquierdas que la clase confunde.
// uso: cruce MAQUINA ESPEJO ESTADO0 n c2 c3 SEGUNDOS SEMILLA [cuantos]
#include <bits/stdc++.h>
#include <chrono>
using namespace std; typedef unsigned long long u64;
int W[6][2],Mv[6][2],Nx[6][2];int n,c2,c3;
static bool per(const string&w,int p,int l){int k=w.size();if(k<l)return false;for(int i=k-l;i+p<k;i++)if(w[i]!=w[i+p])return false;return true;}
string paso(string w,char b){if(w.empty()&&b=='0')return w;w+=b;if(c2&&per(w,2,c2+4)&&!per(w,1,2))w.resize(w.size()-4);if(c3&&per(w,3,c3+3)&&!per(w,1,3))w.resize(w.size()-3);if((int)w.size()>n)w=w.substr(w.size()-n);return w;}
vector<string> cw;unordered_map<string,int> ci;vector<array<int,2>> D;
int cl(const string&w){auto r=ci.emplace(w,cw.size());if(r.second){cw.push_back(w);D.push_back({-1,-1});}return r.first->second;}
int clase(const string&L){int c=0;for(char x:L){int b=x-'0';if(D[c][b]<0){int r=cl(paso(cw[c],x));D[c][b]=r;}c=D[c][b];}return c;}
struct Cfg{string L,R;int q;struct Sw{string v,L,R;int q;};vector<Sw> hs;}; // R[0] bajo la cabeza
const int CT=1<<20;static char t[CT];static unordered_set<u64> V;static int HH=0,ESP=0;
int corre(Cfg&c,long k,long&h){int o=CT/2;int a=o-c.L.size(),b=o+c.R.size();memcpy(t+a,c.L.data(),c.L.size());memcpy(t+o,c.R.data(),c.R.size());for(int i=a;i<b;i++)t[i]-='0';
  int lo=a,hi=b-1,p=o,q=c.q,r=0;long i=0;for(;i<k;i++){int s=t[p];if(HH){u64 k=q;if(ESP)for(int z=HH;z>=-HH;z--)k=k*2+t[p+z];else for(int z=-HH;z<=HH;z++)k=k*2+t[p+z];V.insert(k);}if(Nx[q][s]<0){r=1;break;}t[p]=W[q][s];p+=Mv[q][s];q=Nx[q][s];if(p<lo)lo=p;if(p>hi)hi=p;if(p<9||p>CT-9){r=2;break;}}
  h=i;Cfg d;d.q=q;int x=lo;while(x<p&&!t[x])x++;for(int i=x;i<p;i++)d.L+=char('0'+t[i]);int y=hi;while(y>p&&!t[y])y--;for(int i=p;i<=y;i++)d.R+=char('0'+t[i]);if(d.R.empty())d.R="0";memset(t+lo,0,hi-lo+1);d.hs.swap(c.hs);c=d;return r;}
int main(int ac,char**v){string m=v[1];int esp=ESP=atoi(v[2]);if(getenv("LOC"))HH=atoi(getenv("LOC"));n=atoi(v[4]);c2=atoi(v[5]);c3=atoi(v[6]);double T=atof(v[7]);mt19937_64 g(atoi(v[8]));int cu=ac>9?atoi(v[9]):3;
  for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*p=m.c_str()+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=((p[1]=='R')^esp)?1:-1;Nx[i][j]=p[2]-'A';}
  cl("");unordered_map<int,vector<string>> res;auto t0=chrono::steady_clock::now();long nc=0,ut=0;int al=0;const int RM=getenv("RM")?atoi(getenv("RM")):100000;const int PX=getenv("PX")?atoi(getenv("PX")):16;
  vector<Cfg> P(200);long TM=getenv("TMIN")?atol(getenv("TMIN")):300;vector<Cfg> I(400);for(auto&c:I){c={"","0",v[3][0]-'A'};long h;corre(c,TM+g()%(1<<(4+g()%12)),h);}for(auto&c:P)c=I[g()%400];
  while(chrono::duration<double>(chrono::steady_clock::now()-t0).count()<T){Cfg&c=P[g()%P.size()];if(g()%200==0||c.L.size()+c.R.size()>200||(int)c.R.size()>RM)c=I[g()%400];size_t cor=g()%3?g()%(c.L.size()+1):0;string cola=c.L.substr(c.L.size()-cor),pre=c.L.substr(0,c.L.size()-cor);int k=clase(pre);auto&r=res[k];
    if(r.size()<24)r.push_back(pre);else r[g()%24]=pre;
    string Lv=c.L;c.L=r[g()%r.size()]+cola;{size_t z=0;while(z<c.L.size()&&c.L[z]=='0')z++;c.L=c.L.substr(z);}nc++;if(c.L!=Lv){ut++;c.hs.push_back({Lv,c.L,c.R,c.q});}
    long h;long ps=1+(g()%(1<<(1+g()%PX)));int e=corre(c,ps,h);
    if(e||c.L.size()+c.R.size()>1500||c.hs.size()>3000){if(e==1){al++;
        // historia: el primer intercambio tras el cual la cinta se detiene (y antes no, en 2e5 pasos)
        auto pr=[&](const string&L,const Cfg::Sw&w){Cfg y{L,w.R,w.q,{}};long h2;return corre(y,200000,h2)==1;};
        if(al<=cu){long a=0;while(a<(long)c.hs.size()&&!pr(c.hs[a].L,c.hs[a]))a++;
          if(a<(long)c.hs.size()){auto&w=c.hs[a];int kk=clase(w.L);bool vv=pr(w.v,w);
            printf("ALTO: culpable el intercambio %ld de %zu (el previo %s)\n  %s %c %s\n  %s %c %s  se detiene\n   clase %s\n",a,c.hs.size(),vv?"TAMBIEN se detiene":"no se detiene",w.v.c_str(),'A'+w.q,w.R.c_str(),w.L.c_str(),'A'+w.q,w.R.c_str(),cw[kk].c_str());}}}
      c=I[g()%400];}
  }
  if(HH){FILE*f=fopen(getenv("LOCF"),"wb");for(u64 k:V)fwrite(&k,8,1,f);fclose(f);printf("locales %zu\n",V.size());}
  printf("esp=%d n=%d c2=%d c3=%d: intercambios=%ld utiles=%ld clases=%zu altos=%d\n",esp,n,c2,c3,nc,ut,res.size(),al);}
