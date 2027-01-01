// Altos desde cintas con la forma de `counting` (cadena de filas Q0 + motor + contador derecho), extremo lejano "10" y corrida superior de K unos.
// uso: altos KMAX FILAS PALABRAS PASOS PARTE PARTES : exhaustivo en frentes de FILAS filas sobre {0,1,T} sin TTT y derechos de PALABRAS palabras
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,0}},M[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},N[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};
#define SZ 40000
#define O 20000
static unsigned char t[SZ];
int main(int c,char**v){int TM=c>7?atoi(v[7]):2;int KM=atoi(v[1]),nf=atoi(v[2]),nw=atoi(v[3]);long MX=atol(v[4]);int pa=atoi(v[5]),ps=atoi(v[6]);
 static const char*EW[4]={"010","110","000","100"};static const char*RW[4]={"010","110","100","1010"};static const char*FW[3]={"1000","1010","110"};
 long fw=1,tw=1;for(int i=0;i<nf;i++)fw*=3;for(int i=0;i<nw;i++)tw*=4;int al=O-10,ah=O+400;
 for(int k=0;k<=KM;k++){long tot=0,h=0,mp=1L<<60;char m[200]="";
 for(long f=0;f<fw;f++){char fs[40];long y=f;int run=0,mal=0;for(int i=0;i<nf;i++){int d=y%3;y/=3;fs[i]="01T"[d];run=d==2?run+1:0;if(run>TM)mal=1;}fs[nf]=0;if(mal)continue;
 for(long w=pa;w<tw;w+=ps)for(int ph=0;ph<4;ph++){tot++;memset(t+al-4,0,ah-al+12);int p=O;
  #define PON(s) for(const char*z=s;*z;z++)t[p++]=*z-'0';
  PON("10")for(int i=0;i<k;i++)PON("1010")for(int i=0;i<nf;i++)PON(FW[fs[i]=='T'?2:fs[i]-'0'])PON("1")int e0=p;PON(EW[ph])char ws[40];y=w;for(int i=0;i<nw;i++){int d=y&3;y>>=2;ws[i]="012X"[d];PON(RW[d])}ws[nw]=0;PON("1")
  p=e0;int q=2;al=O;ah=p>O+400?p:O+400;long s=0;int hh=0;for(;s<MX;s++){int x=t[p];if(q==5&&x){hh=1;break;}t[p]=W[q][x];p+=M[q][x];q=N[q][x];if(p<al)al=p;if(p>ah)ah=p;}
  if(hh){h++;if(s<mp){mp=s;sprintf(m,"frente %s motor %s derecho %s",fs,EW[ph],ws);}}}}
 printf("K%d filas %d palabras %d: %ld cintas, altos %ld, min paso %ld: %s\n",k,nf,nw,tot,h,h?mp:0,m);fflush(stdout);}}
