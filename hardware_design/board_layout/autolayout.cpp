// Search for a layout of board C: simulated annealing over everything at once (JST headers, MCP23017, RTC,
// small parts, rails). Called by autolayout.py, which also writes the files it reads. Not for hand use.
//   autolayout <nets> <seed> <steps> <out> <start temperature> [start layout] [1: move only the small parts]
// With 0 steps it prints the wires of the start layout instead of searching.
// One step: move something at random, work out the cost again, keep the change if the cost falls, and while it is
// still "hot" sometimes also if it rises. Cost = wires (evalAll: a fixed part per wire, its length, long ones more)
// + small prices (standing parts, interrupted grooves, shared holes, torn groups) + high prices for what is not allowed.
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <functional>
using namespace std;
typedef unsigned U;
static const double P=2.54;
static const int RY[14]={0,1,4,5,6,7,8,11,12,13,14,15,18,19}; // W X J I H G F E D C B A Y Z
static const char RN[]="WXJIHGFEDCBAYZ";
static const int NC=63;
int RofY[20];
struct Part{string ref;char k;int n,grp;vector<int> net;};
vector<Part> parts;vector<string> nets;int NP,NN;
int iMCP,iRTC,iESP,iX31,nGND,n5,n33;
vector<int> J,S; // movable jst, small parts
vector<double> nw; // net weight
// placement: r,c of first pin; d = direction/rot ; s = span or style
struct Pl{signed char r,c,d,s;};
// small: d 0:+x 1:+y 2:-x 3:-y, s span in grid steps ; jst s=0 side (d 0 top edge,2 bottom edge) s=1 standing (d 0/2)
struct Rect{float x0,y0,x1,y1,z0,z1;};
#define MAXP 70
#define MAXN 90
struct St{
  Pl pl[MAXP];
  signed char rail[4]; // net of W X Y Z
  double netc[MAXN],nete[MAXN]; uint64_t nh[MAXN]; short nwn[MAXN]; double cost,wire,viol;int nw; Pl pp[MAXP]; Rect rc[MAXP][4]; signed char nrc[MAXP]; double ov; bool ovok;
};
struct RNG{uint64_t s;uint64_t n(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}int i(int k){return (n()>>11)%k;}double u(){return (n()>>11)*(1.0/9007199254740992.0);}};
thread_local RNG rg;
int pinsOf(int p,const Pl&a,int*rr,int*cc){ // returns count or -1 if out of board
  const Part&q=parts[p];int y=RY[(int)a.r];
  auto put=[&](int i,int yy,int c)->bool{ if(yy<0||yy>19||RofY[yy]<0||c<1||c>NC)return false; rr[i]=RofY[yy];cc[i]=c;return true;};
  switch(q.k){
    case 'S': for(int i=0;i<22;i++){put(i,4,42+i);put(22+i,14,42+i);} return 44;
    case 'X': return 0;
    case 'M': for(int i=0;i<14;i++){ if(a.d==0){if(!put(i,11,a.c+i))return -1;if(!put(27-i,8,a.c+i))return -1;} else {if(!put(i,8,a.c+13-i))return -1;if(!put(27-i,11,a.c+13-i))return -1;}} return 28;
    case 'U': for(int i=0;i<8;i++) if(!put(i,y,a.d==0?a.c+i:a.c+7-i))return -1; return 8;
    case 'J': for(int i=0;i<q.n;i++){ // a.c = leftmost col
        bool rev=(a.s==0)?(a.d==0):(a.d==2); if(!put(i,y,rev?a.c+q.n-1-i:a.c+i))return -1;} return q.n;
    case 'T': for(int i=0;i<3;i++) if(!put(i,y,a.d==0?a.c+i:a.c-i))return -1; return 3;
    case 'P': if(!put(0,y,a.c))return -1; return 1;
    default:{ static const int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
      if(!put(0,y,a.c))return -1; if(!put(1,y+dy[(int)a.d]*a.s,a.c+dx[(int)a.d]*a.s))return -1; return 2;}
  }
}
int rectsOf(int p,const Pl&a,Rect*o){
  const Part&q=parts[p];float x=(a.c-1)*P,y=RY[(int)a.r]*P;
  switch(q.k){
    case 'S':{float X=41*P,Y=4*P; o[0]={X-1.7f,Y-1.3f,X+55.0f,Y+26.7f,8.5,11}; o[3]={X-5.9f,Y+4.2f,X-1.7f,Y+21.2f,8.5,12}; o[1]={X-1.27f,Y-1.27f,X+54.6f,Y+1.27f,0,8.5}; o[2]={X-1.27f,Y+24.13f,X+54.6f,Y+26.67f,0,8.5};return 4;}
    case 'X': o[0]={-14.4f,20.4f,-2.9f,27.85f,0,7};return 1;
    case 'M': o[0]={x-1.75f,8*P-1.24f,x+34.77f,11*P+1.24f,0,9};return 1;
    case 'U': if(a.d==0){o[0]={x-3.81f,y-15.24f,x+21.59f,y+2.54f,8.5,16};o[1]={x-1.27f,y-1.27f,x+19.05f,y+1.27f,0,8.5};}
              else {o[0]={x-3.81f,y-2.54f,x+21.59f,y+15.24f,8.5,16};o[1]={x-1.27f,y-1.27f,x+19.05f,y+1.27f,0,8.5};} return 2;
    case 'J':{float w=(q.n-1)*2.5f+4.9f,cx=x+(q.n-1)*P/2; if(a.s==0){ if(a.d==0)o[0]={cx-w/2,y-9.2f,cx+w/2,y+2.3f,0,7}; else o[0]={cx-w/2,y-2.3f,cx+w/2,y+9.2f,0,7};}
              else if(a.d==0)o[0]={cx-w/2,y-2.35f,cx+w/2,y+3.4f,0,10}; else o[0]={cx-w/2,y-3.4f,cx+w/2,y+2.35f,0,10}; return 1;}
    case 'T': if(a.d==0)o[0]={x-1.03f,y-2.3f,x+6.11f,y+1.3f,0,7.5}; else o[0]={x-6.11f,y-1.3f,x+1.03f,y+2.3f,0,7.5}; return 1;
    case 'P': return 0;
    case 'C': case 'K':{float L=q.k=='C'?4.f:5.08f,T=q.k=='C'?2.5f:3.18f,h=q.k=='C'?5.5:5.84; float cx=x,cy=y; float s=P/2; if(a.d==0)cx+=s;if(a.d==2)cx-=s;if(a.d==1)cy+=s;if(a.d==3)cy-=s;
       if(a.d%2==0)o[0]={cx-L/2,cy-T/2,cx+L/2,cy+T/2,0,h}; else o[0]={cx-T/2,cy-L/2,cx+T/2,cy+L/2,0,h}; return 1;}
    default:{ float L=q.k=='R'?6.3f:q.k=='D'?3.8f:5.2f,D=q.k=='R'?2.5f:q.k=='D'?1.9f:2.7f;
       if(a.s==1){o[0]={x-1.25f,y-1.25f,x+1.25f,y+1.25f,0,10};return 1;}
       float cx=x,cy=y,s=a.s*P/2; if(a.d==0)cx+=s;if(a.d==2)cx-=s;if(a.d==1)cy+=s;if(a.d==3)cy-=s;
       if(a.d%2==0)o[0]={cx-L/2,cy-D/2,cx+L/2,cy+D/2,0,D}; else o[0]={cx-D/2,cy-L/2,cx+D/2,cy+L/2,0,D}; return 1;}
  }
}
double WFIX=40,WMM=.4,WSQ=1/300.; // price of a wire: for itself (two solder joints), per mm, per mm squared
double wcost(double mm){return WFIX+WMM*mm+WSQ*mm*mm;}
double HC[64][20];
double LAM=1; double GRPW=400, TOPW=200, TIGHT=80; // price of a torn group of headers, of a standing header, of one without room for the fingers
 int FREEZE=0;
// full evaluation; if out!=0 collects wires
struct Wire{int r1,c1,r2,c2,net;};
struct Node{int col;int rows[5];int nr;int cap;int rail;int full;}; // full: a row of the strip, for when all its holes hold a pin
int evalAll(St&s,vector<string>*msg=0,vector<Wire>*wo=0){
  static thread_local short occ[14][NC+2]; static thread_local signed char pinNet[14][NC+2]; // net or -2 none, -3-k NC
  memset(occ,-1,sizeof occ); memset(pinNet,-2,sizeof pinNet);
  double viol=0,extra=0; int rr[44],cc[44];
  static thread_local Rect rc[MAXP*3];int rp[MAXP*3];int nr=0;
  static thread_local bool blk[14][NC+2]; memset(blk,0,sizeof blk);
  for(int p=0;p<NP;p++){ int n=pinsOf(p,s.pl[p],rr,cc); if(n<0){viol+=500;continue;}
    const Part&q=parts[p];
    for(int i=0;i<n;i++){ if(occ[rr[i]][cc[i]]>=0){viol+=60;if(msg)msg->push_back("hole twice "+q.ref+"/"+parts[occ[rr[i]][cc[i]]].ref);} occ[rr[i]][cc[i]]=p; int nn=q.net[i]; pinNet[rr[i]][cc[i]]=nn<0?-3:nn; }
    if(strchr("RDE",q.k)&&s.pl[p].s>1){ static const int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1}; for(int k=1;k<s.pl[p].s;k++){int y=RY[(int)s.pl[p].r]+dy[(int)s.pl[p].d]*k,c=s.pl[p].c+dx[(int)s.pl[p].d]*k; if(y>=0&&y<20&&RofY[y]>=0&&c>0&&c<=NC)blk[RofY[y]][c]=1;}
       if(s.pl[p].s>4)extra+=1.5*(s.pl[p].s-4);}
    if(strchr("RDE",q.k)&&s.pl[p].s==1)extra+=5;
    if(q.k=='J'){ if(s.pl[p].s==0&&s.pl[p].c<2)viol+=80; if(s.pl[p].s==1){extra+=TOPW; int y=RY[(int)s.pl[p].r]+(s.pl[p].d==0?1:-1); if(y>=0&&y<20&&RofY[y]>=0)for(int c=s.pl[p].c;c<s.pl[p].c+q.n;c++)if(c>0&&c<=NC)blk[RofY[y]][c]=1;} else { int R=s.pl[p].d==0?1:12; for(int c=s.pl[p].c;c<s.pl[p].c+q.n;c++)blk[R][c]=1; } }
  }
  { auto pr=[&](int p,int q)->double{ double t=0; for(int i=0;i<s.nrc[p];i++)for(int j=0;j<s.nrc[q];j++){const Rect&a=s.rc[p][i],&b=s.rc[q][j];
      float ox=min(a.x1,b.x1)-max(a.x0,b.x0);if(ox<=.05)continue;float oy=min(a.y1,b.y1)-max(a.y0,b.y0); if(oy<=.05)continue;
      if(min(a.z1,b.z1)-max(a.z0,b.z0)<=-0.5)continue; t+=20+6*min(ox,oy)+min(40.f,ox*oy*.5f); if(msg)msg->push_back("overlap "+parts[p].ref+"/"+parts[q].ref);} return t;};
    if(!s.ovok||msg){ for(int p=0;p<NP;p++)s.nrc[p]=rectsOf(p,s.pl[p],s.rc[p]); s.ov=0; for(int p=0;p<NP;p++)for(int q=p+1;q<NP;q++)s.ov+=pr(p,q); s.ovok=true; memcpy(s.pp,s.pl,sizeof s.pl); }
    else for(int p=0;p<NP;p++)if(memcmp(&s.pp[p],&s.pl[p],sizeof(Pl))){ for(int q=0;q<NP;q++)if(q!=p)s.ov-=pr(p,q); s.nrc[p]=rectsOf(p,s.pl[p],s.rc[p]); s.pp[p]=s.pl[p]; for(int q=0;q<NP;q++)if(q!=p)s.ov+=pr(p,q); }
    if(s.ov<1e-3)s.ov=0; viol+=s.ov; }
  for(int r=0;r<14;r++)for(int c=1;c<=NC;c++)if(blk[r][c]&&occ[r][c]>=0){viol+=50;if(msg)msg->push_back("covered hole");}
  // mounting corner: no pins in col 1 on rows J..A edges handled by jst c>=2
  // rails: pins in rails must match
  static const int RI[4]={0,1,12,13};
  static thread_local vector<Node> nd[MAXN]; for(int i=0;i<NN;i++)nd[i].clear();
  for(int k=0;k<4;k++)for(int c=1;c<=NC;c++){int x=pinNet[RI[k]][c]; if(x!=-2&&x!=s.rail[k]){viol+=60;if(msg)msg->push_back("rail net");}}
  int cuts=0;
  for(int half=0;half<2;half++){int gl=0;for(int c=1;c<=NC;c++){
    const int out[2]={half?11:2,half?10:3}, in[3]={half?7:4,half?8:5,half?9:6};
    int no=-2,ni=-2;int ncO=0,ncI=0; bool bad=false;
    for(int r:out){int x=pinNet[r][c]; if(x==-2)continue; if(x==-3)ncO++; if(no==-2)no=x; else if(no!=x||x==-3)bad=true;}
    for(int r:in){int x=pinNet[r][c]; if(x==-2)continue; if(x==-3)ncI++; if(ni==-2)ni=x; else if(ni!=x||x==-3){bad=true;viol+=60;if(msg)msg->push_back(string("inner clash col ")+to_string(c)+(half?"bot":"top"));}}
    if(bad&&no!=-2){int a=pinNet[out[0]][c],b=pinNet[out[1]][c]; if(a!=-2&&b!=-2&&(a!=b||a==-3)){viol+=60;if(msg)msg->push_back(string("outer clash col ")+to_string(c)+(half?"bot":"top"));}}
    auto add=[&](int net,bool o,bool i){ if(net<0)return; Node n;n.col=c;n.nr=0;n.rail=-1; n.full=o?out[0]:in[0]; for(int r:in)if(i&&occ[r][c]>=0)n.full=r; for(int r:out)if(o&&occ[r][c]>=0)n.full=r; if(o)for(int r:out)if(occ[r][c]<0&&!blk[r][c])n.rows[n.nr++]=r; if(i)for(int r:in)if(occ[r][c]<0&&!blk[r][c])n.rows[n.nr++]=r; n.cap=n.nr; nd[net].push_back(n); };
    if(no!=-2&&ni!=-2){ if(no==ni&&no>=0){add(no,1,1);gl=-1;} else {cuts++;if(gl!=1)extra+=6;gl=1;add(no,1,0);add(ni,0,1);} }
    else if(no!=-2)add(no,1,1); else if(ni!=-2)add(ni,1,1);
  }}
  extra+=cuts*0.5;
  // rails as nodes
  for(int k=0;k<4;k++){ if(s.rail[k]<0)continue; Node n;n.rail=RI[k];n.cap=99;n.col=0;n.nr=0; nd[s.rail[k]].push_back(n);} 
  uint64_t railh[14]={0}; for(int k=0;k<4;k++){uint64_t h=7;for(int c=1;c<=NC;c++)h=(h^((occ[RI[k]][c]>=0||blk[RI[k]][c])?c+1:0))*1099511628211ull;railh[RI[k]]=h^(h>>31);}
  double wire=0;int nwires=0;
  for(int net=0;net<NN;net++){ auto&v=nd[net]; int m=v.size(); if(m<2){continue;}
    static thread_local double best[80];static thread_local int from[80];static thread_local bool in[80];static thread_local int br1[80],bc1[80],br2[80],bc2[80];
    uint64_t hsh=1469598103934665603ull; auto mix=[&](uint64_t x){hsh=(hsh^x)*1099511628211ull;hsh^=hsh>>29;};
    for(auto&q:v){mix(q.col*64+q.nr+1000*(q.rail+1));for(int i=0;i<q.nr;i++)mix(q.rows[i]); if(q.rail>=0)mix(railh[q.rail]);}
    if(!wo&&s.nh[net]==hsh){wire+=s.netc[net]*nw[net];extra+=s.nete[net];nwires+=s.nwn[net];continue;}
    double ex0=extra;int nw0=nwires;
    int nrail=0; for(int i=0;i<m;i++){best[i]=1e9;in[i]=false;from[i]=-1;if(v[i].rail>=0)nrail++; }
    auto dist=[&](int a,int b,int&r1,int&c1,int&r2,int&c2)->double{
      const Node&A=v[a],&B=v[b];
      if(A.rail>=0&&B.rail>=0){ int d=abs(RY[A.rail]-RY[B.rail]); r1=A.rail;r2=B.rail;c1=c2=1; return HC[0][d]; }

      const Node*N=&A,*R=&B;bool sw=false; if(A.rail>=0){N=&B;R=&A;sw=true;}
      if(R->rail>=0){ double bd=1e9; int br=-1,bc=0,ry=R->rail; for(int o=0;o<12;o++){ for(int sg=-1;sg<=1;sg+=2){int c=N->col+o*sg; if(c<1||c>NC||occ[ry][c]>=0||blk[ry][c])continue; if(!o&&sg>0)continue; if(N->nr==0){double d=HC[o][10]; if(d<bd){bd=d;br=N->full;bc=c;}} for(int i=0;i<N->nr;i++){double d=HC[o][abs(RY[N->rows[i]]-RY[ry])]; if(d<bd){bd=d;br=N->rows[i];bc=c;}}} if(bd<1e8&&HC[o+1][0]>bd)break; }
        if(!sw){r1=br;c1=N->col;r2=ry;c2=bc;}else{r2=br;c2=N->col;r1=ry;c1=bc;} return bd; }
      int dx=abs(A.col-B.col),bd=99; r1=A.nr?A.rows[0]:A.full;r2=B.nr?B.rows[0]:B.full; for(int i=0;i<A.nr;i++)for(int j=0;j<B.nr;j++){int d=abs(RY[A.rows[i]]-RY[B.rows[j]]);if(d<bd){bd=d;r1=A.rows[i];r2=B.rows[j];}} if(bd==99)bd=5; c1=A.col;c2=B.col; return HC[dx][bd]; };
    static thread_local int deg[80]; int cur=0; in[0]=true; for(int i=0;i<m;i++)deg[i]=0;
    double tot=0;
    for(int step=1;step<m;step++){
      for(int i=0;i<m;i++)if(!in[i]){int a,b,c,d;double w=dist(cur,i,a,b,c,d); if(w<best[i]){best[i]=w;from[i]=cur;br1[i]=a;bc1[i]=b;br2[i]=c;bc2[i]=d;}}
      int bi=-1; for(int i=0;i<m;i++)if(!in[i]&&(bi<0||best[i]<best[bi]))bi=i;
      in[bi]=true;deg[bi]++;deg[from[bi]]++;tot+=best[bi];nwires++; if(wo)wo->push_back({br1[bi],bc1[bi],br2[bi],bc2[bi],net}); cur=bi;
    }
    // several wires in one hole: no limit, each further one costs a little more; a hole with a pin only if it must be
    for(int i=0;i<m;i++)if(v[i].rail<0){int o=deg[i],h=v[i].nr; if(h==0)extra+=20*o; else for(int k=1;o>h*k;k++)extra+=3*k*min(h,o-h*k);}
    s.nh[net]=hsh;s.netc[net]=tot;s.nete[net]=extra-ex0;s.nwn[net]=nwires-nw0; wire+=tot*nw[net];
  }
  // C8 next to VDD/VSS of the MCP23017, encoder capacitors are weighted by their net
  { static int c8=-1; if(c8<0)for(int p=0;p<NP;p++)if(parts[p].ref=="C8")c8=p; int r2[44],c2[44]; if(pinsOf(c8,s.pl[c8],rr,cc)>0&&pinsOf(iMCP,s.pl[iMCP],r2,c2)>0){ double d=hypot(cc[0]-c2[8],RY[rr[0]]-RY[r2[8]])+hypot(cc[1]-c2[9],RY[rr[1]]-RY[r2[9]]); extra+=3*max(0.0,d-5);} }
  // the encoder capacitors sit directly at their pins of the ESP32 (connection table, group E)
  { static vector<pair<int,int>> ec; if(ec.empty())for(int p=0;p<NP;p++)if(parts[p].ref=="C11"||parts[p].ref=="C12"||parts[p].ref=="C13")for(int i=0;i<parts[iESP].n;i++)if(parts[iESP].net[i]==parts[p].net[0])ec.push_back({p,i});
    int r2[44],c2[44]; pinsOf(iESP,s.pl[iESP],r2,c2); for(auto&x:ec)if(pinsOf(x.first,s.pl[x.first],rr,cc)>0)extra+=6*max(0.0,hypot(cc[0]-c2[x.second],RY[rr[0]]-RY[r2[x.second]])-4); }
  // the mounting holes at the left corners stay free
  for(int p:S)for(int i=0;i<s.nrc[p];i++){const Rect&q=s.rc[p][i]; if(q.x0<-0.6&&((q.y1>3.2&&q.y0<9.5)||(q.y1>38.8&&q.y0<45.1)||(q.y1>21.5&&q.y0<26.8)))viol+=60;}
  // two free columns between two lying headers on the same edge, to get hold of the plug
  for(size_t i=0;i<J.size();i++)for(size_t j=i+1;j<J.size();j++){const Pl&a=s.pl[J[i]],&b=s.pl[J[j]]; if(a.s||b.s||a.d!=b.d)continue; int g=a.c<b.c?b.c-(a.c+parts[J[i]].n-1):a.c-(b.c+parts[J[j]].n-1); if(g<3){viol+=25+12*min(6,3-g);if(msg)msg->push_back("too close "+parts[J[i]].ref+"/"+parts[J[j]].ref);}}
  // a standing header: one row (2.5 mm) to the next standing header, the RTC and the ESP32 on its long sides, for the fingers
  for(int p:J)if(s.pl[p].s)for(int q=0;q<NP;q++){ if(q==p||!(q==iRTC||q==iESP||(parts[q].k=='J'&&s.pl[q].s)))continue; const Rect&A=s.rc[p][0],&B=s.rc[q][0];
    if(min(A.x1,B.x1)-max(A.x0,B.x0)>1&&max(A.y0,B.y0)-min(A.y1,B.y1)<2.4){ extra+=TIGHT; if(msg)msg->push_back("hard to grip "+parts[p].ref+" at "+parts[q].ref); } }
  // groups: headers with the same destination stand next to each other. Next to each other = at most 12 mm between the
  // bodies (the neighbor on the edge, or the one standing right behind it); per group the shortest tree that joins all
  { static vector<vector<int>> gr; static int pairs=0; if(gr.empty()){ map<int,vector<int>> m; for(int p:J)if(parts[p].grp>=0)m[parts[p].grp].push_back(p); if(parts[iX31].grp>=0)m[parts[iX31].grp].push_back(iX31); for(auto&x:m)if(x.second.size()>1)gr.push_back(x.second); pairs=gr.size();
      map<string,int> id; for(int p:J)id[parts[p].ref]=p; gr.push_back({id["X7"],id["X8"]}); gr.push_back({id["X12"],id["X13"]}); } // the two probes and the two level sensors, for a tenth of the price
    int gi=-1;
    for(auto&v:gr){ double w=++gi<pairs?GRPW:GRPW/10; int m=v.size(); double b[16]; bool in[16]={0}; for(int i=0;i<m;i++)b[i]=1e9; int cur=0; in[0]=true;
      for(int k=1;k<m;k++){ int bi=-1; for(int i=0;i<m;i++)if(!in[i]){ const Rect&A=s.rc[v[cur]][0],&B=s.rc[v[i]][0]; double gx=max(0.f,max(A.x0,B.x0)-min(A.x1,B.x1)),gy=max(0.f,max(A.y0,B.y0)-min(A.y1,B.y1)); b[i]=min(b[i],hypot(gx,gy)); if(bi<0||b[i]<b[bi])bi=i; }
        in[bi]=true;cur=bi; if(b[bi]>12){ extra+=w*(1+(b[bi]-12)/40); if(msg)msg->push_back("group torn at "+parts[v[bi]].ref+" "+to_string((int)b[bi])+" mm"); } } } }
  // rows of JST must be on the edge rows, checked by construction
  s.wire=wire;s.viol=viol;s.nw=nwires;s.cost=wire+extra+LAM*viol;
  return 0;
}
int clampi(int v,int a,int b){return v<a?a:v>b?b:v;}
void randSmall(St&s,int p){ const Part&q=parts[p];Pl&a=s.pl[p]; 
  if(q.k=='T'||q.k=='P'){a.r=rg.i(14);a.c=1+rg.i(NC);a.d=rg.i(2)*2;a.s=0;return;}
  a.r=rg.i(14);a.c=1+rg.i(NC);a.d=rg.i(4); if(q.k=='C'||q.k=='K')a.s=1; else {int t=rg.i(10);a.s=t<2?1:t<6?3:t<9?4:5;} }
vector<pair<int,int>> netPins[MAXN];
bool holeOf(St&s,int p,int pin,int&r,int&c){int rr[44],cc[44];if(parts[p].k=='X'){r=parts[p].net[pin]==nGND?1:12;c=1;return true;}int n=pinsOf(p,s.pl[p],rr,cc);if(n<0)return false;r=rr[pin];c=cc[pin];return true;}
void guided(St&s,int p){ // put one pin into the strip of another pin of its net
  const Part&q=parts[p];Pl&a=s.pl[p]; int pi=rg.i(q.n);int net=q.net[pi]; if(net<0){randSmall(s,p);return;}
  auto&v=netPins[net]; auto x=v[rg.i(v.size())]; if(x.first==p){randSmall(s,p);return;} int r,c; if(!holeOf(s,x.first,x.second,r,c)){randSmall(s,p);return;}
  if(rg.i(6)==0)c+=rg.i(5)-2;
  int nr; if(r<=1||r>=12){nr=r;c=1+rg.i(NC);} else nr=(r<=6)?2+rg.i(5):7+rg.i(5);
  for(int t=0;t<12;t++){ Pl b; b.d=q.k=='T'?rg.i(2)*2:rg.i(4); int z=rg.i(10); b.s=(q.k=='C'||q.k=='K')?1:q.k=='P'?0:q.k=='T'?0:(z<2?1:z<6?3:z<9?4:5); b.r=nr;b.c=c;
    if(q.k=='P'){if(c<1||c>NC)return;a=b;return;}
    if(q.k=='T'){b.c=b.d==0?c-pi:c+pi;} else if(pi==1){static const int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};int y=RY[nr]-dy[(int)b.d]*b.s;if(y<0||y>19||RofY[y]<0)continue;b.r=RofY[y];b.c=c-dx[(int)b.d]*b.s;}
    int rr[44],cc[44]; if(b.c>=1&&b.c<=NC&&pinsOf(p,b,rr,cc)>0){a=b;return;} }
}
void jstEdge(St&s,int p,int side,int c){Pl&a=s.pl[p];a.s=0;a.d=side?2:0;a.r=side?11:2;a.c=clampi(c,2,41-parts[p].n);}
void move(St&s){ int t=rg.i(1000);
  if(t<330){guided(s,S[rg.i(S.size())]);}
  else if(t<380){randSmall(s,S[rg.i(S.size())]);}
  else if(t<600){int p=S[rg.i(S.size())];Pl&a=s.pl[p]; int z=rg.i(5); if(z==0)a.c=clampi(a.c+(rg.i(2)?1:-1),1,NC); else if(z==1)a.r=clampi(a.r+(rg.i(2)?1:-1),0,13); else if(z==2)a.d=parts[p].k=='T'?2-a.d:rg.i(4); else if(z==3&&strchr("RDE",parts[p].k)){int w=rg.i(4);a.s=w==0?1:2+w;} else {a.c=clampi(a.c+rg.i(9)-4,1,NC);a.r=clampi(a.r+rg.i(5)-2,0,13);} }
  else if(t<640){int p=S[rg.i(S.size())],q=S[rg.i(S.size())]; if(parts[p].k==parts[q].k)swap(s.pl[p],s.pl[q]);}
  else if(FREEZE){guided(s,S[rg.i(S.size())]);}
  else if(t<700){int p=J[rg.i(J.size())];int d=rg.i(3)?1:1+rg.i(4);if(rg.i(2))d=-d; if(s.pl[p].s==0)jstEdge(s,p,s.pl[p].d==2,s.pl[p].c+d); else s.pl[p].c=clampi(s.pl[p].c+d,1,42-parts[p].n);}
  else if(t<740){int p=J[rg.i(J.size())],q=J[rg.i(J.size())]; if(p==q)return; Pl a=s.pl[p],b=s.pl[q]; // swap places
     int d=parts[p].n-parts[q].n; auto setp=[&](int x,Pl y,int off){ if(y.s==0)jstEdge(s,x,y.d==2,y.c+off); else {s.pl[x]=y;s.pl[x].c=clampi(y.c+off,1,42-parts[x].n);} };
     int o1=rg.i(2)?-d:0,o2=rg.i(2)?d:0; setp(p,b,o1); setp(q,a,o2);}
  else if(t<790){ // swap neighbours on an edge, keeping the space they use together
     int p=J[rg.i(J.size())]; if(s.pl[p].s)return; int q=-1; for(int x:J)if(x!=p&&!s.pl[x].s&&s.pl[x].d==s.pl[p].d&&s.pl[x].c>s.pl[p].c&&(q<0||s.pl[x].c<s.pl[q].c))q=x; if(q<0)return; int a=s.pl[p].c,e=s.pl[q].c+parts[q].n; int sd=s.pl[p].d==2; jstEdge(s,q,sd,a); jstEdge(s,p,sd,e-parts[p].n);}
  else if(t<810){ // relocate, pushing the others
     int p=J[rg.i(J.size())]; if(s.pl[p].s)return; int sd=rg.i(2),c=2+rg.i(38),old=s.pl[p].c,od=s.pl[p].d==2,n=parts[p].n+2; for(int x:J)if(x!=p&&!s.pl[x].s&&(s.pl[x].d==2)==od&&s.pl[x].c>old)s.pl[x].c-=n; for(int x:J)if(x!=p&&!s.pl[x].s&&(s.pl[x].d==2)==sd&&s.pl[x].c>=c)jstEdge(s,x,sd,s.pl[x].c+n); jstEdge(s,p,sd,c);}
  else if(t<850){ // shift a whole column range by one
     int a=1+rg.i(41),b=a+rg.i(42-a),d=rg.i(2)?1:-1,h=rg.i(3); int rr[44],cc[44]; for(int p=0;p<NP;p++){ if(p==iESP||p==iX31)continue; int n=pinsOf(p,s.pl[p],rr,cc); if(n<0)continue; bool ok=true; for(int i=0;i<n;i++)if(cc[i]<a||cc[i]>b||(h==1&&rr[i]>6)||(h==2&&rr[i]<7))ok=false; if(ok){ s.pl[p].c=clampi(s.pl[p].c+d,1,NC); if(parts[p].k=='J'&&!s.pl[p].s)jstEdge(s,p,s.pl[p].d==2,s.pl[p].c);} } }
  else if(t<880){Pl&a=s.pl[iMCP];a.c=clampi(a.c+(rg.i(3)?(rg.i(2)?1:-1):rg.i(15)-7),1,26);}
  else if(t<885){s.pl[iMCP].d=2-s.pl[iMCP].d;}
  else if(t<920){Pl&a=s.pl[iRTC];int z=rg.i(4); if(z<2)a.c=clampi(a.c+rg.i(5)-2,1,36); else if(z==2)a.c=1+rg.i(36); else {a.r=4+rg.i(6);a.d=rg.i(2)*2;}}
  else if(t<950){ // edge <-> standing
     int p=J[rg.i(J.size())]; if(s.pl[p].s){ if(rg.i(3)==0)jstEdge(s,p,rg.i(2),2+rg.i(38)); else {s.pl[p].r=4+rg.i(6);s.pl[p].d=rg.i(2)*2;s.pl[p].c=clampi(s.pl[p].c+rg.i(9)-4,1,42-parts[p].n);} } else if(rg.i(2)){ s.pl[p].s=1;s.pl[p].r=4+rg.i(6);s.pl[p].d=rg.i(2)*2;s.pl[p].c=1+rg.i(41-parts[p].n);} }
  else if(t<960){ // swap a standing one with one on the edge
     int p=-1,q=-1; for(int k=0;k<30;k++){int x=J[rg.i(J.size())]; if(s.pl[x].s)p=x; else q=x;} if(p<0||q<0)return; Pl a=s.pl[p],b=s.pl[q]; s.pl[q]=a; s.pl[q].c=clampi(a.c,1,42-parts[q].n); jstEdge(s,p,b.d==2,b.c); }
  else if(t<963){int k=rg.i(2)*3; int o[3]={nGND,n33,n5}; s.rail[k]=o[rg.i(3)];}
  else guided(s,S[rg.i(S.size())]);
}
void normEdges(St&s){ // keep the minimum gap: push to the right, then back from the right end
  for(int side=0;side<2;side++){ int v[20],m=0; for(int p:J)if(!s.pl[p].s&&(s.pl[p].d==2)==side)v[m++]=p; sort(v,v+m,[&](int a,int b){return s.pl[a].c<s.pl[b].c||(s.pl[a].c==s.pl[b].c&&a<b);});
    int lo=2; for(int i=0;i<m;i++){ if(s.pl[v[i]].c<lo)s.pl[v[i]].c=lo; lo=s.pl[v[i]].c+parts[v[i]].n+2; }
    int hi=40; for(int i=m-1;i>=0;i--){ int e=hi-parts[v[i]].n+1; if(s.pl[v[i]].c>e)s.pl[v[i]].c=e; hi=s.pl[v[i]].c-3; } } }
void save(const St&s,string f){ofstream o(f); for(int p=0;p<NP;p++)o<<parts[p].ref<<" "<<(int)s.pl[p].r<<" "<<(int)s.pl[p].c<<" "<<(int)s.pl[p].d<<" "<<(int)s.pl[p].s<<"\n"; o<<"RAIL";for(int k=0;k<4;k++)o<<" "<<(int)s.rail[k];o<<"\n";}
bool load(St&s,string f){ifstream i(f);if(!i)return false;string r;map<string,int> m;for(int p=0;p<NP;p++)m[parts[p].ref]=p;while(i>>r){int a,b,c,d;i>>a>>b>>c>>d; if(r=="RAIL"){s.rail[0]=a;s.rail[1]=b;s.rail[2]=c;s.rail[3]=d;}else if(m.count(r))s.pl[m[r]]={(signed char)a,(signed char)b,(signed char)c,(signed char)d};}return true;}
int main(int ac,char**av){ string netfile=av[1]; ac--;av++;
  for(int i=0;i<20;i++)RofY[i]=-1; for(int i=0;i<14;i++)RofY[RY[i]]=i;
  ifstream f(netfile);f>>NN;nets.resize(NN);for(auto&x:nets)f>>x;f>>NP;parts.resize(NP);for(auto&p:parts){f>>p.ref>>p.k>>p.n>>p.grp;p.net.resize(p.n);for(int&x:p.net)f>>x;}
  nw.assign(NN,1);
  for(int i=0;i<NN;i++){if(nets[i]=="GND")nGND=i;if(nets[i]=="+5V")n5=i;if(nets[i]=="+3V3")n33=i; if(nets[i]=="ENC_A"||nets[i]=="ENC_B"||nets[i]=="ENC_S")nw[i]=1.5;}
  for(int p=0;p<NP;p++){char k=parts[p].k; if(k=='J')J.push_back(p);else if(k=='M')iMCP=p;else if(k=='U')iRTC=p;else if(k=='S')iESP=p;else if(k=='X')iX31=p;else S.push_back(p); for(int i=0;i<parts[p].n;i++)if(parts[p].net[i]>=0)netPins[parts[p].net[i]].push_back({p,i});}
  int seed=atoi(av[1]);double iters=atof(av[2]);string out=av[3];double T0=ac>4?atof(av[4]):80; rg.s=seed*7919ull+12345; for(int i=0;i<20;i++)rg.n();
  for(int a=0;a<64;a++)for(int b=0;b<20;b++)HC[a][b]=wcost(P*hypot(a,b));
  St s; memset(&s,0,sizeof s); s.rail[0]=n33;s.rail[1]=nGND;s.rail[2]=n5;s.rail[3]=nGND;
  s.pl[iMCP]={7,20,0,0};s.pl[iRTC]={5,4,0,0};s.pl[iESP]={2,42,0,0}; int ct=2,cb=2; for(int p:J){ if(ct<cb){jstEdge(s,p,0,ct);ct+=parts[p].n+2;}else{jstEdge(s,p,1,cb);cb+=parts[p].n+2;} } for(int p:S)randSmall(s,p);
  bool init=ac>5&&load(s,av[5]); if(ac>6)FREEZE=atoi(av[6]);
  if(iters<1){LAM=1;vector<string> m;vector<Wire> w;evalAll(s,&m,&w); double L=0;for(auto&x:w)L+=P*hypot(x.c1-x.c2,RY[x.r1]-RY[x.r2]); fprintf(stderr,"cost %.0f viol %.0f wires %d len %.0f\n",s.cost,s.viol,s.nw,L);for(auto&x:m)fprintf(stderr,"  %s\n",x.c_str()); for(auto&x:w)printf("%s %c%d %c%d %.1f\n",nets[x.net].c_str(),RN[x.r1],x.c1,RN[x.r2],x.c2,P*hypot(x.c1-x.c2,RY[x.r1]-RY[x.r2]));return 0;}
  LAM=init?4:.5; double L0=LAM; if(!FREEZE)normEdges(s); evalAll(s); St best=s; double bc=1e18; double T1=.8;
  for(double it=0;it<iters;it++){ double fr=it/iters; double T=T0*pow(T1/T0,fr); if(fmod(it,2000)==0){LAM=L0+(8-L0)*fr; evalAll(s);} 
    St n=s; move(n); if(!FREEZE)normEdges(n); evalAll(n); double d=n.cost-s.cost; if(d<=0||rg.u()<exp(-d/T)){s=n; if(s.viol==0&&s.cost<bc){bc=s.cost;best=s;}} }
  if(bc>1e17)best=s; save(best,out); evalAll(best); printf("%d cost %.0f viol %.0f wires %d wirecost %.0f\n",seed,best.cost,best.viol,best.nw,best.wire);
}
