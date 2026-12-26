// Saltador para 1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---
// Fuera del transitorio salta con el teorema `counting` (Engine.lean, otro equipo); lo demas, celda por celda.
// Cadena (del motor hacia la izquierda): 1000=0 1010=1 (pasa (b+n)/2), 110 (pasa 3n), 1110 (n>=1: pasa 2+(n-1)/2 y queda digito (n-1)%2).
// Contador derecho: 010=0 110=1 100=2 (base 3), 1010 pasa 2n; fin "1".
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
using namespace std; typedef uint64_t u64; typedef unsigned __int128 u128; typedef vector<u64> Big;
static void norm(Big&a){while(!a.empty()&&!a.back())a.pop_back();}
static void addw(Big&a,u64 x){size_t i=0;while(x){if(i==a.size()){a.push_back(x);return;}a[i]+=x;x=a[i]<x;i++;}}
static void subw(Big&a,u64 x){size_t i=0;while(x){u64 o=a[i];a[i]-=x;x=o<x;i++;}norm(a);}
static void mulw(Big&a,u64 m){u64 c=0;for(auto&w:a){u128 t=(u128)w*m+c;w=(u64)t;c=t>>64;}if(c)a.push_back(c);}
static u64 divw(Big&a,u64 d){u64 r=0;for(size_t i=a.size();i--;){u128 t=((u128)r<<64)|a[i];a[i]=(u64)(t/d);r=(u64)(t%d);}norm(a);return r;}
static void shl(Big&a,size_t k){if(a.empty())return;size_t q=k/64,s=k%64;if(s){u64 c=0;for(auto&w:a){u64 t=w;w=(t<<s)|c;c=t>>(64-s);}if(c)a.push_back(c);}a.insert(a.begin(),q,0);}
static void shr(Big&a,size_t k){size_t q=k/64,s=k%64;if(q>=a.size()){a.clear();return;}a.erase(a.begin(),a.begin()+q);if(s){for(size_t i=0;i<a.size();i++)a[i]=(a[i]>>s)|(i+1<a.size()?a[i+1]<<(64-s):0);}norm(a);}
static void addb(Big&a,const Big&b){if(a.size()<b.size())a.resize(b.size());u64 c=0;for(size_t i=0;i<a.size();i++){u128 t=(u128)a[i]+(i<b.size()?b[i]:0)+c;a[i]=(u64)t;c=t>>64;}if(c)a.push_back(c);}
static void subb(Big&a,const Big&b){u64 c=0;for(size_t i=0;i<a.size();i++){u128 t=(u128)a[i]-(i<b.size()?b[i]:0)-c;a[i]=(u64)t;c=(t>>64)?1:0;}norm(a);}
static int cmp(const Big&a,const Big&b){if(a.size()!=b.size())return a.size()<b.size()?-1:1;for(size_t i=a.size();i--;)if(a[i]!=b[i])return a[i]<b[i]?-1:1;return 0;}
static long bits(const Big&a){return a.empty()?0:64*(long)a.size()-__builtin_clzll(a.back());}
static bool bit(const Big&a,size_t i){return i/64<a.size()&&(a[i/64]>>(i%64)&1);}

static const long CAP=1L<<24; static uint8_t *T; static long lo,hi,h; static int q;
struct Reg{char k;long a;long n;}; // k: 'D' run de n digitos, celda mas a la derecha a (hacia la izquierda); 'T' bloque; 'Y'
static long leeIzq(long e,vector<Reg>&R){R.clear();long i=e;while(i>=lo&&!T[i]){
  if(i-3>=lo&&T[i-3]&&!T[i-2]){ if(!R.empty()&&R.back().k=='D')R.back().n++; else R.push_back({'D',i,1}); i-=4;}
  else if(i-2>=lo&&T[i-1]&&T[i-2]&&!(i-3>=lo&&T[i-3])){R.push_back({'T',i,1});i-=3;}
  else if(i-3>=lo&&T[i-1]&&T[i-2]&&T[i-3]&&!(i-4>=lo&&T[i-4])){R.push_back({'Y',i,1});i-=4;}
  else break;}
  return i;}
static Big valD(const Reg&r){Big v((r.n+63)/64,0);for(long j=0;j<r.n;j++)if(T[r.a-4*j-1])v[j/64]|=1ull<<(j%64);norm(v);return v;}
static Big umbral(const vector<Reg>&R){Big y(1,1);for(size_t i=R.size();i--;){const Reg&r=R[i];
  if(r.k=='D'){shl(y,r.n);subb(y,valD(r));}
  else if(r.k=='T'){addw(y,2);divw(y,3);}
  else { // min n: n>=1, 2+(n-1)/2>=y
    if(cmp(y,Big(1,2))<=0)y=Big(1,1); else{subw(y,2);shl(y,1);addw(y,1);} } }
  return y;}
static void absorbe(const vector<Reg>&R,Big n){for(auto&r:R){if(n.empty())return;
  if(r.k=='D'){addb(n,valD(r));for(long j=0;j<r.n;j++)T[r.a-4*j-1]=bit(n,j);shr(n,r.n);}
  else if(r.k=='T')mulw(n,3);
  else{subw(n,1);T[r.a-1]=bit(n,0);T[r.a-2]=0;shr(n,1);addw(n,2);}}
  if(!n.empty()){puts("ERROR: la cadena no absorbe");exit(3);}}
struct Pal{long a;char c;};
static long leeDer(long a,vector<Pal>&P){P.clear();while(a+2<=hi){
  if(T[a]&&!T[a+1]&&T[a+2]&&!T[a+3]&&a+3<=hi){P.push_back({a,'X'});a+=4;}
  else if(!T[a+2]&&(T[a]||T[a+1])){P.push_back({a,T[a]?(T[a+1]?'1':'2'):'0'});a+=3;}
  else break;}
  return a;}
static void ponD(long a,int d){T[a]=d>0;T[a+1]=d<2;T[a+2]=0;}
static u64 p3[41];
static void radd(const vector<Pal>&P,Big n,long fin){size_t i=0;while(i<P.size()&&!n.empty()){
  if(P[i].c=='X'){shl(n,1);i++;continue;}
  size_t j=i;u64 v=0;while(j<P.size()&&j-i<39&&P[j].c!='X'){v+=(u64)(P[j].c-'0')*p3[j-i];j++;}
  addw(n,v);u64 r=divw(n,p3[j-i]);for(;i<j;i++){ponD(P[i].a,r%3);r/=3;}}
  while(!n.empty()){subw(n,1);ponD(fin,divw(n,3));fin+=3;T[fin]=1;hi=fin;}}
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,2}},D[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},Q[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};
static vector<Reg> R; static vector<Pal> P; static long escan;
// intenta saltar; devuelve bits de N (0 si no salta)
static long minN=64; static bool completo; static Big ultU; static long restI;
static long salta(Big*lim=0){ // cabeza en C sobre e0, motor 010, T[h-1]=1
  long fd=leeDer(h+3,P);escan=fd-h;bool finok=(fd==hi&&T[hi]);if(!finok)return 0;
  long s=leeIzq(h-2,R);escan+=h-s;restI=s-lo+1;completo=restI<=4;
  if(R.size()<1)return 0; Big y=umbral(R);ultU=y;subw(y,1);divw(y,3);if(lim&&cmp(*lim,y)<0)y=*lim;
  if(y.size()<=1&&(y.empty()||y[0]<(u64)minN))return 0;
  Big n3=y;mulw(n3,3);absorbe(R,n3);radd(P,y,fd);return bits(y);}
static void carga(const char*s,long cab,int st){memset(T,0,CAP);long b=CAP/2;long n=strlen(s);for(long i=0;i<n;i++)T[b+i]=s[i]=='1';lo=b;hi=b+n-1;while(hi>lo&&!T[hi])hi--;h=b+cab;q=st;}
static inline bool paso(){int c=T[h];if(q==5&&c)return false;T[h]=W[q][c];int d=D[q][c];if(W[q][c]){if(h>hi)hi=h;if(h<lo)lo=h;}q=Q[q][c];h+=d;return true;}
int main(int ac,char**av){ T=(uint8_t*)calloc(CAP,1);p3[0]=1;for(int i=1;i<=40;i++)p3[i]=p3[i-1]*3;
  if(ac>1&&!strcmp(av[1],"prueba")){ // compara salto con simulacion directa en cintas al azar
    srand(atoi(av[2]));long casos=atol(av[3]),hechos=0,Y=0,X=0,crece=0;minN=1;
    for(long c=0;c<casos;c++){string s="10";int nt=rand()%9+1;for(int i=0;i<nt;i++){int r=rand()%8;s+=r<3?"1000":r<6?"1010":r==6?"110":"1110";}
      s+="1010";s.back()='0';long cab=s.size()+1;s+="1010";int nw=rand()%7;for(int i=0;i<nw;i++){int r=rand()%7;s+=r<2?"010":r<4?"110":r<6?"100":"1010";}s+="1";
      carga(s.c_str(),cab,2);long h0=h;long rd=hi;Big lim(1,rand()%60+1);
      vector<uint8_t> antes(T+CAP/2-50,T+CAP/2+300);long lo0=lo,hi0=hi;
      if(!salta(&lim))continue;bool hy=0,hx=0;for(auto&r:R)hy|=r.k=='Y';for(auto&p:P)hx|=p.c=='X';
      vector<uint8_t> desp(T+CAP/2-50,T+CAP/2+300);long hi1=hi;
      Big y=ultU;subw(y,1);divw(y,3);u64 N=cmp(lim,y)<0?lim[0]:y[0];
      memcpy(T+CAP/2-50,antes.data(),350);lo=lo0;hi=hi0;h=h0;q=2;u64 k=0;long st=0;bool ok=false;
      while(st<20000000){if(!paso())break;st++;if(h==h0&&q==2&&!T[h]&&T[h+1]&&!T[h+2]&&T[h-1]){k++;if(k==N){ok=!memcmp(T+CAP/2-50,desp.data(),350);break;}}}
      if(!ok){printf("FALLA cinta %s cab %ld N %lu k %lu\n",s.c_str(),cab,N,k);return 1;}
      hechos++;Y+=hy;X+=hx;crece+=hi1>rd;}
    printf("saltos comparados %ld iguales todos; con 1110: %ld, con X: %ld, con extremo derecho creciendo: %ld\n",hechos,Y,X,crece);return 0;}
  // corrida: desde cinta blanca
  long maxov=atol(av[1]);long cada=ac>2?atol(av[2]):100;long lim=ac>3?atol(av[3]):200000000L;
  lo=hi=h=CAP/2;q=0;long saltos=0,st=0,prox=0,ult=0,ov=0,lomin=lo;unsigned long long tot=0;double digs=0;long maxtr=0,minesp=1e9,p2=0,p2l=0,mincomp=0;
  static long hd[64],hL[32];long mind=1e9,mindov=0,maxL=-1,maxLov=0;long ovs=0,p2inc=0,minb=1e9,minbov=0,minb2=1e9,minb2ov=0,maxdef=-1e9,ultb=0,minfrov=0,v1=0,v2=0;double minfr=9;
  for(;;){
    if(q==2&&st>=prox&&!T[h]&&T[h+1]&&!T[h+2]&&T[h-1]){long N=salta();prox=st+escan/2+50;
      if(N){saltos++;tot+=st-ult;if(st-ult>maxtr)maxtr=st-ult;
        if(!completo)mincomp++;
        if(completo){ovs++;long b=bits(ultU);{static long lo0=1,ep=0,hp=0,bp=0;static FILE*F=fopen(getenv("SAL"),"w");static vector<Reg> Ra;static long pa=getenv("PA")?atol(getenv("PA")):0;
 if(lo!=lo0){ep++;long top=R.back().k=='D'?R.back().n:0;long nd=0,nt=0;for(auto&r:R)if(r.k=='D')nd+=r.n;else nt++;
  // sufijo comun de tokens con la cadena anterior (sin contar el tope)
  size_t a=R.size()-1,c=Ra.empty()?0:Ra.size()-1,suf=0;while(a>0&&c>0&&R[a-1].k==Ra[c-1].k&&R[a-1].n==Ra[c-1].n){a--;c--;suf++;}
  long dsuf=0;for(size_t z=a;z+1<R.size();z++)dsuf+=R[z].k=='D'?4*R[z].n:3;
  fprintf(F,"%ld b %ld h %ld lo %ld tope %ld dig %ld bloq %ld suf %zu celdassuf %ld antes %zu nuevos %zu X %ld palabras %zu\n",ep,b,h-CAP/2,lo-CAP/2,top,nd,nt,suf,dsuf,Ra.size(),R.size(),(long)count_if(P.begin(),P.end(),[](const Pal&p){return p.c=='X';}),P.size());
  if(pa&&labs(ep-pa)<=1){for(auto&r:R)fprintf(F,"%c%ld ",r.k,r.n);fprintf(F,"\n DER ");for(auto&p:P)fputc(p.c,F);fputc(10,F);}
  Ra=R;lo0=lo;}}
if(ovs>1){long d=b-ultb;if(d<mind){mind=d;mindov=ovs;}hd[max(0L,min(63L,d+32))]++;}ultb=b;{long L=0;for(size_t i=h+3;i+2<=(size_t)hi&&T[i]&&!T[i+1]&&!T[i+2];i+=3)L++;hL[min(L,31L)]++;if(L>maxL){maxL=L;maxLov=ovs;}}if(ovs%cada==0){printf("salto-completo %ld saltos %ld bits_umbral %ld ~10^%.0f transitorio %ld max %ld celdas %ld incompletos %ld P2 %ld largos %ld ilegibles %ld | cuarto min 2^%ld (salto %ld) tras200 2^%ld (salto %ld) razon min %.3f (salto %ld) deficit max %ld bits | tramo2 max %ld (salto %ld) cambio min %ld (salto %ld) | directos %llu\n",ovs,saltos,b,b*0.30103,st-ult,maxtr,hi-lo+1,mincomp,p2,p2l,p2inc,minb,minbov,minb2,minb2ov,minfr,minfrov,maxdef,maxL,maxLov,mind,mindov,tot);fflush(stdout);}
          if(ovs%cada==0){printf("  L:");for(int i=0;i<32;i++)if(hL[i])printf(" %d=%ld",i,hL[i]);printf("  cambio:");for(int i=0;i<64;i++)if(hd[i])printf(" %d=%ld",i-32,hd[i]);puts("");fflush(stdout);}if(ovs>=maxov){FILE*f=fopen("final.txt","w");fprintf(f,"%ld %ld %ld\n",lo-CAP/2,h-CAP/2,ovs);for(long i=lo;i<=hi;i++)fputc(48+T[i],f);fclose(f);break;}}
        ult=st;prox=st+1;}
      else if(false)break;}
    if(q==2&&!T[h]&&T[h+1]&&T[h+2]){p2++;
      if(T[h-1]&&!T[h-2]&&T[h-3]&&T[h-4]){p2l++;long s=leeIzq(h-5,R);long re=s-lo+1;if(re>4)p2inc++;Big y=umbral(R);long b=bits(y);
        Big n=y;long dig=0,blo=0;for(auto&r:R){if(r.k=='D')dig+=r.n;else blo++;}
        // cuarto a digitos cero
        Big z(1,1);for(size_t i=R.size();i--;){if(R[i].k=='D')shl(z,R[i].n);else{addw(z,2);divw(z,3);}}
        long def=bits(z)-b;if(re<=4){if(b<minb){minb=b;minbov=ovs;}if(ovs>=200&&b<minb2)minb2=b,minb2ov=ovs;if(def>maxdef)maxdef=def;double fr=(double)b/(ultb?ultb:1);if(ovs>=50&&fr<minfr){minfr=fr;minfrov=ovs;}}
        if(y.size()<=1&&(y.empty()||y[0]<=3)){printf("CUARTO CHICO en salto %ld: %lu\n",ovs,y.empty()?0:y[0]);}}}
    if(lo-CAP/2==-960&&!v1){v1=1;printf("# extremo -960: P2 %ld largos %ld\n",p2,p2l);}
    if(lo-CAP/2==-4234&&!v2){v2=1;printf("# extremo -4234: P2 %ld largos %ld\n",p2,p2l);}
    if(!paso()){printf("ALTO saltos %ld pasos %ld h %ld lo %ld hi %ld\n",saltos,st,h,lo,hi);FILE*f=fopen("ALTO.txt","w");for(long i=lo;i<=hi;i++)fputc('0'+T[i],f);fprintf(f,"\n%ld\n",h-lo);fclose(f);return 9;}
    st++;
    if(st-ult>lim){printf("SIN ASENTARSE tras %ld pasos: saltos %ld completos %ld lo %ld hi %ld h %ld resto %ld\n",lim,saltos,ovs,lo,hi,h,restI);return 5;}
    if(hi-lo>CAP/2-1000){puts("cinta llena");return 6;}
  }
}
