// M = 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---, desde blanco en estado B (como la maquina original, start_B_A)
// Cuenta precursores de P: (A lee 0 en x) o (D lee 1 en x) con x+1=0; histograma de (x+2,x+3). Y C sobre 1 con 1 a la izq y 11 a la der (1111).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N (1<<16)
static unsigned char t[N];
int W[6][2]={{1,0},{1,0},{0,0},{1,1},{0,0},{0,9}},Mv[6][2]={{1,-1},{-1,1},{1,-1},{-1,1},{-1,1},{-1,0}},Nx[6][2]={{1,4},{2,4},{0,3},{0,1},{2,5},{2,-1}};
int main(int c,char**v){long T=atol(v[1]);int p=N/2,q=atoi(v[2]);long hA[4]={0},hD[4]={0},c1111=0,pe=0,cC0=0,cE0=0,cA1=0,cB1=0,cE1=0;long first[4]={-1,-1,-1,-1};
 for(long k=0;k<T;k++){int s=t[p];
  if(t[p+1]==0){int w=t[p+2]*2+t[p+3]; if(q==0&&s==0)hA[w]++; if(q==3&&s==1){hD[w]++;if(first[w]<0)first[w]=k;}}
  if(q==2&&s==1&&t[p-1]&&t[p+1]&&t[p+2])c1111++;
  if(q==1&&s==0&&t[p+1]&&t[p+2]&&t[p-1])pe++;
  if(q==2&&s==0&&!t[p+1]&&!t[p+2]&&t[p+3]&&t[p+4])cC0++;              // C lee 0, derecha 0011
  if((q==4||q==5)&&s==0&&!t[p-1]&&!t[p+1]&&t[p+2]&&t[p+3])cE0++;      // E/F lee 0, izq 0, derecha 011
  if(q==0&&s==1&&!t[p-1]&&!t[p-2]&&t[p+1]&&t[p+2])cA1++;              // A lee 1 en 00[1]11
  if(q==1&&s==1&&!t[p+1]&&!t[p+2]&&t[p+3]&&t[p+4])cB1++;              // B lee 1, derecha 0011
  if(q==4&&s==1&&!t[p+1]&&!t[p+2]&&t[p+3]&&t[p+4])cE1++;              // E lee 1, derecha 0011
  int n=Nx[q][s]; if(n<0){printf("ALTO %ld\n",k);break;} t[p]=W[q][s];p+=Mv[q][s];q=n; if(p<4||p>N-4){puts("borde");break;}}
 printf("pasos %ld  P=%ld  C en 1111: %ld | C0 con 0011: %ld, E/F0 0[0]011: %ld, A1 00[1]11: %ld, B1 [1]0011: %ld, E1 [1]0011: %ld\n",T,pe,c1111,cC0,cE0,cA1,cB1,cE1);
 const char*nm[4]={"00","01","10","11"};
 for(int w=0;w<4;w++)printf("x+1=0, (x+2,x+3)=%s : A0 %ld  D1 %ld (primer D1 paso %ld)\n",nm[w],hA[w],hD[w],first[w]);}
