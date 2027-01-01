#include <stdio.h>
#include <stdlib.h>
/* Corrida real de M desde blanco, estado B. Racha de unos pegada a la izquierda de la cabeza al entrar moviendose a la izquierda:
   r = unos en p, p-1, ... con la cabeza en p. */
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
static unsigned char t[400000000];
int main(int c,char**v){long N=atol(v[1]);int W[6][2],D[6][2],X[6][2];for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*a=M+q*6+x*3;W[q][x]=a[0]-'0';D[q][x]=a[1]=='R'?1:-1;X[q][x]=a[2]=='-'?-1:a[2]-'A';}
 long p=200000000,k,cn[12]={0},ul[12]={0},pr[12]={0};int q=1;long lo=p,hi=p,big=1000000,cnb[12]={0};
 for(k=0;k<N;k++){int x=t[p];if(X[q][x]<0){printf("ALTO %ld\n",k);break;}int d=D[q][x];t[p]=W[q][x];p+=d;q=X[q][x];if(p<lo)lo=p;if(p>hi)hi=p;
  if(d<0&&t[p]&&t[p-1]){int r=2;while(r<11&&t[p-r])r++;if(!cn[r])pr[r]=k;cn[r]++;ul[r]=k;if(k>big)cnb[r]++;}}
 printf("pasos %ld, celdas %ld a %ld\n",k,lo-200000000,hi-200000000);for(int r=2;r<12;r++)if(cn[r])printf("racha %d: %ld veces, primera %ld, ultima %ld, despues de 1e6: %ld\n",r,cn[r],pr[r],ul[r],cnb[r]);}
