// cintas de etapa al azar; mide el maximo k con extremo izquierdo de la cinta = 1^k (celdas mas a la izquierda no nulas) y altos
#include <bits/stdc++.h>
using namespace std;static const int L=60000;static unsigned char t[L];int W[6][2],Mv[6][2],Nx[6][2];
int main(int c,char**v){char*m=v[1];for(int i=0;i<6;i++)for(int j=0;j<2;j++){char*p=m+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=p[1]=='R'?1:-1;Nx[i][j]=p[2]-'A';}
 int A=v[2][0]-'A';int N=atoi(v[3]);long P=atol(v[4]);mt19937_64 g(atoi(v[5]));int nl=atoi(v[6]),np=atoi(v[7]),an=atoi(v[8]),k0=atoi(v[9]);
 auto rnd=[&](int n){return (int)(g()%n);};static const int LW[3][2]={{0,1},{1,1},{1,0}};map<int,long> H;long alt=0,cam=0;map<int,int> fin;
 for(int kk=0;kk<N;kk++){memset(t,0,L);int e=L/2,q=e-1;int n=1+rnd(nl);
  for(int i=0;i<n;i++){int w=rnd(an+1);if(i==n-1)w++;for(int j=0;j<w;j++){int u=rnd(3);t[q]=0;t[q-1]=LW[u][0];t[q-2]=LW[u][1];q-=3;}
    if(i<n-1){t[q]=0;t[q-1]=1;t[q-2]=0;t[q-3]=1;q-=4;}else{t[q]=0;for(int z=0;z<k0;z++)t[q-1-z]=1;}}
  int j=e+1;auto B=[&](int x){t[j++]=x;};int w=rnd(an+1);for(int i=0;i<w;i++){B(rnd(2));B(0);B(1);B(0);}
  n=1+rnd(np);for(int i=0;i<n;i++){B(1);B(1);w=rnd(an+1);for(int x=0;x<w;x++){B(0);B(rnd(2));B(0);B(1);}B(0);B(1);w=rnd(an+1);for(int x=0;x<w;x++){B(1);B(0);B(rnd(2));B(0);}if(i<n-1){B(1);B(0);}}
  int p=e,q0=A,lo=e-1;while(lo>0&&(t[lo-1]||t[lo-2]||t[lo-3]||t[lo-4]||t[lo-5]))lo--;long st=0;int mx=0,ult=k0;
  int izq=0;for(int i=0;i<e+1;i++)if(t[i]){izq=i;break;}
  for(;st<P;st++){int x=t[p];if(Nx[q0][x]<0){alt++;break;}t[p]=W[q0][x];
    if(p<=izq+6){ // recalcular extremo solo cuando la cabeza se aleja del borde
      }
    p+=Mv[q0][x];q0=Nx[q0][x];if(p<=izq)izq=p;if(p<8)break;
    if(p==izq+7&&Mv[0][0]){int i=izq-1;while(i<L&&!t[i])i++;int k=0;while(t[i+k])k++;if(k!=ult){cam++;ult=k;}mx=max(mx,k);}}
  H[mx]++;fin[ult]++;}
 printf("%s k0=%d altos=%ld/%d cambios=%ld  max k:",m,k0,alt,N,cam);for(auto&x:H)printf(" %d:%ld",x.first,x.second);puts("");}
