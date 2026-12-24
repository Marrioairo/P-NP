// Enumera TODOS los eventos estrictos de la forma de etapa por numero de celdas y busca los que se detienen.
// Evento estricto = Ev de StageReduction.lean (busy-beaver-explorer) con B = blanco y us = digitos/separadores ++ [top], con
// al menos un digito. Cinta: <- lenc us, 0, [0] cabeza en A, enc zd z, (11 Q 01 P 10)* 11 Q 01 R.
// uso: enumera MAQUINA CELDAS PASOS MODO PARTE PARTES   MODO 0: se admiten palabras vacias; 1: ninguna vacia salvo Z
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
using namespace std;
int W[6][2],Mv[6][2],Nx[6][2];long T;int modo,parte,partes;long cnt=0,alt=0;long mejor=1L<<60;
static const int M=1<<16;static unsigned char t[M];string us,der;
void corre(){if(cnt++%partes!=parte)return;int o=M/2;static string l;l="0";
  for(char c:us)l+=c=='0'?"010":c=='1'?"110":c=='2'?"100":"1010";l+="1";
  // der en letras: z/Z digito de Z, | = 11, q/Q, : = 01, p/P, ; = 10
  string r="0";for(char c:der)r+=c=='z'?"0010":c=='Z'?"1010":c=='|'?"11":c=='q'?"0001":c=='Q'?"0101":c==':'?"01":c=='p'?"1000":c=='P'?"1010":"10";
  for(size_t i=0;i<l.size();i++)t[o-1-i]=l[i]-'0';for(size_t i=0;i<r.size();i++)t[o+i]=r[i]-'0';
  int lo=o-l.size(),hi=o+r.size(),p=o,q=0;long k=0;bool h=false;for(;k<T;k++){int s=t[p];if(Nx[q][s]<0){h=true;break;}t[p]=W[q][s];p+=Mv[q][s];q=Nx[q][s];if(p<lo)lo=p;if(p>hi)hi=p;if(p<9||p>M-9)break;}
  memset(t+lo,0,hi-lo+1);if(h){alt++;if(k<mejor||alt<=3){if(k<mejor)mejor=k;printf("ALTO n=%ld us=%s der=%s\n",k,us.c_str(),der.c_str());fflush(stdout);}}}
// fase derecha: 0 en Z, 1 en Q, 2 en P(o R)
void drch(int f,int b,bool vac){char u=der.empty()?0:der.back();
  if(f==0){if(b>=4){for(char c:{'z','Z'}){der+=c;drch(0,b-4,false);der.pop_back();}}if(b>=2){der+='|';drch(1,b-2,true);der.pop_back();}return;}
  if(f==1){if(b>=4)for(char c:{'q','Q'}){der+=c;drch(1,b-4,false);der.pop_back();}if(b>=2&&!(modo&&vac)){der+=':';drch(2,b-2,true);der.pop_back();}return;}
  if(b==0&&!(modo&&vac)){corre();return;}
  if(b>=4)for(char c:{'p','P'}){der+=c;drch(2,b-4,false);der.pop_back();}
  if(b>=4&&!(modo&&vac)){der+=";|";drch(1,b-4,true);der.resize(der.size()-2);}(void)u;}
void izq(int b){ // b celdas restantes
  if(!us.empty()&&us.back()!='s'&&b>=4)drch(0,b,false);
  if(b>=7)for(char c:{'0','1','2'}){us+=c;izq(b-3);us.pop_back();}
  if(b>=8&&(!modo||(!us.empty()&&us.back()!='s'))){us+='s';izq(b-4);us.pop_back();}}
int main(int c,char**v){char*m=v[1];for(int i=0;i<6;i++)for(int j=0;j<2;j++){char*p=m+i*7+j*3;if(p[0]=='-'){Nx[i][j]=-1;continue;}W[i][j]=p[0]-'0';Mv[i][j]=p[1]=='R'?1:-1;Nx[i][j]=p[2]-'A';}
  int n=atoi(v[2]);T=atol(v[3]);modo=atoi(v[4]);parte=atoi(v[5]);partes=atoi(v[6]);izq(n);printf("celdas=%d modo=%d eventos=%ld altos=%ld min=%ld\n",n,modo,cnt/partes,alt,alt?mejor:-1);}
