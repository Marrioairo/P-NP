#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* Mitad izquierda sola: la cabeza entra en su celda mas cercana en el estado s y corre hasta salir a la derecha, detenerse o agotar pasos. */
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
#define Z 4000
static unsigned char t[Z+8];
int main(int c,char**v){int n=atoi(v[1]);
 for(int s=0;s<5;s++){ if(s==1)continue; for(int con=0;con<2;con++){long tot=0,alt=0,sinfin=0,gen=0,sal[6]={0};int ej=-1,ejg=-1;
  for(int w=0;w<(1<<n);w++){int h=0;for(int i=0;i+2<n;i++)if(((w>>i)&7)==7)h=1; if(h!=con)continue; tot++;
   memset(t,0,sizeof t);for(int i=0;i<n;i++)t[i]=(w>>i)&1; int p=0,q=s,mx=n;long k=0;int fin=0;
   for(;k<200000;k++){const char*a=M+q*6+t[p]*3;if(a[0]=='-'){fin=1;break;}t[p]=a[0]-'0';p+=a[1]=='L'?1:-1;q=a[2]-'A';if(p>mx)mx=p;if(p<0){fin=2;break;}if(p>=Z){break;}}
   if(fin==1){alt++;if(ej<0)ej=w;}else if(!fin)sinfin++;else{sal[q]++;int g=0;for(int i=0;i<=mx;i++)if(t[i]&&t[i+1]&&t[i+2])g=1;if(g){gen++;if(ejg<0)ejg=w;}}}
  printf("entra en %c, %s 111: %ld cintas, altos %ld, sin salir %ld, salen con 111 %ld, salidas B%ld E%ld A%ld F%ld | ej alto %x ej 111 %x\n",'A'+s,con?"CON":"sin",tot,alt,sinfin,gen,sal[1],sal[4],sal[0],sal[5],ej,ejg);}}}
