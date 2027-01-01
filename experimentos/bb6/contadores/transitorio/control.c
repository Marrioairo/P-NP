// todas las cintas de NI celdas a la izquierda de la cabeza y ND desde ella (cabeza en C); marca altos y si la cinta tiene la forma L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,0}},M[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},N[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};
#define SZ 40000
#define O 20000
static unsigned char t[SZ];
static int der(int i,int hi){while(i<=hi){int x=t[i],y=t[i+1],z=t[i+2];if(x&&!y&&z&&!t[i+3]&&i+4<=hi+1){i+=4;continue;}if(i+3<=hi+1&&((!x&&y&&!z)||(x&&y&&!z)||(x&&!y&&!z))){i+=3;continue;}break;}return i==hi&&t[i];}
static int izq(int lo,int e){ /* 10 (1000|1010|110)*  hasta e inclusive */ while(e-lo+1>2){if(t[e])return 0;if(t[e-1]){if(t[e-2])e-=3;else if(e-lo+1>=4&&t[e-3])e-=4;else return 0;}else if(e-lo+1>=4&&!t[e-2]&&t[e-3])e-=4;else return 0;}return e-lo+1==2&&t[lo]&&!t[lo+1];}
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]);long MX=atol(v[3]);int tot=a+b,al=O-10,ah=O+tot+10;long L=0,Lh=0,nl=0,nh=0,izqok=0,izqh=0,derok=0,derh=0;long hist[8]={0};int ej=0;
 for(long w=0;w<(1L<<tot);w++){if(!(w&1)||!(w>>(tot-1)&1))continue;memset(t+al-8,0,ah-al+24);for(int i=0;i<tot;i++)t[O+i]=w>>i&1;int p=O+a,hi=O+tot-1;
  int li=t[p-1]&&izq(O,p-2),ld=!t[p+2]&&der(p+3,hi);int q=2;al=O;ah=hi;long s=0;int h=0;for(;s<MX;s++){int x=t[p];if(q==5&&x){h=1;break;}t[p]=W[q][x];p+=M[q][x];q=N[q][x];if(p<al)al=p;if(p>ah)ah=p;if(al<100||ah>SZ-100)break;}
  if(li&&ld){L++;Lh+=h;}else{nl++;nh+=h;}if(li&&!ld){izqok++;izqh+=h;if(h&&ej<12){ej++;for(int i=0;i<tot;i++){if(i==a)putchar('[');putchar(48+(int)(w>>i&1));if(i==a+2)putchar(']');}printf(" paso %ld\n",s);}}if(ld&&!li){derok++;derh+=h;}}
 printf("izq %d der %d: con forma %ld altos %ld | sin forma %ld altos %ld | solo izq bien %ld altos %ld | solo der bien %ld altos %ld\n",a,b,L,Lh,nl,nh,izqok,izqh,derok,derh);}
