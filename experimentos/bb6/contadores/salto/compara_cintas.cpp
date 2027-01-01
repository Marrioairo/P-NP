#include <cstdio>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
static const int W[6][2]={{1,0},{0,0},{1,0},{0,0},{1,1},{1,2}},D[6][2]={{1,-1},{-1,1},{-1,1},{1,-1},{1,1},{1,0}},Q[6][2]={{1,3},{2,4},{0,3},{1,3},{2,5},{0,-1}};

static vector<char> T(400000);
static bool norma(long lo,const string&s,long p,int st,string&out){const long B=200000;fill(T.begin(),T.end(),0);for(size_t i=0;i<s.size();i++)T[B+lo+i]=s[i]=='1';
 while(s.size()&&!T[B+lo])lo++; long hd=p;for(long i=0;i<3000000;i++){if(hd==lo-1){long a=lo,b=B-1;b=lo+s.size()+200;while(!T[B+b])b--;out=to_string(lo)+" "+to_string(st)+" ";for(long k=a;k<=b;k++)out+=char('0'+T[B+k]);return true;}
  int c=T[B+hd];if(st==5&&c)return false;T[B+hd]=W[st][c];int d=D[st][c];st=Q[st][c];hd+=d;}return false;}
int main(){map<string,int>M;{ifstream f("vol.txt");long lo,h;string s,o;int k=0;while(f>>lo>>h>>s){k++;if(norma(lo,s,h,2,o))M[o]=k;}}
 ifstream f("../trans/T.txt");string l;int n=0,ok=0;string malos;int ant=0;bool orden=true;while(getline(f,l)){istringstream is(l);string a,b,q,g,s,o;long lo,p;is>>a>>b>>lo>>p>>q>>g>>s;if(s.empty())continue;n++;
  if(norma(lo,s,p,q[0]-'A',o)&&M.count(o)){ok++;if(M[o]<=ant)orden=false;ant=M[o];}else malos+=" "+to_string(n-1);}
 printf("cintas del otro equipo %d, iguales a las del saltador al desbordar %d, orden %s, ultima = salto %d; sin igual:%s\n",n,ok,orden?"correcto":"MAL",ant,malos.c_str());}