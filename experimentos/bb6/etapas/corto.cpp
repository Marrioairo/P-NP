// BFS exacta en (clase, estado, derecha) con |derecha| <= RM: camino abstracto mas corto a un alto.
// uso: corto MAQUINA ESPEJO ESTADO0 T0 n c2 c3 RM [n_ultimos]
#include <bits/stdc++.h>
using namespace std;
int W[6][2],Mv[6][2],Nx[6][2];int n,c2,c3;
static bool per(const string&w,int p,int l){int k=w.size();if(k<l)return false;for(int i=k-l;i+p<k;i++)if(w[i]!=w[i+p])return false;return true;}
string paso(string w,char b){if(w.empty()&&b=='0')return w;w+=b;if(c2&&per(w,2,c2+4)&&!per(w,1,2))w.resize(w.size()-4);if(c3&&per(w,3,c3+3)&&!per(w,1,3))w.resize(w.size()-3);if((int)w.size()>n)w=w.substr(w.size()-n);return w;}
vector<string> cw;unordered_map<string,int> ci;vector<array<int,2>> D;vector<vector<pair<int,int>>> pre;vector<vector<int>> esp_;
int cl(const string&w){auto r=ci.emplace(w,cw.size());if(r.second){cw.push_back(w);D.push_back({-1,-1});pre.emplace_back();esp_.emplace_back();}return r.first->second;}
struct N{int c,q;string R;int pa;};vector<N> v;unordered_set<string> vis;deque<int> Q;
void mete(int c,int q,string R,int pa){while(R.size()>1&&R.back()=='0')R.pop_back();if(R.empty())R="0";string k=to_string(c)+char('A'+q)+R;if(vis.insert(k).second){v.push_back({c,q,R,pa});Q.push_back(v.size()-1);}}
int delta(int c,int b){if(D[c][b]<0){int r=cl(paso(cw[c],'0'+b));D[c][b]=r;pre[r].push_back({c,b});for(int i:esp_[r]){N x=v[i];int s=x.R[0]-'0';mete(c,Nx[x.q][s],string(1,char('0'+b))+char('0'+W[x.q][s])+x.R.substr(1),i);}}return D[c][b];}
int main(int ac,char**a){string m=a[1];int esp=atoi(a[2]);long T0=atol(a[4]);n=atoi(a[5]);c2=atoi(a[6]);c3=atoi(a[7]);size_t RM=atoi(a[8]);int ul=ac>9?atoi(a[9]):60;
  for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*p=m.c_str()+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=((p[1]=='R')^esp)?1:-1;Nx[i][j]=p[2]-'A';}
  vector<char>t(1<<20,0);int p=1<<19,lo=p,hi=p,q=a[3][0]-'A';for(long i=0;i<T0;i++){int s=t[p];t[p]=W[q][s];p+=Mv[q][s];q=Nx[q][s];lo=min(lo,p);hi=max(hi,p);}
  string L,R;for(int i=lo;i<p;i++)if(!L.empty()||t[i])L+=char('0'+t[i]);for(int i=p;i<=hi;i++)R+=char('0'+t[i]);
  cl("");delta(0,0);int c=0;for(char x:L)c=delta(c,x-'0');mete(c,q,R,-1);long cort=0;
  while(!Q.empty()&&v.size()<30000000){int i=Q.front();Q.pop_front();N x=v[i];int s=x.R[0]-'0';if(Nx[x.q][s]<0){vector<int> P;for(int j=i;j>=0;j=v[j].pa)P.push_back(j);reverse(P.begin(),P.end());printf("ALTO camino=%zu estados=%zu clases=%zu\n",P.size(),v.size(),cw.size());
      for(size_t k=0;k<P.size();k++)if(P.size()-k<=(size_t)ul)printf("%5zu %*s %c %s\n",k,n+1,cw[v[P[k]].c].c_str(),'A'+v[P[k]].q,v[P[k]].R.c_str());return 0;}
    if(Mv[x.q][s]>0){int d=delta(x.c,W[x.q][s]);mete(d,Nx[x.q][s],x.R.substr(1),i);}
    else{if(x.R.size()>=RM){cort++;continue;}esp_[x.c].push_back(i);for(size_t z=0;z<pre[x.c].size();z++){auto [cc,b]=pre[x.c][z];mete(cc,Nx[x.q][s],string(1,char('0'+b))+char('0'+W[x.q][s])+x.R.substr(1),i);}}}
  printf("sin alto con |R|<=%zu: estados=%zu clases=%zu cortados=%ld cola=%zu\n",RM,v.size(),cw.size(),cort,Q.size());}
