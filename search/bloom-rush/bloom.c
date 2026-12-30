// BLOOM: the morphoscope (recoil) on two puzzles in turn. It runs on the puzzle whose parts obey the full symmetry PGL(2,q). Whenever K rules or
// fewer are broken there, the coloring is carried into the puzzle with the smaller symmetry PSL(2,q), where some parts come apart into two halves that
// can take different colors, and recoil runs there for L flips with fresh pressure. Then the first run goes on from where it was. No random numbers are
// used while it runs.
// bloom <q> <seconds in all> <first start> <flips per start> <K> <L> <cores> [starts in all] [keep, default 1]       needs ./build q pgl and ./build q
// Dials in both puzzles: tire .8, tire half-life 12 flips, pressure .04, pressure half-life 10,000 flips, recoil 1.
// near-misses.txt gets one line for every coloring of the second puzzle that came down to <keep> broken rules or fewer: q, start, flip, rules broken in the
// first puzzle, rules broken in the second, and the coloring. split.c and rush.c start from such a line.
#include "medium.h"
static const float TIRE=.8f,RECOIL=1;static const double HALF=12,ADD=.04,PRESSURE_HALF=10000;
// Pressure: every rule that is broken right now gets a little heavier. Instead of fading every old weight at each step, new weight is added at a
// growing scale and read back divided by it.
typedef struct{double scale,rise;float add;}Pressure;
typedef struct{float tire[MAXN],fade;Pressure p;}Forces;
static void fresh(Forces*m){memset(m->tire,0,sizeof m->tire);m->fade=exp2(-1/HALF);m->p=(Pressure){1,exp2(1/PRESSURE_HALF),(float)ADD};}
static inline int pick(Medium*d,Forces*m,float*pull){float s=1/m->p.scale,bv=-1e30f;int b=0;for(int i=0;i<d->n;i++){float r=d->base[i]+d->extra[i]*s,g=r-m->tire[i];if(g>bv){bv=g;b=i;*pull=r;}}return b;}
static void build_pressure(Medium*d,Pressure*p){p->scale*=p->rise;float a=p->add*(float)p->scale;for(int k=0;k<d->nb;k++){Rule*r=d->R+d->broken[k];r->w+=a;EACH(r->m,j)d->extra[j]+=a;}
  if(p->scale>1e18){float f=1/p->scale;for(long i=0;i<d->M;i++)d->R[i].w*=f;for(int j=0;j<d->n;j++)d->extra[j]*=f;p->scale=1;}}
static inline void after(Medium*d,Forces*m,int b,float pull){for(int i=0;i<d->n;i++)m->tire[i]*=m->fade;m->tire[b]+=TIRE+(pull<0?-RECOIL*pull:0);build_pressure(d,&m->p);}
// carries a coloring into the second puzzle by flipping only the parts that differ, from the coloring or its color-swapped twin, whichever is nearer
static int*mark,nm;static void carry(Medium*e,u64*S){for(int i=0;i<nm;i++)e->R[mark[i]].w=0;nm=0;memset(e->extra,0,sizeof e->extra);u64 x[3];for(int i=0;i<3;i++)x[i]=S[i]^e->S[i];
 if(2*ones(x)>e->n)for(int i=0;i<e->n;i++)x[i>>6]^=1ULL<<(i&63);EACH(x,j)flip(e,j);}
static Medium*load_full(int q){setenv("SYM","_pgl",1);Medium*d=load(q);unsetenv("SYM");return d;}
int main(int c,char**v){if(c<8){fprintf(stderr,"see the top of bloom.c\n");return 1;}int q=atoi(v[1]);double sec=atof(v[2]);long first=atol(v[3]),per=atol(v[4]);int K=atoi(v[5]),cores=atoi(v[7]);long L=atol(v[6]);int all=c>8?atoi(v[8]):1<<30,keep=c>9?atoi(v[9]):1;
 double*sh=mmap(0,4096,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);int*next=mmap(0,64,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);double t0=now();if(cores>50)cores=50;setvbuf(stdout,0,_IOLBF,0);
 for(int pr=0;pr<cores;pr++)if(!fork()){Medium*d=load_full(q),*e=load(q);double*r=sh+8*pr;Forces a,b;mark=malloc(4L<<20);int first1=1;FILE*nl=fopen("near-misses.txt","a");setvbuf(nl,0,_IOLBF,0);
   while(now()-t0<sec){int k0=__sync_fetch_and_add(next,1);if(k0>=all)break;long st=first+k0;start_at(d,st);fresh(&a);u64 seen[4096]={0};
     for(long t=0;t<per;t++){if(!(t&255)&&now()-t0>sec)break;float pa;int x=pick(d,&a,&pa);flip(d,x);r[0]++;
       if(d->nb<=K){u64 h=d->S[0]*0x9E3779B97F4A7C15ULL^d->S[1]*0xC2B2AE3D27D4EB4FULL^d->S[2];h^=h>>31;u64*sl=seen+((h*0xBF58476D1CE4E5B9ULL)>>52);
         if(*sl!=h){*sl=h;r[1]++;u64 S[3]={0};for(int l=0;l<2*q;l++)if(e->id[l]>=0){int p=d->id[l];if(d->S[p>>6]>>(p&63)&1)S[e->id[l]>>6]|=1ULL<<(e->id[l]&63);}
           if(first1){set_state(e,S);first1=0;}else carry(e,S);
           fresh(&b);long k=0;int low=e->nb;u64 z[3];memcpy(z,e->S,24);
           for(;e->nb&&k<L;k++){float pb;int y=pick(e,&b,&pb);flip(e,y);if(e->nb<low){low=e->nb;memcpy(z,e->S,24);}
             if(e->nb){if(nm+e->nb<1<<20){memcpy(mark+nm,e->broken,4*e->nb);nm+=e->nb;}else{fprintf(stderr,"list full\n");_exit(1);}after(e,&b,y,pb);}}
           r[2]+=k;if(low<=keep){r[5]++;if(z[0]&1)for(int i=0;i<e->n;i++)z[i>>6]^=1ULL<<(i&63);
             fprintf(nl,"%d %ld %ld %d %d %016llx %016llx %016llx\n",q,st,d->flips,d->nb,low,(unsigned long long)z[0],(unsigned long long)z[1],(unsigned long long)z[2]);}
           if(!e->nb){r[3]++;char fn[99];sprintf(fn,"wide_answer_%d_%ld_%ld.txt",q+1,st,d->flips);FILE*f=fopen(fn,"w");
             fprintf(f,"# %d points, colored with the symmetry group PSL(2,%d). Lines: cross-ratio l, square class s, color\n# coordinate: bloom puzzle %d start %ld flip %ld K %d L %ld, recoil .8 12 .04 10000 1 in both puzzles\nq %d\n",q+1,q,q,st,d->flips,K,L,q);
             for(int l=0;l<2*q;l++)if(e->id[l]>=0){int i=e->id[l];fprintf(f,"%d %d %d\n",l/2,l&1,(int)(e->S[i>>6]>>(i&63)&1));}fclose(f);
             printf("SOLVED %d points: start %ld flip %ld, recount %s\n",q+1,st,d->flips,count_broken(e)==0?"clean":"BUG");}}}
       if(!d->nb)break;after(d,&a,x,pa);}}_exit(0);}
 while(wait(0)>0);double z[8]={0};for(int p=0;p<cores;p++)for(int i=0;i<8;i++)z[i]+=sh[8*p+i];
 printf("%d points, K %d L %ld: %.1f minutes on %d cores, %.1f million flips, %.0f carried over, %.0f solved, %.0f near misses kept\n",q+1,K,L,(now()-t0)/60,cores,z[0]/1e6,z[1],z[3],z[5]);return 0;}
