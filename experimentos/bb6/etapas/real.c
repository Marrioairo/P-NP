#include <stdio.h>
#include <stdlib.h>
static unsigned char t[1<<20];int W[6][2],Mv[6][2],Nx[6][2];
int main(int c,char**v){char*m=v[1];for(int i=0;i<6;i++)for(int j=0;j<2;j++){char*p=m+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=p[1]=='R'?1:-1;Nx[i][j]=p[2]-'A';}
 int p=1<<19,q=v[2][0]-'A',lo=p;long N=atof(v[3]);char ult[40]="";
 for(long s=0;s<N;s++){int x=t[p];if(Nx[q][x]<0){printf("ALTO %ld\n",s);return 0;}t[p]=W[q][x];p+=Mv[q][x];q=Nx[q][x];if(p<lo)lo=p;
  if(p==lo+22&&s>100){int i=lo;while(!t[i])i++;char b[40];int k=0;while(t[i+k])k++;sprintf(b,"%d",k);if(b[0]!=ult[0]||b[1]!=ult[1]){printf("paso %ld izq %d extremo 1^%d: ",s,i-(1<<19),k);for(int z=0;z<40;z++)putchar('0'+t[i+z]);puts("");ult[0]=b[0];ult[1]=b[1];}}}
 int i=lo;while(!t[i])i++;printf("fin izq %d ",i-(1<<19));for(int z=0;z<40;z++)putchar('0'+t[i+z]);puts("");}
