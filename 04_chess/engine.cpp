#include "engine.h"
#include <array>
#include <algorithm>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
// Board: a1=0, h8=63; positive pieces white, negative black.
// Pawn=1, knight=2, bishop=3, rook=4, queen=5, king=6.
struct Pos { std::array<int,64> b{}; int side=1, rights=0, ep=-1; };
struct Move { int from,to,promo=0; };
static bool inside(int f,int r){return f>=0&&f<8&&r>=0&&r<8;}
static bool parse(const char* fen,Pos& p){
 if(!fen||std::strlen(fen)>128)return false;
 std::istringstream in(fen);std::string board,side,rights,ep;
 if(!(in>>board>>side>>rights>>ep))return false;
 int r=7,f=0,k[2]={0,0}; const std::string pieces=" PNBRQK";
 for(char c:board){if(c=='/'){if(f!=8||r==0)return false;--r;f=0;continue;}
  if(c>='1'&&c<='8'){f+=c-'0';if(f>8)return false;continue;}
  bool white=c>='A'&&c<='Z'; char u=white?c:char(c-'a'+'A'); auto t=pieces.find(u);
  if(t==std::string::npos||t==0||f>=8)return false;
  if(t==1&&(r==0||r==7))return false;
  p.b[r*8+f++]=white?int(t):-int(t);if(t==6)++k[white?0:1];
 }
 if(r!=0||f!=8||k[0]!=1||k[1]!=1||(side!="w"&&side!="b"))return false;
 p.side=side=="w"?1:-1; if(rights!="-")for(char c:rights){auto i=std::string("KQkq").find(c);if(i==std::string::npos)return false;p.rights|=1<<i;}
 if(ep!="-"){if(ep.size()!=2||ep[0]<'a'||ep[0]>'h'||ep[1]!=(p.side==1?'6':'3'))return false;p.ep=(ep[1]-'1')*8+ep[0]-'a';if(p.b[p.ep]||p.b[p.ep-8*p.side]!=-p.side)return false;}
 return true;
}
static constexpr int dirs[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};
static constexpr int knights[8][2]={{1,2},{2,1},{-1,2},{-2,1},{1,-2},{2,-1},{-1,-2},{-2,-1}};
// Attack detection independent of move generation: used for king safety.
static bool attacked(const Pos& p,int sq,int by){int f=sq%8,r=sq/8;
 for(int dx:{-1,1})if(inside(f+dx,r-by)&&p.b[(r-by)*8+f+dx]==by)return true;
 for(auto& d:knights)if(inside(f+d[0],r+d[1])&&p.b[(r+d[1])*8+f+d[0]]==2*by)return true;
 for(int i=0;i<8;i++)for(int n=1;n<8;n++){int x=f+dirs[i][0]*n,y=r+dirs[i][1]*n;if(!inside(x,y))break;int t=p.b[y*8+x];if(!t)continue;
  if(t==by*5||t==by*(i<4?4:3)||(n==1&&t==by*6))return true;break;}
 return false;
}
static bool check(const Pos& p,int side){for(int i=0;i<64;i++)if(p.b[i]==6*side)return attacked(p,i,-side);return true;}
static Pos apply(Pos p,Move m){int t=p.b[m.from],s=p.side;int oldep=p.ep;p.ep=-1;
 if(abs(t)==1&&m.to==oldep&&!p.b[m.to])p.b[m.to-8*s]=0;
 if(abs(t)==1&&abs(m.to-m.from)==16)p.ep=(m.to+m.from)/2;
 if(abs(t)==6){p.rights&=s==1?12:3;if(abs(m.to-m.from)==2){int rook=m.to>m.from?m.from+3:m.from-4;int dst=(m.to+m.from)/2;p.b[dst]=p.b[rook];p.b[rook]=0;}}
 for(int sq:{m.from,m.to}){if(sq==7)p.rights&=~1;if(sq==0)p.rights&=~2;if(sq==63)p.rights&=~4;if(sq==56)p.rights&=~8;}
 p.b[m.from]=0;p.b[m.to]=m.promo?s*m.promo:t;p.side=-s;return p;}
// Generate pseudo-legal moves then reject any exposing own king.
static std::vector<Move> moves(const Pos& p){std::vector<Move> v;v.reserve(64);int s=p.side;
 auto add=[&](int a,int b,int promo=0){if(p.b[b]*s>0||abs(p.b[b])==6)return;Move m{a,b,promo};if(!check(apply(p,m),s))v.push_back(m);};
 for(int a=0;a<64;a++){int t=p.b[a]*s;if(t<=0)continue;int f=a%8,r=a/8;
  if(t==1){auto pawn=[&](int b){if(b/8==0||b/8==7){for(int q:{5,4,3,2})add(a,b,q);}else add(a,b);};
   if(inside(f,r+s)&&!p.b[a+8*s]){pawn(a+8*s);if(r==(s==1?1:6)&&!p.b[a+16*s])add(a,a+16*s);}
   for(int dx:{-1,1})if(inside(f+dx,r+s)){int b=a+8*s+dx;if(p.b[b]*s<0||b==p.ep)pawn(b);}continue;}
  if(t==2){for(auto& d:knights)if(inside(f+d[0],r+d[1]))add(a,(r+d[1])*8+f+d[0]);continue;}
  for(int i=0;i<8;i++){if((t==3&&i<4)||(t==4&&i>=4))continue;for(int n=1;n<=(t==6?1:7);n++){int x=f+dirs[i][0]*n,y=r+dirs[i][1]*n;if(!inside(x,y))break;int b=y*8+x;add(a,b);if(p.b[b])break;}}
  if(t==6&&a==(s==1?4:60)&&!check(p,s)){
   int shift=s==1?0:2;
   if((p.rights&(1<<shift))&&p.b[a+3]==4*s&&!p.b[a+1]&&!p.b[a+2]&&!attacked(p,a+1,-s))add(a,a+2);
   if((p.rights&(2<<shift))&&p.b[a-4]==4*s&&!p.b[a-1]&&!p.b[a-2]&&!p.b[a-3]&&!attacked(p,a-1,-s))add(a,a-2);
  }
 }return v;}
static int eval(const Pos& p){static const int val[]={0,100,320,330,500,900,0};int x=0;for(int t:p.b)x+=(t>0?1:-1)*val[abs(t)];return x*p.side;}
// Both variants share exactly the same rules and evaluation. Alpha-beta only
// removes branches unable to change the minimax score. No approximate pruning.
static int search(const Pos& p,int depth,int alpha,int beta,int ply,uint64_t& nodes){++nodes;auto v=moves(p);if(v.empty())return check(p,p.side)?-30000+ply:0;if(depth==0)return eval(p);
#ifdef PRUNE
 std::stable_sort(v.begin(),v.end(),[&](Move a,Move b){return abs(p.b[a.to])+a.promo>abs(p.b[b.to])+b.promo;});
#endif
 int best=-32000;for(Move m:v){int score=-search(apply(p,m),depth-1,-beta,-alpha,ply+1,nodes);best=std::max(best,score);
#ifdef PRUNE
 alpha=std::max(alpha,score);if(alpha>=beta)break;
#endif
 }return best;}
static uint64_t perft(const Pos& p,int depth){if(!depth)return 1;uint64_t n=0;for(auto m:moves(p))n+=perft(apply(p,m),depth-1);return n;}
extern "C" uint64_t ese_perft(const char* fen,int d){try{Pos p;if(d<0||d>4||!parse(fen,p))return UINT64_MAX;return perft(p,d);}catch(...){return UINT64_MAX;}}
extern "C" int ese_search(const char* fen,int d,ese_result* out){try{Pos p;if(!out||d<1||d>5||!parse(fen,p))return 1;*out={};auto v=moves(p);out->nodes=1;out->score=-32000;if(v.empty()){out->score=check(p,p.side)?-30000:0;return 0;}for(auto m:v){int score=-search(apply(p,m),d-1,-32000,32000,1,out->nodes);if(score>out->score){out->score=score;out->move[0]='a'+m.from%8;out->move[1]='1'+m.from/8;out->move[2]='a'+m.to%8;out->move[3]='1'+m.to/8;out->move[4]=m.promo?"  nbrq"[m.promo]:0;out->move[5]=0;}}return 0;}catch(...){return 2;}}
