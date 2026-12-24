/* Motor en C para clasifica.py: corre la maquina celda por celda sobre una cinta compartida. Devuelve pasos dados. */
#include <stdint.h>
typedef struct{int64_t p;int32_t st;int32_t alto;int64_t lo,hi;}E;
static int W[6][2],Mv[6][2],Nx[6][2];
void tabla(const char*m){for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*p=m+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=p[1]=='R'?1:-1;Nx[i][j]=p[2]-'A';}}
#define PASO int x=t[p];if(Nx[q][x]<0){e->alto=1;break;}t[p]=W[q][x];p+=Mv[q][x];q=Nx[q][x];k++;if(p<e->lo)e->lo=p;if(p>e->hi)e->hi=p;
/* corre n pasos */
int64_t corre(uint8_t*t,E*e,int64_t n){int64_t p=e->p,k=0;int q=e->st;while(k<n){PASO}e->p=p;e->st=q;return k;}
/* hasta: despues de >=1 paso, estado A sobre un 0 en la celda c (c<0: en cualquier celda) */
int64_t hasta(uint8_t*t,E*e,int64_t c,int64_t n,int*ok){int64_t p=e->p,k=0;int q=e->st;*ok=0;while(k<n){PASO if(q==0&&t[p]==0&&(c<0||p==c)){*ok=1;break;}}e->p=p;e->st=q;return k;}
/* visitas: cuenta, por celda, las veces que la cabeza llega en estado C a 0 con 0?1 detras (celda de giro, criterio de run_to_visit) en n pasos */
int64_t visitas(uint8_t*t,E*e,int64_t n,int32_t*h){int64_t p=e->p,k=0;int q=e->st;while(k<n){PASO if(q==2&&t[p]==0&&t[p+1]==0&&t[p+3]==1)h[p]++;}e->p=p;e->st=q;return k;}
/* cruces: corre hasta (A,0) en c por la vez numero v, y anota cruces de las fronteras marcadas (f[p]=indice+1 si la frontera esta entre p-1 y p):
   reg[i] = 2*(indice*64+estado al llegar)+sentido(1 derecha); devuelve cuantos cruces, -1 si no llega */
int64_t cruces(uint8_t*t,E*e,int64_t c,int64_t v,int64_t n,const int32_t*f,int64_t*reg,int64_t mx){int64_t p=e->p,k=0,r=0;int q=e->st;while(k<n){int64_t a=p;PASO
   if(p>a){if(f[p]&&r<mx)reg[r++]=2*((int64_t)(f[p]-1)*64+q)+1;}else if(f[a]&&r<mx)reg[r++]=2*((int64_t)(f[a]-1)*64+q);
   if(q==0&&t[p]==0&&p==c&&--v==0){e->p=p;e->st=q;return r;}}
  e->p=p;e->st=q;return -1;}
/* onda: f marca nb fronteras (0 = izquierda del item 0, nb-1 = final de la cadena). Tras la primera pasada a la derecha por el
   final, sal[k] = estado del primer cruce hacia la izquierda de la frontera k (-1: ninguno; en nb-1, estado con que paso).
   Para si ese primer cruce es en E o C (gira: 1), si cruza la frontera 0 en otro estado (cruza todo: 2), HALT (3), limite (0). */
int64_t onda(uint8_t*t,E*e,const int32_t*f,int32_t nb,int64_t n,int32_t*sal,int32_t*res){int64_t p=e->p,k=0;int q=e->st,fin=0;*res=0;
  for(int i=0;i<nb;i++)sal[i]=-1;
  while(k<n){int64_t a=p;PASO
    if(p>a){if(!fin&&f[p]==nb){fin=1;sal[nb-1]=q;}}
    else if(fin&&f[a]&&f[a]<nb&&sal[f[a]-1]<0){sal[f[a]-1]=q;if(q==4||q==2){*res=1;break;}if(f[a]==1){*res=2;break;}}}
  if(e->alto)*res=3;
  e->p=p;e->st=q;return k;}
