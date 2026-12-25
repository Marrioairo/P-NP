/* Orden 3. Corrida real de M = 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC--- desde blanco (estado B, como real.c del CHAT A).
   Evento: la cabeza se mueve a la izquierda y queda sobre una racha de >=3 unos (celdas p, p-1, p-2 en 1).
   Para cada evento: paso, estado, posicion (respecto al inicio y a los bordes visitados), ventana de cinta,
   y que transicion escribio cada uno de esos tres unos y en que paso (ultima escritura de cada celda). */
#include <stdio.h>
#include <stdlib.h>
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
#define N 4000000L
static unsigned char t[N];static long wst[N];static unsigned char wq[N],wx[N];
int main(int c,char**v){long T=atol(v[1]);int W[6][2],D[6][2],X[6][2];
 for(int q=0;q<6;q++)for(int x=0;x<2;x++){const char*a=M+q*6+x*3;W[q][x]=a[0]-'0';D[q][x]=a[1]=='R'?1:-1;X[q][x]=a[2]=='-'?-1:a[2]-'A';}
 long o=N/2,p=o,lo=p,hi=p,k,ev=0,P0=0,vivo=0;int q=1,rem=0;
 for(k=0;k<T;k++){int x=t[p];if(rem){printf(" %c%d@%ld",'A'+q,x,p-o);if(!--rem)putchar('\n');}
  if(vivo&&!(t[P0]&&t[P0-1]&&t[P0-2])){printf("  la racha en celdas %ld..%ld se rompe en el paso %ld (%ld pasos despues)\n",P0-2-o,P0-o,k,k-vivo);vivo=0;}if(X[q][x]<0){printf("ALTO %ld\n",k);break;}int d=D[q][x];
  t[p]=W[q][x];wst[p]=k;wq[p]=q;wx[p]=x;p+=d;q=X[q][x];if(p<lo)lo=p;if(p>hi)hi=p;
  if(d<0&&t[p]&&t[p-1]&&t[p-2]){int r=3;while(r<11&&t[p-r])r++;ev++;
   printf("evento %ld: paso %ld, estado %c, racha %d, celda %ld (borde izq %ld, der %ld; a %ld del borde izq)\n",ev,k,'A'+q,r,p-o,lo-o,hi-o,p-lo);
   printf("  cinta p-30..p+12: ");for(long i=p-30;i<=p+12;i++){if(i==p)putchar('[');putchar('0'+t[i]);if(i==p)putchar(']');}putchar('\n');
   for(int i=0;i<3;i++){long y=p-i;printf("  celda p-%d escrita en paso %ld por %c%d (hace %ld pasos)\n",i,wst[y],'A'+wq[y],wx[y],k-wst[y]);}
   printf("  siguientes pasos (estado+lectura@celda):");rem=12;P0=p;vivo=k;fflush(stdout);}
  if(p<5||p>N-5){puts("borde");return 1;}}
 printf("fin: pasos %ld, eventos %ld, celdas %ld a %ld\n",k,ev,lo-o,hi-o);}
