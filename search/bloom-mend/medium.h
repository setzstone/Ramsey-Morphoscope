// THE MEDIUM: a set of two-color parts and a set of rules. Each rule lists some parts and says "these may not all match".
// A broken rule pulls every one of its parts toward flipping. A rule that is one part away from breaking holds that part in place.
// flip() keeps every part's net pull exact. It is the only slow step.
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
#ifdef __AVX512F__
#include <immintrin.h>
#endif
typedef uint64_t u64;
typedef u64 v8 __attribute__((vector_size(64)));
#define MAXN 192
typedef struct{u64 m[3];float w;int pos;}Rule;            // parts in the rule, its extra pressure, its place in the broken list
typedef struct{
  int q,n;long m;                                         // field size, number of parts, number of rules
  int*id,*ex;                                             // which part colors each cross-ratio
  Rule*R;unsigned char*size;long M;int W,lo[17];          // rules sorted by size, padded to blocks of 512
  v8*A,*B;                                                // which rules hold each part; bit-sliced count of 1s per rule
  u64 S[3];                                               // the state: one bit per part
  float base[MAXN];                                       // net pull on each part, counting each rule once
  float extra[MAXN];                                      // the same, from built-up pressure only
  int*broken,nb;                                          // rules broken right now
  long flips;
}Medium;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
// repeatable numbers, used only to pick a start, never while a morphoscope runs
static u64 rs[4];static inline u64 rotl(u64 x,int k){return x<<k|x>>(64-k);}
static inline u64 rnd(void){u64 r=rotl(rs[1]*5,7)*9,t=rs[1]<<17;rs[2]^=rs[0];rs[3]^=rs[1];rs[1]^=rs[2];rs[0]^=rs[3];rs[2]^=t;rs[3]=rotl(rs[3],45);return r;}
static void seed(u64 s){for(int i=0;i<4;i++){s+=0x9E3779B97F4A7C15ULL;u64 z=s;z=(z^z>>30)*0xBF58476D1CE4E5B9ULL;z=(z^z>>27)*0x94D049BB133111EBULL;rs[i]=z^z>>31;}}
static inline int ones(const u64*t){return __builtin_popcountll(t[0])+__builtin_popcountll(t[1])+__builtin_popcountll(t[2]);}
#define EACH(t,j) for(int _k=0;_k<3;_k++)for(u64 _t=(t)[_k];_t;_t&=_t-1)for(int j=__builtin_ctzll(_t)+64*_k,_o=1;_o;_o=0)
static void*big(size_t b){void*p=aligned_alloc(2<<20,(b+(2<<20)-1)/(2<<20)*(2<<20));madvise(p,b,MADV_HUGEPAGE);memset(p,0,b);return p;}

static Medium*load(int q){char fn[64];snprintf(fn,64,"wide_%d%s.bin",q,getenv("SYM")?getenv("SYM"):"");FILE*f=fopen(fn,"rb");if(!f){fprintf(stderr,"%s is missing. Run: ./build %d\n",fn,q);exit(1);}
  Medium*d=calloc(1,sizeof*d);size_t ok=fread(&d->q,4,1,f);ok+=fread(&d->n,4,1,f);ok+=fread(&d->m,8,1,f);u64*r=malloc(24*d->m);ok+=fread(r,24,d->m,f);d->id=malloc(8*q);d->ex=malloc(32);ok+=fread(d->id,4,2*q,f);ok+=fread(d->ex,4,8,f);fclose(f);
  if(ok!=(size_t)(3+d->m+2*q+8)||d->n>MAXN){fprintf(stderr,"%s is damaged\n",fn);exit(1);}
  long c[16]={0};for(long i=0;i<d->m;i++)c[ones(r+3*i)]++;int W=0;for(int k=0;k<16;k++){d->lo[k]=W;W+=(c[k]+511)/512;}d->lo[16]=W;d->W=W;d->M=512L*W;
  d->R=big(d->M*sizeof(Rule));d->size=calloc(d->M,1);d->broken=malloc(4*d->M);d->A=big(64L*W*d->n);d->B=big(256L*W);long at[16];for(int k=0;k<16;k++)at[k]=512L*d->lo[k];
  for(long i=0;i<d->m;i++){int k=ones(r+3*i);long p=at[k]++;memcpy(d->R[p].m,r+3*i,24);d->size[p]=k;EACH(d->R[p].m,j)((u64*)(d->A+(long)j*W))[p>>6]|=1ULL<<(p&63);}
  free(r);return d;}

static void set_state(Medium*d,const u64*S){memcpy(d->S,S,24);memset(d->base,0,sizeof d->base);memset(d->extra,0,sizeof d->extra);d->nb=0;d->flips=0;memset(d->B,0,256L*d->W);
  for(long p=0;p<d->M;p++){Rule*r=d->R+p;r->w=0;r->pos=-1;int k=d->size[p];if(!k)continue;u64 o[3],z[3];for(int x=0;x<3;x++){o[x]=r->m[x]&d->S[x];z[x]=r->m[x]&~d->S[x];}int c=ones(o);
    for(int b=0;b<4;b++)if(c>>b&1)((u64*)(d->B+4*(p>>9)+b))[(p>>6)&7]|=1ULL<<(p&63);
    if(c==0||c==k){r->pos=d->nb;d->broken[d->nb++]=p;EACH(r->m,j)d->base[j]+=1;}
    if(c==1)EACH(o,j)d->base[j]-=1;
    if(k-c==1)EACH(z,j)d->base[j]-=1;}}
// a start is just a number: the same start with the same dials always replays to the same end
static void start_at(Medium*d,u64 s){seed(s);u64 S[3]={rnd(),rnd(),rnd()};for(int i=d->n;i<192;i++)S[i>>6]&=~(1ULL<<(i&63));set_state(d,S);}
static int count_broken(Medium*d){int b=0;for(long p=0;p<d->M;p++){int k=d->size[p];if(!k)continue;u64 o[3];for(int x=0;x<3;x++)o[x]=d->R[p].m[x]&d->S[x];int c=ones(o);b+=c==0||c==k;}return b;}

static uint32_t ev[4][1<<16];static int last_ne[4];
static inline __attribute__((always_inline)) void sweep(Medium*d,int i,int up,int k,int*ne){ // one block of equal-size rules
  v8*A=d->A+(long)i*d->W,*B=d->B;Rule*R=d->R;
  for(int w=d->lo[k],hi=d->lo[k+1];w<hi;w++){v8 a=A[w],b0=B[4*w],b1=B[4*w+1],b2=B[4*w+2],b3=B[4*w+3];
#define IS(c) ((c)<0?(v8){0}:(((c)&1?b0:~b0)&((c)&2?b1:~b1)&((c)&4?b2:~b2)&((c)&8?b3:~b3)))
    v8 e0=a&IS(up?0:k),e1=a&IS(up?1:k-1),e2=a&IS(up?k-2:2),e3=a&IS(up?k-1:1);
    if(up){v8 c=b0&a;b0^=a;v8 c2=b1&c;b1^=c;v8 c3=b2&c2;b2^=c2;b3^=c3;}else{v8 c=~b0&a;b0^=a;v8 c2=~b1&c;b1^=c;v8 c3=~b2&c2;b2^=c2;b3^=c3;}
    B[4*w]=b0;B[4*w+1]=b1;B[4*w+2]=b2;B[4*w+3]=b3;v8 any=e0|e1|e2|e3;
#ifdef __AVX512F__
    unsigned nz=_mm512_test_epi64_mask((__m512i)any,(__m512i)any);
#else
    unsigned nz=0;for(int x=0;x<8;x++)nz|=(unsigned)(any[x]!=0)<<x;
#endif
    while(nz){int x=__builtin_ctz(nz);nz&=nz-1;long at=(long)w*512+x*64;
#define TAKE(E,T) for(u64 t=E[x];t;t&=t-1){uint32_t p=at+__builtin_ctzll(t);__builtin_prefetch(R+p,1);ev[T][ne[T]++]=p;}
      TAKE(e0,0)TAKE(e1,1)TAKE(e2,2)TAKE(e3,3)}}}
static __attribute__((noinline)) void flip(Medium*d,int i){int up=!(d->S[i>>6]>>(i&63)&1),ne[4]={0};d->flips++;
#define K(k) sweep(d,i,1,k,ne);
#define L(k) sweep(d,i,0,k,ne);
  if(up){K(1)K(2)K(3)K(4)K(5)K(6)K(7)K(8)K(9)K(10)K(11)K(12)K(13)K(14)K(15)}else{L(1)L(2)L(3)L(4)L(5)L(6)L(7)L(8)L(9)L(10)L(11)L(12)L(13)L(14)L(15)}
#undef K
#undef L
  float*g=d->base,*x=d->extra;u64 F=up?0:~0ULL,me[3]={0};me[i>>6]=1ULL<<(i&63);
  for(int e=0;e<ne[0];e++){Rule*r=d->R+ev[0][e];float w=r->w;EACH(r->m,j){g[j]-=1;x[j]-=w;}g[i]-=1;x[i]-=w;int p=r->pos,l=d->broken[--d->nb];d->broken[p]=l;d->R[l].pos=p;r->pos=-1;}
  for(int e=0;e<ne[1];e++){Rule*r=d->R+ev[1][e];EACH(((u64[3]){r->m[0]&(d->S[0]^F),r->m[1]&(d->S[1]^F),r->m[2]&(d->S[2]^F)}),j){g[j]+=1;x[j]+=r->w;}}
  for(int e=0;e<ne[2];e++){Rule*r=d->R+ev[2][e];EACH(((u64[3]){r->m[0]&~(d->S[0]^F)&~me[0],r->m[1]&~(d->S[1]^F)&~me[1],r->m[2]&~(d->S[2]^F)&~me[2]}),j){g[j]-=1;x[j]-=r->w;}}
  for(int e=0;e<ne[3];e++){Rule*r=d->R+ev[3][e];float w=r->w;g[i]+=1;x[i]+=w;EACH(r->m,j){g[j]+=1;x[j]+=w;}r->pos=d->nb;d->broken[d->nb++]=ev[3][e];}
  memcpy(last_ne,ne,sizeof ne);d->S[i>>6]^=1ULL<<(i&63);}
