/* comprobacion independiente del enunciado: cintas al azar que cumplen Good; si se detiene, antes tuvo que pasar por P; y desde P, ¿se detiene alguna vez? */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*M="1RB0LE1LC0RE0RA0LD1LA1RB0LC0RF0LC---";
int main(void){srand(7);unsigned char t[4000];long good=0,alt=0,sinP=0,conP=0;for(long k=0;k<4000000;k++){memset(t,0,sizeof t);int c=2000,n=5+rand()%30;for(int i=-n;i<=n;i++)t[c+i]=rand()&1;int q=rand()%6;
 int ok=1;for(int i=1;i<=n;i++)if(t[c+i]&&t[c+i+1]&&t[c+i+2])ok=0;if(q==1&&!(t[c-1]&&!(t[c]&&t[c+1]&&t[c+2])))ok=0;if(q==3&&t[c+1])ok=0;if(q==4&&t[c]&&t[c+1])ok=0;if(q==5&&t[c])ok=0;if(!ok)continue;good++;
 int p=c,P=0;for(int s=0;s<3000;s++){int x=t[p];if(q==1&&!x&&t[p+1]&&t[p+2]&&t[p-1])P=1;const char*m=M+q*6+x*3;if(m[0]=='-'){alt++;if(!P)sinP++;break;}t[p]=m[0]-'0';p+=m[1]=='R'?1:-1;q=m[2]-'A';if(p<4||p>3990)break;}conP+=P;}
 printf("cintas Good %ld, con P %ld, se detienen %ld, se detienen sin pasar por P %ld\n",good,conP,alt,sinP);}
