// WHAT EVERY MEDIUM SHARES. A medium is a set of two-color parts and a set of rules. Each part is color A (1) or color B (0).
// An A rule lists some parts and says "these may not all be A". A B rule says "these may not all be B".
// A broken rule pulls every one of its parts toward flipping. A rule that is one part away from breaking holds that part in place.
// Each medium file keeps every part's net pull exact after each flip, in its own way. The morphoscope in recoil.h reads the pulls.
#ifndef MEDIUM_H
#define MEDIUM_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/wait.h>
typedef uint64_t u64;
#define MAXN 192    // the most parts a medium may have
#define NDIALS 8

static inline double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
// repeatable numbers, used only to pick a start (and by the standard random search), never while a morphoscope runs
static u64 rs[4];static inline u64 rotl(u64 x,int k){return x<<k|x>>(64-k);}
static inline u64 rnd(void){u64 r=rotl(rs[1]*5,7)*9,t=rs[1]<<17;rs[2]^=rs[0];rs[3]^=rs[1];rs[1]^=rs[2];rs[0]^=rs[3];rs[2]^=t;rs[3]=rotl(rs[3],45);return r;}
static inline void seed(u64 s){for(int i=0;i<4;i++){s+=0x9E3779B97F4A7C15ULL;u64 z=s;z=(z^z>>30)*0xBF58476D1CE4E5B9ULL;z=(z^z>>27)*0x94D049BB133111EBULL;rs[i]=z^z>>31;}}
static inline double ur(void){return (rnd()>>11)*0x1p-53;}
static inline u64 hsh(u64 a,u64 b,u64 c){u64 k=(a*0x9E3779B97F4A7C15ULL)^(b*0xC2B2AE3D27D4EB4FULL)^(c*0x165667B19E3779F9ULL);k^=k>>29;k*=0xBF58476D1CE4E5B9ULL;return k^k>>32;}

// A setting is one line of a config file: a name, a kind and its dials. recoil.h lists the dials of each kind.
enum{RECOIL,ANNEAL,PROBSAT};
typedef struct{char name[64];int kind;double D[NDIALS];}Setting;
// The weight of a B rule sits in a different place for each kind. A dial left at 0 means 1.
static inline double weight_of_a_B_rule(const Setting*e){double w=e->kind==RECOIL?e->D[6]:e->kind==ANNEAL?e->D[3]:1;return w>0?w:1;}

// What is recorded while a run goes. Recording changes nothing about a run.
typedef struct{double t0,limit;long most,tick;int closest;long one,two;u64 seen[4096];double*live;}Watch;

// What the program needs from a medium.
typedef struct{
  int size_A,size_B;                                  // no size_A points all A, no size_B points all B
  const char*missing;                                 // why this build has no such medium, or 0
  void*(*make)(int q);                                // the parts and rules for q+1 points, q prime
  void(*describe)(void*,FILE*);                       // one line about the medium
  const char*(*cannot)(const Setting*);               // why this medium can't run a setting, or 0
  int(*run)(void*,const Setting*,long start,double seconds,long most_flips,Watch*,double*live);  // 1 = no rule is broken. most_flips 0 = no such limit
  int(*color)(void*,int cross_ratio);                 // 1 = A, 0 = B
  long(*flips)(void*);
  int(*recount)(void*);                               // broken rules counted again the slow way. A medium with no slow count leaves this empty
}Puzzle;
extern const Puzzle PUZZLE_6_6,PUZZLE_5_7;
#endif
