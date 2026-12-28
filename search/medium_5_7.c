// THE MEDIUM FOR RULE SIZES 5 AND 7: two-color parts, one per cross-ratio class, color A or B.
//   Rules of five (the A rules):  no five points may have all their groups of four in color A.
//   Rules of seven (the B rules): no seven points may have all their groups of four in color B.
// The rules of five are few, so they are listed. There are about 100 million rules of seven, so the medium holds only the
// ones that pull on something right now: broken ones (every part is B) and tight ones (every part is B except one).
// flip() finds the new tight ones straight from the geometry each time a part turns B, so every pull stays exact.
// This file needs a processor with AVX-512 VBMI2. Without it the program is built with no medium for these rule sizes.
#include "medium.h"
#if defined(__AVX512VBMI__)&&defined(__AVX512VBMI2__)
#include <immintrin.h>
typedef double real;                                                       // the sums in this medium are kept in double precision
#define STOP(why) {fprintf(stderr,"medium for rule sizes 5 and 7: %s\n",why);exit(2);}
#define MAXQ 1160
#define MAXACT 400000

typedef struct{int n;unsigned char p[5];double w;int as;int pos;}Five;     // parts, extra pressure, how many are A, place in broken list
typedef struct{short z,l0,l1,l2;unsigned char c[4];short ri;unsigned char gi,rep;}Pt; // a point: itself, its three logs, its groups with the base, its orbit leader
typedef struct{                                                            // geometry seen from one part's own group of four {inf,0,1,x}
  int np;short z[MAXQ];char rep[MAXQ];unsigned char c4[4][MAXQ+64];int F[6][MAXQ+16];int L[3][MAXQ+16];
  Pt*pt;short(*po)[4];                                                     // the same facts packed tight, for speed
  int nr;char small[MAXQ];short rp[MAXQ],ri[MAXQ];char gi[MAXQ];int pp[4][MAXQ],zi[MAXQ];unsigned char*P;  // orbit leaders, each point's leader and the move that carries it there, classes of all pairs
}View;
typedef struct{u64 m[3];double w;}Mem;
static u64 bloom[1<<14];  // quick no: 2^20 bits, one per remembered rule
typedef struct{
  int q,Q,n;int lg[2*MAXQ],ex[2*MAXQ],id[MAXQ],rep[MAXN];int*lgd;           // lgd[d] = log of d for d in (-q,q)
  int cl[2*MAXQ];                                                          // class of a log ratio, index offset Q
  unsigned char W[4*MAXQ+8],K[4*MAXQ+8];short lp[MAXN][32];int nlp[MAXN];                // W: the same by any difference of logs from -2Q to 2Q; lp: where each part sits in it
  int D[2*MAXQ];                                                           // 0 if that class is B, class+1 if A
  View*V;
  Five*f;int nf;int*of[MAXN];int nof[MAXN];int*brk5;int nb5;
  u64 S[3];unsigned char A[MAXN+1];                                        // A[i]=1 if part i has color A
  u64*m0,*m1,*m2;double*w7;short*crit;int na,nb7;                          // held rules of seven; crit = the one A part, or -1 if broken
  Mem*H;int hcap,hn;                                                       // remembered pressure of rules of seven that aren't held now
  double g5,g7;                                                            // plain weight of a rule of five and a rule of seven
  double base[MAXN],extra[MAXN];double scale;
  long flips,found;int nb;
}Medium;
#define MASKBITS(m0,m1,m2,j) for(int _k=0;_k<3;_k++)for(u64 _t=(_k==0?(m0):_k==1?(m1):(m2));_t;_t&=_t-1)for(int j=__builtin_ctzll(_t)+64*_k,_o=1;_o;_o=0)
static double recall(Medium*d,u64 a,u64 b,u64 c){u64 i=hsh(a,b,c);if(!(bloom[i>>50]>>(i>>44&63)&1))return 0;i&=d->hcap-1;while(d->H[i].w>0){Mem*h=d->H+i;if(h->m[0]==a&&h->m[1]==b&&h->m[2]==c)return h->w;i=(i+1)&(d->hcap-1);}return 0;}
static void store(Medium*d,u64 a,u64 b,u64 c,double w){
  if(d->hn>d->hcap*0.6){Mem*o=d->H;d->H=calloc(d->hcap,sizeof(Mem));d->hn=0;memset(bloom,0,sizeof bloom);for(int i=0;i<d->hcap;i++)if(o[i].w>1e-3*d->scale){u64 k=hsh(o[i].m[0],o[i].m[1],o[i].m[2]);bloom[k>>50]|=1ULL<<(k>>44&63);k&=d->hcap-1;while(d->H[k].w>0)k=(k+1)&(d->hcap-1);d->H[k]=o[i];d->hn++;}free(o);if(d->hn>d->hcap*0.55)STOP("the memory of faded rules is full");}
  u64 i=hsh(a,b,c)&(d->hcap-1);while(d->H[i].w>0){Mem*h=d->H+i;if(h->m[0]==a&&h->m[1]==b&&h->m[2]==c){h->w=w;return;}i=(i+1)&(d->hcap-1);}
  d->H[i]=(Mem){{a,b,c},w};d->hn++;i=hsh(a,b,c);bloom[i>>50]|=1ULL<<(i>>44&63);}

static int cmp5(const void*a,const void*b){return memcmp(a,b,sizeof(int)+5);}
static Medium*make(int q){Medium*d=aligned_alloc(64,(sizeof*d+63)/64*64);memset(d,0,sizeof*d);d->q=q;int Q=d->Q=q-1;for(int k=2;k*k<=q;k++)if(q%k==0){fprintf(stderr,"%d is not prime\n",q);exit(1);}
  if(q>1024||q>=MAXQ){fprintf(stderr,"%d is more than this medium holds (1024)\n",q);exit(1);}
  for(int g=2,ok=0;!ok;g++){int t=1,k=0;do{d->ex[k]=t;t=(long)t*g%q;k++;}while(t!=1&&k<q);ok=k==q-1;}
  for(int i=0;i<Q;i++){d->lg[d->ex[i]]=i;d->ex[i+Q]=d->ex[i];}
  d->lgd=calloc(2*q+64,4);d->lgd+=q;for(int i=1;i<q;i++){d->lgd[i]=d->lg[i];d->lgd[i-q]=d->lg[i];}
  for(int i=0;i<q;i++)d->id[i]=-1;static int st[100000];
  for(int a=2;a<q;a++)if(d->id[a]<0){int s=0;st[s++]=a;d->id[a]=d->n;d->rep[d->n]=a;while(s){int l=st[--s],nb[2]={d->ex[(Q-d->lg[l])%Q],(1-l+q)%q};for(int i=0;i<2;i++)if(d->id[nb[i]]<0){d->id[nb[i]]=d->n;st[s++]=nb[i];}}d->n++;}
  if(d->n>MAXN){fprintf(stderr,"%d parts is too many\n",d->n);exit(1);}
  for(int k=-Q;k<Q;k++){int m=(k+Q)%Q;d->cl[k+Q]=m?d->id[d->ex[m]]:-1;}
  for(int k=0;k<4*Q;k++){int e=d->cl[k%Q+Q];d->K[k]=e<0?0:e;if(e>=0)d->lp[e][d->nlp[e]++]=k;}
  // views
  size_t vb=(sizeof(View)*d->n+(2<<20)-1)>>21<<21;d->V=aligned_alloc(2<<20,vb);madvise(d->V,vb,MADV_HUGEPAGE);memset(d->V,0,vb);
#define MU(a) ((int)(((a)%Q+Q)%Q))
  Pt*PB=aligned_alloc(2<<20,8<<20);short*PC=aligned_alloc(2<<20,4<<20);madvise(PB,8<<20,MADV_HUGEPAGE);madvise(PC,4<<20,MADV_HUGEPAGE);if((size_t)d->n*q*16>(8<<20))STOP("the tables of points are full");
  for(int j=0;j<d->n;j++){View*v=d->V+j;int x=d->rep[j];static char seen[MAXQ];memset(seen,0,q);seen[0]=seen[1]=seen[x]=1;int np=0;
#define INV(a) d->ex[(Q-d->lg[((a)%q+q)%q])%Q]
    for(int z=2;z<q;z++)if(!seen[z]){int o[4]={z,(int)((long)x*INV(z)%q),(int)((long)((z-x+q)%q)*INV(z-1)%q),0};o[3]=(int)((long)x*INV(o[2])%q);for(int k=0;k<4;k++)if(!seen[o[k]]){seen[o[k]]=1;v->z[np]=o[k];v->rep[np]=k==0;np++;}}
    v->np=np;if(np!=q-3)STOP("the points did not sort into orbits");
    for(int i=0;i<np;i++){int z=v->z[i],l0=d->lgd[z],l1=d->lgd[z-1],lx=d->lgd[z-x];v->L[0][i]=l0;v->L[1][i]=l1;v->L[2][i]=lx;
      int F[6]={MU(-l0),MU(-l1),MU(-lx),MU(l0-l1),MU(l0-lx),MU(l1-lx)};for(int k=0;k<6;k++)v->F[k][i]=F[k];
      int f01x=MU(d->lgd[x]-d->lgd[x-1]);                                 // F_01 at x
      v->c4[0][i]=d->id[z];v->c4[1][i]=d->cl[MU(l0-d->lgd[x])+Q];        // {inf,0,1,z}, {inf,0,x,z}
      v->c4[2][i]=d->cl[MU(l1-d->lgd[x-1])+Q];v->c4[3][i]=d->cl[MU(l0-l1-f01x)+Q];}
    static int pos[MAXQ];for(int i=0;i<np;i++)pos[v->z[i]]=i;int rr=-1;
    for(int i=0;i<np;i++){int z=v->z[i];v->zi[i]=z;if(v->rep[i]){rr=i;v->rp[v->nr++]=i;}v->ri[i]=v->nr-1;
      int o1=(int)((long)x*INV(z)%q),o2=(int)((long)((z-x+q)%q)*INV(z-1)%q),o3=(int)((long)x*INV(o2)%q),o[4]={z,o1,o2,o3};
      v->gi[i]=-1;for(int g=0;g<4;g++){v->pp[g][i]=pos[o[g]];if(pos[o[g]]==rr&&v->gi[i]<0)v->gi[i]=g;}if(v->gi[i]<0)STOP("a point has no orbit leader");if(o1==z||o2==z||o3==z)v->small[v->nr-1]=1;}
    v->pt=PB;PB+=(np+7)/4*4;v->po=(short(*)[4])PC;PC+=(np+7)/8*8*4;for(int i=0;i<np;i++){Pt*e=v->pt+i;e->z=v->z[i];e->l0=v->L[0][i];e->l1=v->L[1][i];e->l2=v->L[2][i];for(int k=0;k<4;k++){e->c[k]=v->c4[k][i];v->po[i][k]=v->pp[k][i];}e->ri=v->ri[i];e->gi=v->gi[i];e->rep=v->rep[i];}
  }
  // rules of five
  Five*t=calloc((size_t)q*q/2,sizeof(Five));long m=0;for(int j=0;j<d->n;j++){View*v=d->V+j;for(int i=0;i<v->np;i++)if(v->rep[i]){unsigned char s[5]={j,v->c4[0][i],v->c4[1][i],v->c4[2][i],v->c4[3][i]};for(int a=0;a<5;a++)for(int b=a+1;b<5;b++)if(s[b]<s[a]){unsigned char u=s[a];s[a]=s[b];s[b]=u;}int k=0;for(int a=0;a<5;a++)if(!k||s[a]!=t[m].p[k-1])t[m].p[k++]=s[a];t[m].n=k;m++;}}
  qsort(t,m,sizeof(Five),cmp5);long u=0;for(long i=0;i<m;i++)if(!u||cmp5(t+i,t+u-1))t[u++]=t[i];
  char*dead=calloc(u,1);for(long i=0;i<u;i++)for(long k=0;k<u;k++)if(k!=i&&t[k].n<t[i].n&&t[k].n<=3){int in=0;for(int a=0;a<t[k].n;a++)for(int b=0;b<t[i].n;b++)in+=t[k].p[a]==t[i].p[b];if(in==t[k].n){dead[i]=1;break;}}
  d->f=t;for(long i=0;i<u;i++)if(!dead[i])t[d->nf++]=t[i];free(dead);
  for(int i=0;i<d->nf;i++)for(int a=0;a<t[i].n;a++)d->nof[t[i].p[a]]++;for(int i=0;i<d->n;i++){d->of[i]=malloc(4*d->nof[i]+4);d->nof[i]=0;}for(int i=0;i<d->nf;i++)for(int a=0;a<t[i].n;a++)d->of[t[i].p[a]][d->nof[t[i].p[a]]++]=i;
  d->brk5=malloc(4*d->nf);
  d->m0=aligned_alloc(64,8*MAXACT);d->m1=aligned_alloc(64,8*MAXACT);d->m2=aligned_alloc(64,8*MAXACT);d->w7=malloc(8*MAXACT);d->crit=malloc(2*MAXACT);d->hcap=1<<18;d->H=calloc(d->hcap,sizeof(Mem));d->g5=d->g7=1;d->scale=1;return d;}

// Part j just turned B. Find every set of seven that holds j, has no other A part than one, and hold it.
static unsigned char IOTA[64] __attribute__((aligned(64)))={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63};
static inline __m512i pick(__m512i ix,__m512i T0,__m512i T1,__m512i T2){return _mm512_mask_permutexvar_epi8(_mm512_permutex2var_epi8(T0,ix,T1),_mm512_movepi8_mask(ix),ix,T2);}
static inline __attribute__((always_inline)) void hold(Medium*d,const u64*m,int i,u64(*tab)[3],unsigned*stamp,unsigned tick){
  unsigned h=hsh(m[0],m[1],m[2])&((1<<13)-1);while(stamp[h]==tick&&(tab[h][0]!=m[0]||tab[h][1]!=m[1]||tab[h][2]!=m[2]))h=(h+1)&((1<<13)-1);
  if(stamp[h]==tick)return;stamp[h]=tick;memcpy(tab[h],m,24);
  int q=d->na++;if(q>=MAXACT)STOP("more rules of seven are held than there is room for (MAXACT)");
  d->m0[q]=m[0];d->m1[q]=m[1];d->m2[q]=m[2];double we=d->hn?recall(d,m[0],m[1],m[2]):0;d->w7[q]=we;d->crit[q]=i;d->base[i]-=d->g7;d->extra[i]-=we;d->found++;}
#define SB(i) {int _i=(i);m[_i>>6]|=1ULL<<(_i&63);}
#define SIX(x0,x1,x2) SB(C[x0])SB(C[x1])SB(C[x2])SB(C[x0-x1])SB(C[x0-x2])SB(C[x1-x2])
// The same job done plainly, for the rare moment when more than 254 points are clean (nearly every part B). Slow, exact.
static __attribute__((noinline)) void find_tight_plain(Medium*d,int j){
  const View*v=d->V+j;const Pt*pt=v->pt;int Q=d->Q,nv=0;const int*lgd=d->lgd;const unsigned char*W=d->W+2*Q,*C=d->K+2*Q;static short vp[MAXQ],vc[MAXQ],nb[MAXQ],nk[MAXQ];static u64 tab[1<<13][3];static unsigned stamp[1<<13],tick;tick++;
#define JN(c,e) {int _e=(e);if(_e&&c<255){if(!c)c=_e;else if(c!=_e)c=255;}}
  for(int p=0;p<v->np;p++){int c=0;for(int k=0;k<4;k++)JN(c,d->A[pt[p].c[k]]?pt[p].c[k]+1:0)if(c<255){vp[nv]=p;vc[nv++]=c;}}
#define PAIR(c,x,p) {int x0=pt[x].l0-pt[p].l0,x1=pt[x].l1-pt[p].l1,x2=pt[x].l2-pt[p].l2;JN(c,W[x0])JN(c,W[x1])JN(c,W[x2])JN(c,W[x0-x1])JN(c,W[x0-x2])JN(c,W[x1-x2])}
  for(int q=0;q<nv;q++){int a=vp[q],n=0;if(!pt[a].rep)continue;const int*ly=lgd-pt[a].z;
    for(int k=0;k<nv;k++){int p=vp[k],c=vc[q];if(p==a)continue;JN(c,vc[k])PAIR(c,a,p)if(c<255){nb[n]=p;nk[n++]=c;}}
    for(int e=0;e<n;e++)for(int f=e+1;f<n;f++){int c=nk[e];JN(c,nk[f])if(c==255)continue;const Pt*A=pt+a,*S=pt+nb[e],*U=pt+nb[f];PAIR(c,nb[e],nb[f])int dl=ly[U->z]-ly[S->z],y0=S->l0-U->l0,y1=S->l1-U->l1,y2=S->l2-U->l2;
      JN(c,W[dl])JN(c,W[y0+dl])JN(c,W[y1+dl])JN(c,W[y2+dl])if(c==0||c==255)continue;
      u64 m[3]={0,0,0};int x0=A->l0-S->l0,x1=A->l1-S->l1,x2=A->l2-S->l2;SB(j)for(int k=0;k<4;k++){SB(A->c[k])SB(S->c[k])SB(U->c[k])}SB(C[dl])SB(C[y0+dl])SB(C[y1+dl])SB(C[y2+dl])SIX(y0,y1,y2)SIX(x0,x1,x2)x0+=y0;x1+=y1;x2+=y2;SIX(x0,x1,x2)
      hold(d,m,c-1,tab,stamp,tick);}}}
static __attribute__((noinline)) void find_tight(Medium*d,int j){
  const View*v=d->V+j;const Pt*pt=v->pt;const short(*po)[4]=v->po;int Q=d->Q,np=v->np,nz=(np+63)/64;const int*lgd=d->lgd;const unsigned char*W=d->W+2*Q,*C=d->K+2*Q;
  static unsigned char T[256] __attribute__((aligned(64)));static unsigned char dd[MAXQ+64] __attribute__((aligned(64)));
  memset(T,0,256);for(int i=0;i<d->n;i++)T[i]=d->A[i]?i+1:0;
  const __m512i T0=_mm512_load_si512(T),T1=_mm512_load_si512(T+64),T2=_mm512_load_si512(T+128),Zb=_mm512_setzero_si512(),FF=_mm512_set1_epi8(-1);
  for(int b=0;b<np*16;b+=64)_mm_prefetch((const char*)pt+b,_MM_HINT_T0);
#define JOIN(c,e,M) {__mmask64 _m=_mm512_mask_cmpeq_epi8_mask(M,e,Zb)|_mm512_mask_cmpeq_epi8_mask(M,e,c)|_mm512_mask_cmpeq_epi8_mask(M,c,Zb);M=_m;c=_mm512_max_epu8(c,e);}
  for(int b=0;b<nz;b++){__mmask64 M=b*64+64<=np?~0ULL:(1ULL<<(np-b*64))-1;__m512i c=pick(_mm512_loadu_si512(v->c4[0]+64*b),T0,T1,T2);
    for(int k=1;k<4;k++){__m512i e=pick(_mm512_loadu_si512(v->c4[k]+64*b),T0,T1,T2);JOIN(c,e,M)}_mm512_store_si512(dd+64*b,_mm512_mask_blend_epi8(M,FF,c));}
  // clean = points whose groups with the base are all B, stained = exactly one A part among them.
  // A set of seven is the base and a triple of points. Its first point y is a stained one if it has any, moved to its orbit's leader.
  static short ci[MAXQ],cp[MAXQ],cr[MAXQ];static unsigned char CM[257][256] __attribute__((aligned(64)));int nc=0,ncr=0;
  static short V0[MAXQ+64],V1[MAXQ+64],V2[MAXQ+64],Vz[MAXQ+64];
  static short st[MAXN+1][MAXQ];static int sn[MAXN+1];memset(sn,0,sizeof sn);
  for(int b=0;b<nz;b++)for(u64 M=_mm512_cmpneq_epi8_mask(_mm512_load_si512(dd+64*b),FF);M;M&=M-1){int p=64*b+__builtin_ctzll(M);const Pt*e=pt+p;
    if(dd[p])st[dd[p]][sn[dd[p]]++]=p;else{if(nc==255){find_tight_plain(d,j);return;}if(e->rep)cr[ncr++]=e->ri;V0[nc]=e->l0;V1[nc]=e->l1;V2[nc]=e->l2;Vz[nc]=e->z;ci[p]=nc;cp[nc++]=p;}}
  // color of 64 log differences at once: the table of all Q logs sits in 16 registers
  __m512i R[16];for(int k=0;k<16;k++)R[k]=_mm512_loadu_si512(W+64*k); // W continues past Q, which is never asked for
  static const __m512i EV={0x0e0c0a0806040200,0x1e1c1a1816141210,0x2e2c2a2826242220,0x3e3c3a3836343230,0x4e4c4a4846444240,0x5e5c5a5856545250,0x6e6c6a6866646260,0x7e7c7a7876747270};
  const __m512i OD=_mm512_or_si512(EV,_mm512_set1_epi8(1)),vQ=_mm512_set1_epi16(Q),ONE=_mm512_set1_epi8(1),TWO=_mm512_set1_epi8(2);
#define MODQ(x) x=_mm512_mask_add_epi16(x,_mm512_movepi16_mask(x),x,vQ);
#define P2(k) _mm512_permutex2var_epi8(R[2*(k)],lo,R[2*(k)+1])
#define COLORS(e,xa,xb) {__m512i lo=_mm512_permutex2var_epi8(xa,EV,xb),hi=_mm512_permutex2var_epi8(xa,OD,xb);__mmask64 b7=_mm512_movepi8_mask(lo),b8=_mm512_test_epi8_mask(hi,ONE),b9=_mm512_test_epi8_mask(hi,TWO);\
    e=_mm512_mask_blend_epi8(b9,_mm512_mask_blend_epi8(b8,_mm512_mask_blend_epi8(b7,P2(0),P2(1)),_mm512_mask_blend_epi8(b7,P2(2),P2(3))),_mm512_mask_blend_epi8(b8,_mm512_mask_blend_epi8(b7,P2(4),P2(5)),_mm512_mask_blend_epi8(b7,P2(6),P2(7))));}
  int cb=(nc+63)/64;
  // codes of point a (code c0 with the base) against 64 clean points; M = those that fit
#define ROW64(a0,a1,a2,b,c,M) {__m512i e,f,g_,x0=_mm512_sub_epi16(a0,_mm512_loadu_si512(V0+64*(b))),y0=_mm512_sub_epi16(a0,_mm512_loadu_si512(V0+64*(b)+32)),x1=_mm512_sub_epi16(a1,_mm512_loadu_si512(V1+64*(b))),y1=_mm512_sub_epi16(a1,_mm512_loadu_si512(V1+64*(b)+32)),x2=_mm512_sub_epi16(a2,_mm512_loadu_si512(V2+64*(b))),y2=_mm512_sub_epi16(a2,_mm512_loadu_si512(V2+64*(b)+32));\
      M=nc-64*(b)>=64?~0ULL:(1ULL<<(nc-64*(b)))-1;M&=(u64)_mm512_test_epi16_mask(x0,x0)|(u64)_mm512_test_epi16_mask(y0,y0)<<32;\
      MODQ(x0)MODQ(x1)MODQ(x2)MODQ(y0)MODQ(y1)MODQ(y2)\
      COLORS(e,x0,y0)JOIN(c,e,M)COLORS(e,x1,y1)JOIN(c,e,M)COLORS(e,x2,y2)JOIN(c,e,M)\
      if(M){f=_mm512_sub_epi16(x0,x1);g_=_mm512_sub_epi16(y0,y1);MODQ(f)MODQ(g_)COLORS(e,f,g_)JOIN(c,e,M)}\
      if(M){f=_mm512_sub_epi16(x0,x2);g_=_mm512_sub_epi16(y0,y2);MODQ(f)MODQ(g_)COLORS(e,f,g_)JOIN(c,e,M)}\
      if(M){f=_mm512_sub_epi16(x1,x2);g_=_mm512_sub_epi16(y1,y2);MODQ(f)MODQ(g_)COLORS(e,f,g_)JOIN(c,e,M)}}
  // each move of the base onto itself, as a reshuffling of the clean points
  static unsigned char mv[4][320] __attribute__((aligned(64)));for(int c=0;c<nc;c++){const short*o=po[cp[c]];mv[0][c]=ci[o[0]];mv[1][c]=ci[o[1]];mv[2][c]=ci[o[2]];mv[3][c]=ci[o[3]];}
  for(int c=nc;c<64*cb;c++)mv[0][c]=mv[1][c]=mv[2][c]=mv[3][c]=255;
  for(int q=0;q<ncr;q++){int a=v->rp[cr[q]],ca=ci[a];__m512i a0=_mm512_set1_epi16(pt[a].l0),a1=_mm512_set1_epi16(pt[a].l1),a2=_mm512_set1_epi16(pt[a].l2),r[4]={FF,FF,FF,FF};
    for(int b=0;b<cb;b++){__mmask64 M;__m512i c=Zb;ROW64(a0,a1,a2,b,c,M)r[b]=_mm512_mask_blend_epi8(M,FF,c);}
    for(int g=0;g<4;g++){unsigned char*o=CM[mv[g][ca]];for(int b=0;b<cb;b++){__m512i ix=_mm512_load_si512(mv[g]+64*b);_mm512_store_si512(o+64*b,_mm512_mask_blend_epi8(_mm512_movepi8_mask(ix),_mm512_permutex2var_epi8(r[0],ix,r[1]),_mm512_permutex2var_epi8(r[2],ix,r[3])));}}}
  // two points of which at least one is stained, and the color of their six groups with pairs of the base
#define ADDC(k) if(_c<255){int e=W[k];if(e){if(!_c)_c=e;else if(e!=_c)_c=255;}}
#define PAIRCODE(x,p,c0) ({int _c=(c0),x0=pt[x].l0-pt[p].l0,x1=pt[x].l1-pt[p].l1,x2=pt[x].l2-pt[p].l2;ADDC(x0)ADDC(x1)ADDC(x2)ADDC(x0-x1)ADDC(x0-x2)ADDC(x1-x2)_c;})
  static u64 tab[1<<13][3];static unsigned stamp[1<<13],tick;tick++;
  // First gather the triples (leader a, s, w) whose pairs fit, with their color code so far; then test the four groups {base point,a,s,w} for all
  // of them; then hold the rules found. Three plain passes, so the processor has nothing to guess.
  // triples of a leader (ta) and two clean points (bs, bw, by their place among the clean points); and, apart, triples with a second stained point (us, uw)
  enum{CAP=1<<17};static short ta[CAP+140],ua[CAP+80],us[CAP+80],uw[CAP+80];static unsigned char bs[CAP+140],bw[CAP+140],tc[CAP+140],uc[CAP+80];int nt=0,nu=0;
#define FULL {if(nt>=CAP||nu>=CAP)STOP("more triples of points fit at once than there is room for");}
  static unsigned char le[384] __attribute__((aligned(64))),lk[384] __attribute__((aligned(64)));
  // one list: N clean points (le) with their codes against the leader (lk). Every pair of them is looked up in CM.
#define LIST(N,a) {__m512i va=_mm512_set1_epi16(a);for(int s=0;s<(N)-1;s++){const unsigned char*row=CM[le[s]];__m512i r0=_mm512_load_si512(row),r1=_mm512_load_si512(row+64),r2=_mm512_load_si512(row+128),r3=_mm512_load_si512(row+192),cs=_mm512_set1_epi8(lk[s]),vs=_mm512_set1_epi8(le[s]);\
    for(int b=(s+1)>>6;b<=((N)-1)>>6;b++){__mmask64 M=(N)-64*b>=64?~0ULL:(1ULL<<((N)-64*b))-1;if(b==(s+1)>>6)M&=~0ULL<<((s+1)&63);\
      __m512i ix=_mm512_load_si512(le+64*b),c=_mm512_load_si512(lk+64*b),e=_mm512_mask_blend_epi8(_mm512_movepi8_mask(ix),_mm512_permutex2var_epi8(r0,ix,r1),_mm512_permutex2var_epi8(r2,ix,r3));\
      M&=_mm512_cmpneq_epi8_mask(e,FF);JOIN(c,cs,M)JOIN(c,e,M)\
      _mm512_storeu_si512(bw+nt,_mm512_maskz_compress_epi8(M,ix));_mm512_storeu_si512(tc+nt,_mm512_maskz_compress_epi8(M,c));_mm512_storeu_si512(bs+nt,vs);_mm512_storeu_si512(ta+nt,va);_mm512_storeu_si512(ta+nt+32,va);\
      nt+=__builtin_popcountll(M);FULL}}}
#define OK1(k) (W[k]&-(W[k]!=i))
#define PAIROK(x,p) ({const Pt*_x=pt+(x),*_p=pt+(p);int x0=_x->l0-_p->l0,x1=_x->l1-_p->l1,x2=_x->l2-_p->l2;(OK1(x0)|OK1(x1)|OK1(x2)|OK1(x0-x1)|OK1(x0-x2)|OK1(x1-x2))==0;})
  for(int q=0;q<ncr;q++){int a=v->rp[cr[q]],ca=ci[a],N=0;for(int b=ca>>6;b<=(nc-1)>>6;b++){__m512i c=_mm512_load_si512(CM[ca]+64*b);__mmask64 M=_mm512_cmpneq_epi8_mask(c,FF);if(b==ca>>6)M&=(ca&63)==63?0:~0ULL<<((ca&63)+1);
      __m512i id=_mm512_add_epi8(_mm512_load_si512(IOTA),_mm512_set1_epi8(64*b));_mm512_storeu_si512(le+N,_mm512_maskz_compress_epi8(M,id));_mm512_storeu_si512(lk+N,_mm512_maskz_compress_epi8(M,c));N+=__builtin_popcountll(M);}
    LIST(N,a)}
  for(int i=1;i<=d->n;i++)for(int x=0;x<sn[i];x++){int a=st[i][x];if(!pt[a].rep)continue;int K=0; // y stained: clean points that fit with it, then a few with the same stain
    __m512i a0=_mm512_set1_epi16(pt[a].l0),a1=_mm512_set1_epi16(pt[a].l1),a2=_mm512_set1_epi16(pt[a].l2),ic=_mm512_set1_epi8(i);
    for(int b=0;b<cb;b++){__mmask64 M;__m512i c=ic;ROW64(a0,a1,a2,b,c,M)_mm512_storeu_si512(le+K,_mm512_maskz_compress_epi8(M,_mm512_add_epi8(_mm512_load_si512(IOTA),_mm512_set1_epi8(64*b))));K+=__builtin_popcountll(M);}
    memset(lk,i,(K+63)/64*64);LIST(K,a)
    int E[MAXQ],N=0;for(int w=x+1;w<sn[i];w++){int p=st[i][w];E[N]=p;N+=PAIROK(a,p);}
    for(int e=0;e<N;e++){int pw=E[e];
#define ADDU(p) {ua[nu]=a;us[nu]=p;uw[nu]=pw;uc[nu]=i;nu+=PAIROK(p,pw);}
      for(int s=0;s<K;s++)ADDU(cp[le[s]])
      for(int f=e+1;f<N;f++)ADDU(E[f])
      FULL}}
  static int hit[2*CAP+300];static unsigned char hc[2*CAP+300];int nh=0;
#define TEST4(z,l0,l1,l2) int c=cc_,dl=ly[z##W]-ly[z##S],e0=W[dl],e1=W[l0+dl],e2=W[l1+dl],e3=W[l2+dl];int mx=c>e0?c:e0;mx=mx>e1?mx:e1;mx=mx>e2?mx:e2;mx=mx>e3?mx:e3;\
    int good=(mx!=0)&(!c|(c==mx))&(!e0|(e0==mx))&(!e1|(e1==mx))&(!e2|(e2==mx))&(!e3|(e3==mx)); // no A part at all: already held as broken
  for(int t=0;t<nt;t++){int x=bs[t],y=bw[t],cc_=tc[t],zS=Vz[x],zW=Vz[y];const int*ly=lgd-pt[ta[t]].z;TEST4(z,V0[x]-V0[y],V1[x]-V1[y],V2[x]-V2[y])hit[nh]=t;hc[nh]=mx;nh+=good;}
  int nh1=nh;for(int t=0;t<nu;t++){const Pt*S=pt+us[t],*U=pt+uw[t];int cc_=uc[t],zS=S->z,zW=U->z;const int*ly=lgd-pt[ua[t]].z;TEST4(z,S->l0-U->l0,S->l1-U->l1,S->l2-U->l2)hit[nh]=t;hc[nh]=mx;nh+=good;}
  for(int h=0;h<nh;h++){int t=hit[h],h1=h<nh1;const Pt*A=pt+(h1?ta[t]:ua[t]),*S=pt+(h1?cp[bs[t]]:us[t]),*U=pt+(h1?cp[bw[t]]:uw[t]);int dl=lgd[U->z-A->z]-lgd[S->z-A->z];int y0=S->l0-U->l0,y1=S->l1-U->l1,y2=S->l2-U->l2,x0=A->l0-S->l0,x1=A->l1-S->l1,x2=A->l2-S->l2;
    u64 m[3]={0,0,0};SB(j)for(int k=0;k<4;k++){SB(A->c[k])SB(S->c[k])SB(U->c[k])}SB(C[dl])SB(C[y0+dl])SB(C[y1+dl])SB(C[y2+dl])SIX(y0,y1,y2)SIX(x0,x1,x2)x0+=y0;x1+=y1;x2+=y2;SIX(x0,x1,x2)
    hold(d,m,hc[h]-1,tab,stamp,tick);}}

static void drop(Medium*d,int r){if(d->w7[r]>1e-3*d->scale)store(d,d->m0[r],d->m1[r],d->m2[r],d->w7[r]);int l=--d->na;if(l!=r){d->m0[r]=d->m0[l];d->m1[r]=d->m1[l];d->m2[r]=d->m2[l];d->w7[r]=d->w7[l];d->crit[r]=d->crit[l];}}
static void flip(Medium*d,int j){d->flips++;double*g=d->base,*x=d->extra;int toB=d->A[j];
  if(toB){d->A[j]=0;d->S[j>>6]&=~(1ULL<<(j&63));
    for(int e=0;e<d->nof[j];e++){int r=d->of[j][e];Five*f=d->f+r;int as=f->as--;
      if(as==f->n){for(int a=0;a<f->n;a++){g[f->p[a]]-=d->g5;x[f->p[a]]-=f->w;}int l=d->brk5[--d->nb5];d->brk5[f->pos]=l;d->f[l].pos=f->pos;f->pos=-1;g[j]-=d->g5;x[j]-=f->w;}  // was broken, now j alone holds it
      else if(as==f->n-1){for(int a=0;a<f->n;a++)if(f->p[a]!=j&&!d->A[f->p[a]]){g[f->p[a]]+=d->g5;x[f->p[a]]+=f->w;}}}}
  else{d->A[j]=1;d->S[j>>6]|=1ULL<<(j&63);
    for(int e=0;e<d->nof[j];e++){int r=d->of[j][e];Five*f=d->f+r;int as=++f->as;
      if(as==f->n){g[j]+=d->g5;x[j]+=f->w;for(int a=0;a<f->n;a++){g[f->p[a]]+=d->g5;x[f->p[a]]+=f->w;}f->pos=d->nb5;d->brk5[d->nb5++]=r;}
      else if(as==f->n-1){for(int a=0;a<f->n;a++)if(!d->A[f->p[a]]){g[f->p[a]]-=d->g5;x[f->p[a]]-=f->w;}}}}
  for(int k=0;k<d->nlp[j];k++)d->W[d->lp[j][k]]=toB?0:j+1;
  if(toB){for(int r=0;r<d->na;r++)if(d->crit[r]==j){d->crit[r]=-1;d->nb7++;double w=d->w7[r];g[j]+=d->g7;x[j]+=w;MASKBITS(d->m0[r],d->m1[r],d->m2[r],i){g[i]+=d->g7;x[i]+=w;}}
    find_tight(d,j);}
  else{u64*M=j<64?d->m0:j<128?d->m1:d->m2;u64 bit=1ULL<<(j&63);for(int r=0;r<d->na;)if(M[r]&bit){double w=d->w7[r];int i=d->crit[r];
      if(i<0){d->crit[r]=j;d->nb7--;MASKBITS(d->m0[r],d->m1[r],d->m2[r],k){g[k]-=d->g7;x[k]-=w;}g[j]-=d->g7;x[j]-=w;r++;}
      else{g[i]+=d->g7;x[i]+=w;drop(d,r);}}else r++;}
  d->nb=d->nb5+d->nb7;}
// begin from every part A, then turn parts B one at a time
static void all_A(Medium*d){memset(bloom,0,sizeof bloom);d->na=d->nb7=0;d->scale=1;d->hn=0;memset(d->H,0,sizeof(Mem)*(size_t)d->hcap);memset(d->base,0,sizeof d->base);memset(d->extra,0,sizeof d->extra);d->nb5=0;d->S[0]=d->S[1]=d->S[2]=0;
  for(int i=0;i<d->n;i++){d->A[i]=1;d->S[i>>6]|=1ULL<<(i&63);}for(int k=0;k<4*d->Q;k++){int e=d->cl[k%d->Q+d->Q];d->W[k]=e<0?0:e+1;}
  for(int r=0;r<d->nf;r++){Five*f=d->f+r;f->w=0;f->as=f->n;f->pos=d->nb5;d->brk5[d->nb5++]=r;for(int a=0;a<f->n;a++)d->base[f->p[a]]+=d->g5;}d->nb=d->nb5;}
// a start is just a number: the same start with the same dials always replays to the same end
#define SHARE_A_AT_START .4   // share of the parts that begin as A. A rules are the small ones here, so fewer parts than half begin as A
static void start_at(Medium*d,u64 s,const Setting*e){d->g5=1;d->g7=weight_of_a_B_rule(e);seed(s);all_A(d);for(int i=0;i<d->n;i++)if(ur()>=SHARE_A_AT_START)flip(d,i);
  for(int r=0;r<d->nf;r++)if(d->f[r].n==1){int i=d->f[r].p[0];if(d->A[i])flip(d,i);d->base[i]-=1e9;} // a rule of five with a single part sets that part to B for good
  d->flips=0;d->found=0;}

// Pressure: every rule broken right now gets a little heavier. New pressure is added on a rising scale instead of fading every old weight.
static void build_pressure(Medium*d,double a5,double a7,double rise){d->scale*=rise;a5*=d->scale;a7*=d->scale;double*x=d->extra;
  if(a5>0)for(int k=0;k<d->nb5;k++){Five*f=d->f+d->brk5[k];f->w+=a5;for(int a=0;a<f->n;a++)x[f->p[a]]+=a5;}
  if(a7>0&&d->nb7)for(int r=0;r<d->na;r++)if(d->crit[r]<0){d->w7[r]+=a7;MASKBITS(d->m0[r],d->m1[r],d->m2[r],i)x[i]+=a7;}
  if(d->scale>1e15){double f=1/d->scale;for(int i=0;i<d->nf;i++)d->f[i].w*=f;for(int i=0;i<d->na;i++)d->w7[i]*=f;for(int i=0;i<d->n;i++)x[i]*=f;for(int i=0;i<d->hcap;i++)d->H[i].w*=f;d->scale=1;}}
static inline int is_A(const Medium*d,int i){return d->A[i];}
static int color(void*m,int a){Medium*d=m;return d->A[d->id[a]];}
static void describe(void*m,FILE*f){Medium*d=m;fprintf(f,"%d points, %d parts, %d rules of five. The rules of seven are found as the run goes",d->q+1,d->n,d->nf);}
static const char*cannot(const Setting*e){return e->kind==PROBSAT?"probsat needs every rule listed, so it runs with rules 6 6 only":0;}

#include "recoil.h"
static void*make_medium(int q){return make(q);}
const Puzzle PUZZLE_5_7={5,7,0,make_medium,describe,cannot,run,color,flips_so_far,0};
#else
const Puzzle PUZZLE_5_7={5,7,"this build has no medium for rule sizes 5 and 7: it needs a processor with AVX-512 VBMI2 and a compile with -march=native"};
#endif
