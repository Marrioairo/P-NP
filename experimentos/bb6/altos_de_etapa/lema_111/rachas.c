#include <stdio.h>
#include <string.h>
/* longitud maxima de unos seguidos: de entrada (fila) a salida (columna), en una visita */
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";static unsigned char t[4000];
int main(){int n=17;for(int s=0;s<5;s++){if(s==1)continue;long T[20][21]={{0}};for(int w=0;w<(1<<n);w++){memset(t,0,200);int r=0,m=0;for(int i=0;i<n;i++){t[i]=(w>>i)&1;r=t[i]?r+1:0;if(r>m)m=r;}if(m>5)continue;int p=0,q=s,mx=n,h=0;for(;;){const char*a=M+q*6+t[p]*3;if(a[0]=='-'){h=1;break;}t[p]=a[0]-'0';p+=a[1]=='L'?1:-1;q=a[2]-'A';if(p>mx)mx=p;if(p<0)break;}
 if(h){T[m][20]++;continue;}int o=0;r=0;for(int i=0;i<=mx;i++){r=t[i]?r+1:0;if(r>o)o=r;}T[m][o>8?8:o]++;}
 printf("entra en %c\n",'A'+s);for(int m=0;m<=5;m++){printf("  racha %d ->",m);for(int o=0;o<=8;o++)if(T[m][o])printf(" %d:%ld",o,T[m][o]);printf(" ALTO:%ld\n",T[m][20]);}}}
