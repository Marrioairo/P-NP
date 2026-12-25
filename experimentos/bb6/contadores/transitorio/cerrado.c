// Clase L (cinta justo antes de un desborde):  10 (1000|1010|110)*  1  motor  (010|110|100|1010)*  1 , cabeza en C sobre la 1a celda del motor.
// Desde cada cinta de L: corre hasta pasar el 2o desborde con la cinta asentada en medio, y comprueba si la ULTIMA lectura en el motor
// antes de ese desborde esta otra vez en L.  Cuenta altos, fuera de L, y el cambio (4-celdas, 3-celdas) de toda la cinta.
// uso: cerrado FILASMAX PALABRASMAX SEMILLA CASOS MAXPASOS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "azar.c"
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,0}},M[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},N[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};
#define SZ 60000
#define O 30000
static unsigned char t[SZ],u[SZ],z0[SZ];
static int der(int i,int hi,int*r3,int*r4){*r3=*r4=0;while(i<=hi){int x=t[i],y=t[i+1],z=t[i+2];if(x&&!y&&z&&!t[i+3]&&i+4<=hi+1){i+=4;++*r4;continue;}if(i+3<=hi+1&&((!x&&y&&!z)||(x&&y&&!z)||(x&&!y&&!z))){i+=3;++*r3;continue;}break;}return i==hi&&t[i];}
static int izq(int lo,int e,int*d,int*b){*d=*b=0;while(e-lo+1>2){if(t[e])return 0;if(t[e-1]){if(t[e-2]){e-=3;++*b;}else if(e-lo+1>=4&&t[e-3]){e-=4;++*d;}else return 0;}else if(e-lo+1>=4&&!t[e-2]&&t[e-3]){e-=4;++*d;}else return 0;}return e-lo+1==2&&t[lo]&&!t[lo+1];}
static int mot(int p){return !t[p+2]&&t[p-1];}
static int enL(int p,int lo,int hi,int*d,int*b,int*r3,int*r4){while(lo<hi&&!t[lo])lo++;while(hi>lo&&!t[hi])hi--;return mot(p)&&der(p+3,hi,r3,r4)&&izq(lo,p-2,d,b);}
int main(int c,char**v){int fm=atoi(v[1]),nm=atoi(v[2]);S=atol(v[3])*0x9E3779B97F4A7C15ull+99;for(int i=0;i<30;i++)R(2);long NC=atol(v[4]),MX=atol(v[5]);
 static const char*EW[4]={"010","110","000","100"},*RW[4]={"010","110","100","1010"},*FW[3]={"1000","1010","110"};long h=0,ok=0,nl=0,ni=0,lar=0;static long tab[40][60];int al=O,ah=O;
 for(long q0=0;q0<NC;q0++){char F[100],ws[100];int l=R(fm+1),n=R(nm+1),run=0;for(int i=0;i<l;i++){int d=R(3);if(d==2&&run==2)d=R(2);run=d==2?run+1:0;F[i]="01T"[d];}F[l]=0;int ses=R(5);for(int i=0;i<n;i++)ws[i]="012X"[(ses<4&&R(3))?ses:R(4)];ws[n]=0;int ph=R(4);
  memset(t+al-8,0,ah-al+24);int p=O;
  #define PON(s) for(const char*z=s;*z;z++)t[p++]=*z-'0';
  PON("10")for(int i=0;i<l;i++)PON(FW[F[i]=='T'?2:F[i]-'0'])PON("1")int e0=p;PON(EW[ph])for(int i=0;i<n;i++)PON(RW[ws[i]=='X'?3:ws[i]-'0'])PON("1")
  int hi=p-1,lo=O,q=2;p=e0;al=lo;ah=hi;long s=0;int hal=0,cor=0;
  // el primer desborde: ultima celda fuera; la 1a lectura de referencia es la de justo antes
  int D0=0,T0=0,vis=0,listo=0;long snap=-1;
  // dos vueltas: cada una busca la ultima lectura de L antes de un desborde
  int B=-1;long ul=-1;static unsigned char g[SZ];int gl=0,gh=0;
  int d,b,a3,a4;int dv=0;
  // guarda la cinta en cada lectura valida (barato: cintas cortas)
  for(;s<MX;s++){int x=t[p];if(q==5&&x){hal=1;break;}
   if(q==2&&mot(p)){if(enL(p,al,ah,&d,&b,&a3,&a4)){ul=s;if(dv==0){D0=d+a4;T0=b+a3;}else{D0=D0;gl=d+a4;gh=b+a3;}vis=1;}}
   t[p]=W[q][x];p+=M[q][x];q=N[q][x];if(p>ah)ah=p;if(p<al){int nuevo=dv==0||s-ul<0;al=p;
     if(dv==0){dv=1;ul=-1;snap=s;}else if(p<=lo-3){ /* 2o desborde: pasa el extremo nuevo (lo-2) */ dv=2;break;} (void)nuevo;}}
  if(hal){h++;if(h<=5)printf("ALTO fila %s motor %s derecho %s paso %ld\n",F,EW[ph],ws,s);}
  else if(dv<2){lar++;}
  else if(ul<0){nl++;if(nl<=6)printf("fuera de L: fila %s motor %s derecho %s\n",F,EW[ph],ws);}
  else{ok++;int x=gl-D0+20,y=gh-T0+30;if(x>=0&&x<40&&y>=0&&y<60)tab[x][y]++;}}
 printf("filas<=%d palabras<=%d: casos %ld altos %ld vuelven a L %ld fuera de L %ld sin terminar %ld\ncambio 4c/3c:",fm,nm,NC,h,ok,nl,lar);for(int i=0;i<40;i++)for(int j=0;j<60;j++)if(tab[i][j])printf(" %+d/%+d:%ld",i-20,j-30,tab[i][j]);puts("");}
