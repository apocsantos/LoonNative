#include "engine.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <climits>
#include <cstdlib>
#include <new>
#include <vector>
// Board: ten bits per row, y=0 at the floor. No heap per search node.
using Board = std::array<uint16_t,20>;
struct Shape { int x[4], y[4]; };
static constexpr Shape shapes[] = {
 {{0,1,2,3},{0,0,0,0}}, // I
 {{0,1,0,1},{0,0,1,1}}, // O
 {{0,1,2,1},{0,0,0,1}}, // T
 {{0,1,1,2},{0,0,1,1}}, // S
 {{1,2,0,1},{0,0,1,1}}, // Z
 {{0,0,1,2},{1,0,0,0}}, // J
 {{2,0,1,2},{1,0,0,0}}  // L
};
static constexpr int sequence[] = {1,1,2,0,6,3};
// Rotate and normalize to the lower-left corner; duplicate rotations are
// removed by comparing the four occupied coordinates as a bit mask.
static Shape rotate(Shape s) {
 for(int i=0;i<4;i++){int x=s.x[i];s.x[i]=-s.y[i];s.y[i]=x;}
 int a=*std::min_element(s.x,s.x+4),b=*std::min_element(s.y,s.y+4);
 for(int i=0;i<4;i++){s.x[i]-=a;s.y[i]-=b;} return s;
}
static unsigned mask(const Shape& s){unsigned m=0;for(int i=0;i<4;i++)m|=1u<<(s.y[i]*4+s.x[i]);return m;}
static bool fits(const Board& b,const Shape& s,int x,int y){
 for(int i=0;i<4;i++){int a=x+s.x[i],z=y+s.y[i];if(a<0||a>=10||z<0||z>=20||(b[z]&(1u<<a)))return false;}return true;
}
// Hard-drop only: no lateral movement after descent, no wall kicks or hold.
static bool place(Board& b,const Shape& s,int x,int& lines){
 int y=20-*std::max_element(s.y,s.y+4)-1;
 if(!fits(b,s,x,y))return false;
 while(fits(b,s,x,y-1))--y;
 for(int i=0;i<4;i++)b[y+s.y[i]]|=uint16_t(1u<<(x+s.x[i]));
 int w=0;lines=0;for(int r=0;r<20;r++){if(b[r]==1023)++lines;else b[w++]=b[r];}
 while(w<20)b[w++]=0;
 return true;
}
// Integer evaluation is deterministic across implementations. Reward lines;
// penalize holes, height and roughness. This is not a learned policy.
static int evaluate(const Board& b){int h[10]={},holes=0,height=0,rough=0;
 for(int x=0;x<10;x++){bool seen=false;for(int y=19;y>=0;y--){if(b[y]&(1u<<x)){if(!seen)h[x]=y+1;seen=true;}else if(seen)++holes;}height+=h[x];if(x)rough+=std::abs(h[x]-h[x-1]);}
 return -5*height-18*holes-3*rough;
}
// Bounded direct-mapped transposition table. Full board + ply checked, so
// hash collisions can only reduce hit rate, never change the answer.
struct Entry {Board b{};uint32_t ply=0;int value=0;bool valid=false;};
struct Search {
 uint32_t depth;uint64_t nodes=0,hits=0;std::vector<Entry> table;
 explicit Search(uint32_t d):depth(d){
#ifdef CACHE
 table.resize(1u<<15);
#endif
 }
 int visit(const Board& b,uint32_t ply){
 ++nodes;if(ply==depth)return evaluate(b);
 Entry* e=nullptr;
 if(!table.empty()){uint64_t h=1469598103934665603ULL;for(auto r:b)h=(h^r)*1099511628211ULL;h=(h^ply)*1099511628211ULL;e=&table[h&(table.size()-1)];if(e->valid&&e->ply==ply&&e->b==b){++hits;return e->value;}}
 int best=INT_MIN/2;Shape s=shapes[sequence[ply]];unsigned seen[4]={};
 for(int r=0;r<4;r++,s=rotate(s)){unsigned m=mask(s);bool duplicate=false;for(int j=0;j<r;j++)if(seen[j]==m)duplicate=true;seen[r]=m;if(duplicate)continue;
 for(int x=0;x<10;x++){Board next=b;int lines;if(place(next,s,x,lines))best=std::max(best,100*lines+visit(next,ply+1));}}
 // Cache only the exact value of this state. No pruning or altered scoring.
 if(e)*e=Entry{b,ply,best,true};
 return best;
 }
};
extern "C" uint32_t ese_abi(){return 1;}
extern "C" int ese_search(uint32_t depth,int32_t* score,uint64_t* nodes,uint64_t* hits){
 if(!score||!nodes||!hits||depth<1||depth>5)return 2;
 try{Board b{};b[0]=0b1110111111;b[1]=0b0010110111;b[2]=0b0000010001;
 Search s(depth);*score=s.visit(b,0);*nodes=s.nodes;*hits=s.hits;return 0;}catch(...){return 3;}
}
