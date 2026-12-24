// comprobacion aparte del cierre: mitades al azar sin 111 de N celdas; en cada llegada a la frontera la palabra pisada debe estar en L; y nadie se detiene
#include <bits/stdc++.h>
using namespace std;const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
int main(int c,char**v){int N=atoi(v[1]);long T=atol(v[2]);mt19937_64 g(atoi(v[3]));map<pair<int,int>,vector<array<int,3>>>A;{ifstream f(v[4]);int q,u,n;while(f>>q>>u>>n){auto&B=A[{q,u}];B.resize(n);for(auto&t:B)f>>t[0]>>t[1]>>t[2];}}
 long lleg=0,mal=0,alt=0,sal=0,uno=0,maxf=0;for(long k=0;k<T;k++){string t;int r=0,pr=1+g()%3;for(int i=0;i<N;i++){int b=(int)(g()%4)<pr;if(r==2)b=0;r=b?r+1:0;t+=char('0'+b);}string t0=t;for(int q0:{0,2,3,4}){t=t0;int p=0,q=q0,fr=0;while(p>=0&&p<N){if(p==fr){fr++;lleg++;int u=0;for(int i=p-1;i>=0&&i>p-3&&t0[i]=='1';i--)u++;
     if(!(p==0)){auto&B=A[{q,q==3?u:0}];int s=B.empty()?-1:0;for(int i=p-1;i>=0&&s>=0;i--)s=B[s][t[i]-'0'];if(s<0||!B[s][2])mal++;}}
    int x=t[p]-'0';const char*m=M+q*6+x*3;if(m[0]=='-'){alt++;break;}t[p]=m[0];p+=m[1]=='L'?1:-1;q=m[2]-'A';}
   maxf=max<long>(maxf,fr);if(p<0){sal++;if(t.find("111")!=string::npos)uno++;}}}
 printf("N=%d visitas %ld llegadas a la frontera %ld fuera de L %ld altos %ld salen %ld (con 111 al salir %ld) frontera max %ld\n",N,4*T,lleg,mal,alt,sal,uno,maxf);}
