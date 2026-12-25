// Transitorio tras un desborde, para TODOS los contadores derechos de n palabras (0=010 1=110 2=100 X=1010) y las 4 fases del motor.
// Cinta: 10 (1010)^k FRENTE 1 e0e1e2 PALABRAS 1, cabeza en C sobre e0. FRENTE: 0=1000 1=1010 T=110 (del extremo lejano al motor).
// Fin del transitorio: forma de `counting` con la cadena ENTERA en la gramatica WF (menos <=4 celdas) y el derecho entero.
// La maquina, la gramatica y la forma de `counting` son de busy-beaver-explorer (c/transient.c, lean/Chain.lean, lean/Engine.lean).
// uso: trans K FRENTE N PARTE PARTES [MAXPASOS] [ver]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,0}},M[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},N[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};
#define SZ 60000
#define O 20000
static unsigned char t[SZ];
static const char*LW[7][2]={{"1000","1010"},{"0110",0},{"0100","0101"},{"1",0},{"0001","0101"},{"101",0},{"1101",0}};
static const int GK[3][3]={{0,1,-1},{2,3,-1},{4,5,6}},GN[3][3]={{0,1,0},{1,2,0},{2,2,0}},DG[7]={1,0,1,0,1,0,0};
static double best[SZ][3]; static int ba[SZ][3],bb[SZ][3];
static int mt(int e,const char*w){int L=strlen(w);for(int k=0;k<L;k++)if(t[e-L+1+k]!=w[k]-'0')return 0;return 1;}
// lectura WF completa de lo..e desde la derecha; devuelve 1 si queda resto<=4 y da digitos/bloques de la lectura con MENOR espacio
static int leer(int lo,int e,int*a,int*b){int n=e-lo+1;if(n<0)return 0;int far=0;
 for(int i=0;i<=n+4;i++)for(int s=0;s<3;s++)best[i][s]=1e18;best[0][0]=0;ba[0][0]=bb[0][0]=0;
 for(int i=0;i<=n;i++){int al=0;for(int s=0;s<3;s++)if(best[i][s]<1e17){al=1;for(int x=0;x<3;x++){int kd=GK[s][x];if(kd<0)continue;for(int v=0;v<2;v++){const char*w=LW[kd][v];if(!w)continue;int L=strlen(w);if(i+L>n||!mt(e-i,w))continue;double g=best[i][s]+(DG[kd]?1:-1.5849625007);int z=GN[s][x];if(g<best[i+L][z]){best[i+L][z]=g;ba[i+L][z]=ba[i][s]+DG[kd];bb[i+L][z]=bb[i][s]+!DG[kd];}}}}
  if(al)far=i;else if(i-far>4)return 0;}
 if(n-far>4)return 0;double m=1e18;for(int s=0;s<3;s++)if(best[far][s]<m){m=best[far][s];*a=ba[far][s];*b=bb[far][s];}return 1;}
static int der(int i,int hi){while(i<=hi){int x=t[i],y=t[i+1],z=t[i+2];if(x&&!y&&z&&!t[i+3]&&i+4<=hi+1){i+=4;continue;}if(i+3<=hi+1&&((!x&&y&&!z)||(x&&y&&!z)||(x&&!y&&!z))){i+=3;continue;}break;}return hi-i+1<=1&&(i>hi||t[i]);}
static long prof[4][40];int PH=0;int main(int c,char**v){int k=atoi(v[1]);const char*F=v[2];int n=atoi(v[3]),pa=atoi(v[4]),ps=atoi(v[5]);long MX=c>6?atol(v[6]):3000000;int ver=c>7;if(ver)PH=atoi(v[7]);
 int d0=k,b0=0;for(const char*f=F;*f;f++){if(*f=='T')b0++;else if(*f!='-')d0++;}
 long tot=0,alto=0,nof=0,nov=0,lp=0,mxT=0;long H[80]={0};double mn=1e9;char mw[64]="";long tw=1;for(int i=0;i<n;i++)tw*=4;static long tab[64][24];
 static const char*EW[4]={"010","110","000","100"};static const char*RW[4]={"010","110","100","1010"};
 for(long w=pa;w<tw;w+=ps)for(int ph=0;ph<4;ph++){tot++;static int al=O,ah=O;memset(t+al-8,0,ah-al+24);int p=O;int mr=0;
  #define PON(s) for(const char*z=s;*z;z++)t[p++]=*z-'0';
  int lo=p;PON("10")for(int i=0;i<k;i++)PON("1010")for(const char*f=F;*f;f++){if(*f=='-')continue;PON(*f=='T'?"110":*f=='1'?"1010":"1000")}PON("1")int e0=p;PON(EW[ph])
  char ws[40];int fin[40];long y=w;for(int i=0;i<n;i++){int d=y&3;y>>=2;ws[i]="012X"[d];PON(RW[d]);fin[i]=p;}ws[n]=0;PON("1")int hi=p-1;mr=e0;
  p=e0;int q=2;int mi=lo,ma=hi;long tv=-1,ts=-1,prox=0;int hal=0,l2=0,A=0,Bq=0;
  for(long s=0;s<MX;s++){int x=t[p];if(q==5&&x){hal=1;break;}
   if(tv>=0&&q==2){if(!x&&t[p+1]&&t[p+2]&&t[p-1]&&!t[p-2]&&t[p-3])l2++;
    if(s>=prox&&t[p-1]&&(t[p+1]==0||(t[p+1]==1))&&!t[p+2]&&der(p+3,ma)){if(leer(mi,p-2,&A,&Bq)){ts=s-tv;break;}prox=s+7;}}
   t[p]=W[q][x];p+=M[q][x];if(p>mr)mr=p;q=N[q][x];if(p<mi){mi=p;if(tv<0)tv=s;else if(tv>=0&&s-tv>50)hal|=2;}if(p>ma)ma=p;}
  al=mi;ah=ma;
  if(hal&1){alto++;if(ver||alto<=5)printf("ALTO frente %s fase %s palabras %s\n",F,EW[ph],ws);continue;}
  if(tv<0){nov++;continue;}if(ts<0){nof++;if(ver||nof<=3)printf("no se asienta: frente %s fase %s palabras %s\n",F,EW[ph],ws);continue;}
  int dd,db;dd=A-d0;db=Bq-b0;int j=0;while(j<n&&mr>=(j?fin[j-1]:e0+3))j++;if(mr>=(n?fin[n-1]:e0+3))j=n+1;prof[ph][j]++;if(getenv("SAL")){static FILE*g=0;if(!g)g=fopen(getenv("SAL"),"wb");unsigned char r[4]={(unsigned char)j,(unsigned char)(dd+60),(unsigned char)(db+60),(unsigned char)(l2>250?250:l2)};fwrite(r,1,4,g);}if(ver&&j>n&&ph==PH)printf("%s ",ws);if(l2)lp++;if(ts>mxT)mxT=ts;double g=dd-1.5849625007*db;if(g<mn){mn=g;sprintf(mw,"%s %s (%+d dig, %+d blo)",EW[ph],ws,dd,db);}
  if(dd>-20&&dd<44&&db>-8&&db<16)tab[dd+20][db+8]++;}
 printf("K%d %s n%d parte %d: casos %ld, ALTOS %ld, sin asentar %ld, sin desborde %ld, con P2 larga %ld, max pasos %ld, min ganancia %.2f bits con %s\n",k,F,n,pa,tot,alto,nof,nov,lp,mxT,mn,mw);
 for(int a=0;a<4;a++){printf("fase %s, prefijos de j palabras sin resolver:",EW[a]);long ac=0;for(int j=0;j<=n;j++){ac+=prof[a][j];printf(" %.2f",(double)(tw-ac)/(1L<<(2*(n-j))));}puts("");}
 printf("tabla");for(int i=0;i<64;i++)for(int j=0;j<24;j++)if(tab[i][j])printf(" %+d/%+d:%ld",i-20,j-8,tab[i][j]);puts("");}
