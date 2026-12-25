// Que ventanas aparecen a la DERECHA de la cabeza (desplazamiento >=1) en M desde blanco (estado A).
// Muestreo cada K pasos de toda la cinta derecha; ademas cada paso para desplazamientos 1..4 por estado.
#include <stdio.h>
#include <stdlib.h>
#define N (1<<16)
static unsigned char t[N];
int W[6][2]={{1,0},{1,0},{0,0},{1,1},{0,0},{0,9}},Mv[6][2]={{1,-1},{-1,1},{1,-1},{-1,1},{-1,1},{-1,0}},Nx[6][2]={{1,4},{2,4},{0,3},{0,1},{2,5},{2,-1}};
static long cnt[9][256], near[6][5][16];
int main(int c,char**v){long T=atol(v[1]);int K=atoi(v[2]);int p=N/2,q=0,hi=p,lo=p;
 for(long k=0;k<T;k++){int s=t[p];
  for(int o=1;o<=4;o++){int w=t[p+o]|t[p+o+1]<<1|t[p+o+2]<<2|t[p+o+3]<<3;near[q][o][w]++;}
  if(k%K==0){for(int L=4;L<=8;L++)for(int i=p-1;i-L+1>=lo-1;i--){int w=0;for(int j=0;j<L;j++)w|=t[i-j]<<j;cnt[L][w]++;}}
  int n=Nx[q][s]; if(n<0){printf("ALTO %ld\n",k);break;} t[p]=W[q][s];p+=Mv[q][s];q=n; if(p>hi)hi=p;if(p<lo)lo=p;}
 for(int L=4;L<=8;L++){printf("largo %d, nunca vistas a la IZQUIERDA (muestreo, desde la cabeza hacia fuera):",L);int m=0;for(int w=0;w<(1<<L);w++)if(!cnt[L][w]){int ok=1;/* minima: sin subventana prohibida mas corta */for(int L2=4;L2<L&&ok;L2++)for(int a=0;a+L2<=L;a++)if(!cnt[L2][(w>>a)&((1<<L2)-1)])ok=0; if(!ok)continue; printf(" ");for(int j=0;j<L;j++)putchar('0'+((w>>j)&1));m++;}printf("  (%d minimas)\n",m);}
 const char*S="ABCDEF"; for(int q=0;q<6;q++)for(int o=1;o<=4;o++){printf("%c off%d nunca:",S[q],o);for(int w=0;w<16;w++)if(!near[q][o][w]){putchar(' ');for(int j=0;j<4;j++)putchar('0'+((w>>j)&1));}puts("");}}
