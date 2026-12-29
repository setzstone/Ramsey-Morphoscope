// THE MEDIUM FOR RULE SIZES 6 AND 6: no six points may have all fifteen of their groups of four in one color.
// The points are 0..q-1 plus infinity, q prime. Every group of four gets its color from its cross-ratio, so groups that a projective
// map carries onto each other share a color. Each distinct cross-ratio class is one part. Each essentially different set of six
// points is one rule: the parts coloring its fifteen groups of four may not all match. Both colors share the rules here, so one rule
// stands for an A rule and a B rule at once, and it carries one weight.
// flip() keeps every part's net pull exact. It is the only slow step.
#include "medium.h"
#ifdef __AVX512F__
#include <immintrin.h>
#endif
typedef float real;                                       // the sums in this medium are kept in single precision
typedef u64 v8 __attribute__((vector_size(64)));
typedef struct{u64 m[3];float w;int pos;}Rule;            // parts in the rule, its extra pressure, its place in the broken list
typedef struct{
  int q,n;long m;                                         // field size, number of parts, number of rules
  int*id;                                                 // which part colors each cross-ratio
  Rule*R;unsigned char*size;long M;int W,lo[17];          // rules sorted by size, padded to blocks of 512
  v8*A,*B;                                                // which rules hold each part; bit-sliced count of 1s per rule
  u64 S[3];                                               // the state: one bit per part, 1 = color A
  float base[MAXN];                                       // net pull on each part, counting each rule once
  float extra[MAXN];                                      // the same, from built-up pressure only
  double scale;                                           // the rising scale that new pressure is added on
  int*broken,nb;                                          // rules broken right now
  long flips;
}Medium;
static inline int ones(const u64*t){return __builtin_popcountll(t[0])+__builtin_popcountll(t[1])+__builtin_popcountll(t[2]);}
#define EACH(t,j) for(int _k=0;_k<3;_k++)for(u64 _t=(t)[_k];_t;_t&=_t-1)for(int j=__builtin_ctzll(_t)+64*_k,_o=1;_o;_o=0)
static void*big(size_t b){void*p=aligned_alloc(2<<20,(b+(2<<20)-1)/(2<<20)*(2<<20));madvise(p,b,MADV_HUGEPAGE);memset(p,0,b);return p;}

// List the parts and rules for a prime q. Takes about 15 seconds near 700.
static u64*list_rules(int q,int*parts,long*rules,int**part_of){if(q<5){fprintf(stderr,"the prime has to be 5 or more\n");exit(1);}
  int*lg=calloc(q,4),*ex=malloc(8*q);int ok=0;for(int g=2;g<q&&!ok;g++){int t=1,k=0;do{ex[k]=t;t=(long)t*g%q;k++;}while(t!=1&&k<q);if(k==q-1)ok=1;}
  int Q=q-1;for(int i=0;i<Q;i++){lg[ex[i]]=i;ex[i+Q]=ex[i];}
  int*id=malloc(4*q);for(int i=0;i<q;i++)id[i]=-1;int n=0;static int st[100000];
#define sub(a,b) (((a)-(b)+q)%q)
  for(int a=2;a<q;a++)if(id[a]<0){int s=0;st[s++]=a;id[a]=n;while(s){int l=st[--s],nb[2]={ex[(Q-lg[l])%Q],sub(1,l)};for(int i=0;i<2;i++)if(id[nb[i]]<0){id[nb[i]]=n;st[s++]=nb[i];}}n++;}
  if(n>MAXN){fprintf(stderr,"%d parts is more than a medium holds (MAXN in medium.h)\n",n);exit(1);}
  int*il=malloc(4*Q);for(int i=0;i<Q;i++)il[i]=ex[i]==1?-1:id[ex[i]];
  long HS=1L<<24;u64*h=calloc(HS*3,8);long m=0;
#define MD(a) ({int _t=(a);while(_t<0)_t+=Q;while(_t>=Q)_t-=Q;_t;})
#define PUT(M,i) M[(i)>>6]|=1ULL<<((i)&63)
  for(int x=2;x<q;x++){int X=lg[x],X1=lg[x-1];for(int y=x+1;y<q;y++){int Y=lg[y],Y1=lg[y-1];u64 b0[3]={0,0,0};PUT(b0,id[x]);PUT(b0,id[y]);PUT(b0,il[MD(X-Y)]);PUT(b0,il[MD(X1-Y1)]);PUT(b0,il[MD(X+Y1-Y-X1)]);
    for(int z=y+1;z<q;z++){int Z=lg[z],Z1=lg[z-1],r=MD(lg[z-x]-lg[z-y]);u64 M[3]={b0[0],b0[1],b0[2]};
      PUT(M,id[z]);PUT(M,il[MD(X-Z)]);PUT(M,il[MD(Y-Z)]);PUT(M,il[MD(X1-Z1)]);PUT(M,il[MD(Y1-Z1)]);PUT(M,il[r]);PUT(M,il[MD(X+Z1-Z-X1)]);PUT(M,il[MD(Y+Z1-Z-Y1)]);PUT(M,il[MD(r+Y-X)]);PUT(M,il[MD(r+Y1-X1)]);
      u64 k=(M[0]*0x9E3779B97F4A7C15ULL)^(M[1]*0xC2B2AE3D27D4EB4FULL)^(M[2]*0x165667B19E3779F9ULL);k^=k>>29;k*=0xBF58476D1CE4E5B9ULL;k^=k>>32;long i=k&(HS-1);
      while(1){u64*s=h+3*i;if(!(s[0]|s[1]|s[2])){s[0]=M[0];s[1]=M[1];s[2]=M[2];m++;break;}if(s[0]==M[0]&&s[1]==M[1]&&s[2]==M[2])break;i=(i+1)&(HS-1);}
      if(m>HS*0.7){fprintf(stderr,"too many rules\n");exit(1);}}}}
  // sort by size, then drop any rule that contains a smaller one of 9 parts or fewer, since keeping the smaller one keeps both. A few rules that
  // contain a smaller one of 10 parts or more stay in. They forbid nothing new, but a replay needs the same list
  u64*R=malloc(24*m);long k=0,cnt[16]={0};
  for(int s=1;s<=15;s++)for(long i=0;i<HS;i++){u64*t=h+3*i;if((t[0]|t[1]|t[2])&&ones(t)==s){memcpy(R+3*k,t,24);k++;cnt[s]++;}}
  long small=0,kept=0;for(int s=1;s<=9;s++)small+=cnt[s];char*dead=calloc(m,1);
  for(long i=0;i<m;i++){u64*t=R+3*i;for(long j=0;j<small&&j<i;j++){if(dead[j])continue;u64*w=R+3*j;if((w[0]&~t[0])==0&&(w[1]&~t[1])==0&&(w[2]&~t[2])==0){dead[i]=1;break;}}}
  for(long i=0;i<m;i++)if(!dead[i]){memmove(R+3*kept,R+3*i,24);kept++;}
  if(cnt[1])printf("WARNING: some six points share a single part, so this size can never be solved this way\n");
  free(lg);free(ex);free(il);free(h);free(dead);*parts=n;*rules=kept;*part_of=id;return R;}
#undef sub
#undef MD
#undef PUT

static void*make(int q){Medium*d=calloc(1,sizeof*d);d->q=q;u64*r=list_rules(q,&d->n,&d->m,&d->id);
  long c[16]={0};for(long i=0;i<d->m;i++)c[ones(r+3*i)]++;int W=0;for(int k=0;k<16;k++){d->lo[k]=W;W+=(c[k]+511)/512;}d->lo[16]=W;d->W=W;d->M=512L*W;
  d->R=big(d->M*sizeof(Rule));d->size=calloc(d->M,1);d->broken=malloc(4*d->M);d->A=big(64L*W*d->n);d->B=big(256L*W);long at[16];for(int k=0;k<16;k++)at[k]=512L*d->lo[k];
  for(long i=0;i<d->m;i++){int k=ones(r+3*i);long p=at[k]++;memcpy(d->R[p].m,r+3*i,24);d->size[p]=k;EACH(d->R[p].m,j)((u64*)(d->A+(long)j*W))[p>>6]|=1ULL<<(p&63);}
  free(r);return d;}
static void describe(void*m,FILE*f){Medium*d=m;fprintf(f,"%d points, %d parts, %ld rules of six",d->q+1,d->n,d->m);}

static void set_state(Medium*d,const u64*S){memcpy(d->S,S,24);memset(d->base,0,sizeof d->base);memset(d->extra,0,sizeof d->extra);d->nb=0;d->flips=0;d->scale=1;memset(d->B,0,256L*d->W);
  for(long p=0;p<d->M;p++){Rule*r=d->R+p;r->w=0;r->pos=-1;int k=d->size[p];if(!k)continue;u64 o[3],z[3];for(int x=0;x<3;x++){o[x]=r->m[x]&d->S[x];z[x]=r->m[x]&~d->S[x];}int c=ones(o);
    for(int b=0;b<4;b++)if(c>>b&1)((u64*)(d->B+4*(p>>9)+b))[(p>>6)&7]|=1ULL<<(p&63);
    if(c==0||c==k){r->pos=d->nb;d->broken[d->nb++]=p;EACH(r->m,j)d->base[j]+=1;}
    if(c==1)EACH(o,j)d->base[j]-=1;
    if(k-c==1)EACH(z,j)d->base[j]-=1;}}
// a start is just a number: the same start with the same dials always replays to the same end
static void start_at(Medium*d,u64 s,const Setting*e){(void)e;seed(s);u64 S[3]={rnd(),rnd(),rnd()};for(int i=d->n;i<192;i++)S[i>>6]&=~(1ULL<<(i&63));set_state(d,S);}
static int count_broken(void*m){Medium*d=m;int b=0;for(long p=0;p<d->M;p++){int k=d->size[p];if(!k)continue;u64 o[3];for(int x=0;x<3;x++)o[x]=d->R[p].m[x]&d->S[x];int c=ones(o);b+=c==0||c==k;}return b;}
static inline int is_A(const Medium*d,int i){return d->S[i>>6]>>(i&63)&1;}
static int color(void*m,int a){Medium*d=m;return is_A(d,d->id[a]);}

static uint32_t ev[4][1<<16];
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
  d->S[i>>6]^=1ULL<<(i&63);}

// Pressure: every rule that is broken right now gets a little heavier. Instead of fading every old weight each step,
// new pressure is added on a rising scale, which comes to exactly the same thing and costs almost nothing.
// One rule stands for both colors here, so there is one pressure. A setting with two different pressures is stopped by cannot() below.
static void build_pressure(Medium*d,double on_A,double on_B,double rise){(void)on_B;if(!(on_A>0))return;
  d->scale*=rise;float a=(float)on_A*(float)d->scale;for(int k=0;k<d->nb;k++){Rule*r=d->R+d->broken[k];r->w+=a;EACH(r->m,j)d->extra[j]+=a;}
  if(d->scale>1e18){float f=1/d->scale;for(long i=0;i<d->M;i++)d->R[i].w*=f;for(int j=0;j<d->n;j++)d->extra[j]*=f;d->scale=1;}}
static const char*cannot(const Setting*e){
  if(weight_of_a_B_rule(e)!=1)return "with rule sizes 6 and 6 both colors share their rules, so a B rule has to weigh 1";
  if(e->kind==RECOIL&&e->D[2]!=e->D[3])return "with rule sizes 6 and 6 both colors share their rules, so the pressure on A rules and on B rules has to be the same";
  return 0;}

#define ALL_RULES_LISTED
#include "recoil.h"
const Puzzle PUZZLE_6_6={6,6,0,make,describe,cannot,run,color,flips_so_far,count_broken};
