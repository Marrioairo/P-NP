// Cierre exhaustivo en la frontera. L[q] (u = unos recien leidos, solo para D): automatas de L.txt, palabra frontera->borde.
// Para toda palabra W de L de largo exacto l<=n y simbolo nuevo x: el paso no se detiene y, si vuelve a la frontera, la palabra nueva esta en L.
// Consecuencia (calculada, no probada): ninguna mitad sin 111 de hasta n+1 celdas se detiene en una visita que entra en A, C, D o E.
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long U;const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
int W[6][2],R[6][2],X[6][2];map<pair<int,int>,vector<array<int,3>>>A;
long tot=0,fal=0,alto=0,sale=0,pmax=0;
bool acc(const vector<array<int,3>>&T,U w,int l){int s=0;for(int i=0;i<l;i++){s=T[s][w>>i&1];if(s<0)return false;}return T[s][2];}
void rec(int q,int u,const vector<array<int,3>>&T,int s,U w,int l,int n){if(T[s][2]&&l==n)for(int x=0;x<2;x++){if(u==2&&x)continue;tot++;U t=w<<1|x;int p=0,e=q;long c=0;while(p>=0&&p<=l){int y=t>>p&1;if(X[e][y]<0){alto++;return;}if(W[e][y]!=y)t^=1ULL<<p;p+=R[e][y]?1:-1;e=X[e][y];c++;}pmax=max(pmax,c);if(p>l){sale++;continue;}
   vector<pair<int,int>>ds;if(e!=3)ds={{e,0}};else if(q==0)ds={{3,x?-1:0}};else if(q==2)ds={{3,1},{3,2}};else if(q==3)ds={{3,u+1}};else ds={{3,-1}};
   for(auto&d:ds)if(d.second<0||!acc(A[d],t,l+1))fal++;}
 if(l<n)for(int b=0;b<2;b++)if(T[s][b]>=0)rec(q,u,T,T[s][b],w|(U)b<<l,l+1,n);}
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]);for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*m=M+q*6+x*3;W[q][x]=m[0]-'0';R[q][x]=m[1]=='R';X[q][x]=m[2]=='-'?-1:m[2]-'A';}
 {ifstream f("L.txt");int q,u,N;while(f>>q>>u>>N){auto&B=A[{q,u}];B.resize(N);for(auto&t:B)f>>t[0]>>t[1]>>t[2];}}
 for(int q:{0,2,4})if(!acc(A[{q,0}],0,0))puts("vacia no");
 for(int l=a;l<=b;l++)for(auto&k:A)rec(k.first.first,k.first.second,k.second,0,0,0,l);
 printf("largos %d-%d pares %ld altos %ld fuera de L %ld salen %ld pasos max %ld\n",a,b,tot,alto,fal,sale,pmax);
 for(auto&k:A)printf(" %c%d vacia=%d",65+k.first.first,k.first.second,(int)acc(k.second,0,0));puts("");}
