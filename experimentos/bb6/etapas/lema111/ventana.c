/* corrida real de M desde blanco en B: cuenta eventos P (B o D lee 0 con 1 1 a la derecha) por tipo, segun la celda de la izquierda */
#include <stdio.h>
#include <stdlib.h>
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
int main(int c,char**v){long T=atol(v[1]),N=1L<<24;unsigned char*t=calloc(N,1);long p=N/2;int q=1;long k[2][2]={{0}},pr[2][2]={{0}};long wr[6]={0};
 for(long s=0;s<T;s++){int x=t[p];if(x==0&&(q==1||q==3)&&t[p+1]&&t[p+2]){int a=q==3,b=t[p-1];if(!k[a][b])pr[a][b]=s;k[a][b]++;if(k[a][b]<=3)printf("paso %ld %c0 izq=%d%d%d[0]%d%d%d%d\n",s,65+q,t[p-3],t[p-2],t[p-1],t[p+1],t[p+2],t[p+3],t[p+4]);}
  const char*m=M+q*6+x*3;if(m[0]=='-'){printf("ALTO %ld\n",s);return 0;}t[p]=m[0]-'0';p+=m[1]=='R'?1:-1;q=m[2]-'A';if(p<4||p>N-6){puts("borde");return 1;}}
 printf("pasos %ld B izq0 %ld izq1 %ld (primeros %ld %ld) D izq0 %ld izq1 %ld (primeros %ld %ld)\n",T,k[0][0],k[0][1],pr[0][0],pr[0][1],k[1][0],k[1][1],pr[1][0],pr[1][1]);}
