// Alcanzabilidad abstracta de M: (estado, a celdas a la izquierda, b a la derecha incl. la de la cabeza).
// Celdas fuera de la ventana: libres a la izquierda; a la derecha cualquiera que no forme una ventana prohibida (F) en desplazamiento>=1.
// Exito si no se alcanza F leyendo 1 ni se viola F.  uso: absr a b ventanas_prohibidas...
#include <bits/stdc++.h>
using namespace std;
int W[6][2]={{1,0},{1,0},{0,0},{1,1},{0,0},{0,9}},Mv[6][2]={{1,-1},{-1,1},{1,-1},{-1,1},{-1,1},{-1,0}},Nx[6][2]={{1,4},{2,4},{0,3},{0,1},{2,5},{2,-1}};
int a,b; vector<string> F,FL;
bool okW(const vector<int>&r,int from,const vector<string>&F){ // ventanas prohibidas que empiezan en desplazamiento >= from y caben en r
 for(auto&f:F)for(int i=max(1,from);i+(int)f.size()<=(int)r.size();i++){bool m=true;for(size_t j=0;j<f.size();j++)if(r[i+j]!=f[j]-'0'){m=false;break;}if(m)return false;}return true;}
bool okR(const vector<int>&r,int from){return okW(r,from,F);} bool okL(const vector<int>&l,int from){return okW(l,from,FL);}
int main(int ac,char**av){a=atoi(av[1]);b=atoi(av[2]);int i=3;for(;i<ac&&string(av[i])!="L";i++)F.push_back(av[i]);for(i++;i<ac;i++)FL.push_back(av[i]);
 auto enc=[&](int q,const vector<int>&l,const vector<int>&r){long x=q;for(int v:l)x=x*2+v;for(int v:r)x=x*2+v;return x;};
 set<long> seen; deque<tuple<int,vector<int>,vector<int>>> Q; map<long,long> par;
 vector<int> l0(a,0),r0(b,0); Q.push_back({0,l0,r0}); seen.insert(enc(0,l0,r0));
 long viol=0,halt=0;
 while(!Q.empty()){auto [q,l,r]=Q.front();Q.pop_front();
  for(int ea=0;ea<2;ea++)for(int eb=0;eb<2;eb++){vector<int> L=l,R=r;L.push_back(ea);R.push_back(eb);
   if(!okR(R,max(1,b-6))||!okL(L,max(1,a-8)))continue; // la extension debe ser consistente
   int s=R[0]; if(Nx[q][s]<0){if(!halt++){printf("ALTO abstracto: %c l=",'A'+q);for(int v:l)printf("%d",v);printf(" r=");for(int v:R)printf("%d",v);puts("");}continue;}
   int w=W[q][s],n=Nx[q][s];vector<int> nl,nr;
   if(Mv[q][s]>0){vector<int> fl;fl.push_back(w);for(int i=0;i<=a;i++)fl.push_back(L[i]); if(!okL(fl,1)){if(!viol++){printf("VIOLA FL: %c l=",'A'+q);for(int v:L)printf("%d",v);printf(" r=");for(int v:R)printf("%d",v);puts("");}continue;} for(int i=0;i<a;i++)nl.push_back(fl[i]);for(int i=1;i<=b;i++)nr.push_back(R[i]);}
   else{for(int i=1;i<=a;i++)nl.push_back(L[i]);vector<int> full;full.push_back(L[0]);full.push_back(w);for(int i=1;i<=b;i++)full.push_back(R[i]);
        if(!okR(full,1)){if(!viol++){printf("VIOLA F: %c l=",'A'+q);for(int v:l)printf("%d",v);printf(" r=");for(int v:R)printf("%d",v);puts("");}continue;}
        for(int i=0;i<b;i++)nr.push_back(full[i]);}
   long e=enc(n,nl,nr); if(seen.insert(e).second)Q.push_back({n,nl,nr});}}
 printf("a=%d b=%d estados %zu altos %ld violaciones %ld\n",a,b,seen.size(),halt,viol);}
