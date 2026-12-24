// Exhaustivo por capas, SIN L: maquina original, conjunto exacto de (estado, unos seguidos recien leidos, palabra pisada) al llegar a cada celda nueva.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
typedef unsigned long long U;static const char*T[6]={"1RB0LD","0LC0RE","1LA0RD","0RB0LF","1RC1LA","0RB---"};
int main(int c,char**v){int N=atoi(v[1]);bool libre=c>2;std::vector<U>L,M;for(U q:{2,1,4,3})L.push_back(q<<2);long alt=0,sal=0,evP=0,tot=0;
 // clave: palabra<<5 | q<<2 | racha ; celda i = bit i de la palabra
 for(int f=0;f<N;f++){M.clear();for(U k:L){int q0=k>>2&7,r=k&3;U w=k>>5;for(int x=0;x<2;x++){if(!libre&&x&&r==2)continue;tot++;U t=w|(U)x<<f;int p=f,q=q0;while(p>=0&&p<=f){int y=t>>p&1;if(q==0&&!y&&p>=2&&(t>>(p-1)&1)&&(t>>(p-2)&1))evP++;const char*m=T[q]+3*y;if(m[0]=='-'){alt++;goto sig;}t=(t&~(1ULL<<p))|(U)(m[0]-'0')<<p;p+=m[1]=='R'?1:-1;q=m[2]-'A';}
    if(p<0)sal++;else{int rr=x?(r<2?r+1:2):0;M.push_back(t<<5|(U)q<<2|rr);}sig:;}}
  std::sort(M.begin(),M.end());M.erase(std::unique(M.begin(),M.end()),M.end());L.swap(M);}
 printf("N=%d %s casos %ld configuraciones en la ultima capa %zu salen %ld ALTOS %ld eventos P %ld\n",N,libre?"CONTROL con 111":"sin 111",tot,L.size(),sal,alt,evP);}
