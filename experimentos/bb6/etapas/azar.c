/* Cintas al azar con la forma de etapa: cuantas se detienen?
   uso: azar MAQUINA ESTADO_A N PASOS SEMILLA NIZQ NPARES ANCHO [ver]  (la maquina ya orientada como la familia) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define L 40000
static unsigned char t[L]; static int W[6][2],Mv[6][2],Nx[6][2];
static uint64_t s; static uint32_t rnd(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return (uint32_t)((s>>11)%n);}
int main(int c,char**v){
  char*m=v[1];for(int i=0;i<6;i++)for(int j=0;j<2;j++){char*p=m+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=p[1]=='R'?1:-1;Nx[i][j]=p[2]-'A';}
  int A=v[2][0]-'A';int N=atoi(v[3]);long P=atol(v[4]);s=atoll(v[5])*0x9E3779B97F4A7C15ull+77;for(int i=0;i<20;i++)rnd(2);
  int nl=atoi(v[6]),np=atoi(v[7]),an=atoi(v[8]);int ver=c>9;
  int alt=0;long minp=1L<<60;
  static const int LW[3][2]={{0,1},{1,1},{1,0}};
  for(int k=0;k<N;k++){
    memset(t,0,L);int e=L/2;char d[4000];int dn=0;
    int q=e-1;int n=1+rnd(nl);
    for(int i=0;i<n;i++){int w=rnd(an+1);if(i==n-1)w++;for(int j=0;j<w;j++){int u=rnd(3);t[q]=0;t[q-1]=LW[u][0];t[q-2]=LW[u][1];q-=3;dn+=sprintf(d+dn,"%d",u);}
      if(i<n-1){t[q]=0;t[q-1]=1;t[q-2]=0;t[q-3]=1;q-=4;dn+=sprintf(d+dn,"/");}else{t[q]=0;t[q-1]=1;dn+=sprintf(d+dn,"T  ");}}
    int j=e+1;int w=rnd(an+1);
    #define B(x) {t[j++]=x;}
    for(int i=0;i<w;i++){int b=rnd(2);B(b)B(0)B(1)B(0)dn+=sprintf(d+dn,"%d",b);}
    n=1+rnd(np);
    for(int i=0;i<n;i++){B(1)B(1)dn+=sprintf(d+dn," Q");w=rnd(an+1);for(int x=0;x<w;x++){int b=rnd(2);B(0)B(b)B(0)B(1)dn+=sprintf(d+dn,"%d",b);}
      B(0)B(1)dn+=sprintf(d+dn," P");w=rnd(an+1);for(int x=0;x<w;x++){int b=rnd(2);B(1)B(0)B(b)B(0)dn+=sprintf(d+dn,"%d",b);}
      if(i<n-1){B(1)B(0)}}
    int p=e,q0=A;long st=0;
    for(;st<P;st++){int x=t[p];if(Nx[q0][x]<0)break;t[p]=W[q0][x];p+=Mv[q0][x];q0=Nx[q0][x];if(p<5||p>L-5){printf("borde\n");break;}}
    if(st<P&&Nx[q0][t[p]]<0){alt++;if(st<minp)minp=st;if(ver&&alt<=40)printf("  alto en %ld: %s\n",st,d);}
  }
  printf("%s altos %d de %d (min paso %ld)\n",m,alt,N,alt?minp:0L);}
