// RUSH: the step after Bloom and Split. From here on only the maps x -> sx + t, s any nonzero number, have to preserve the colors. The parts that split.c holds
// keep one color each. The free parts come apart into pieces that take colors of their own, and so does every group of four that holds infinity, whatever its part.
// Every small set of six that could still break is listed once, up front. Then pieces flip one at a time, and each flip only changes counters.
// Each flip is the cheapest one found in the next few broken sets. The cost of a piece is the number of sets its flip breaks, minus the number it mends, minus
// the weight that pressure has put on the sets it mends, plus the weight on those it breaks, plus its rest. No random numbers are used.
// rush <q> <near-miss file> <start> <flip> <parts file from split> <flips> <rest> <a> <b> <looks> <pressure> <pressure half-life> <cycle> <high> <low> <hold>
//   rest      added to the cost of a piece each time it flips. It fades with a half-life of a * (broken sets) + b flips
//   looks     how many broken sets are looked at for each flip, taken in turn from the list
//   pressure  at each flip the first set looked at gets this much heavier. That weight fades with the pressure half-life, in flips
//   cycle     the rest is multiplied by a factor that falls from high to low over this many flips and then starts over
//   hold      a cycle does not start over while the running average of broken sets (half-life 500,000 flips) is below this
// q has to be a prime that is 3 mod 4, and the near miss has to be its own mirror image, up to its free parts. Needs wide_<q>.bin and about 2 GB of memory.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef uint64_t u64;typedef uint32_t u32;typedef uint16_t u16;typedef uint8_t u8;
#define N 1024
static int q,n,G,inv[2048],id[4096],held[192];static char sq[2048];static u8 P[192];   // held: 0 or 1 = the color of a held part, 2 = free. P: the near miss
static u16 mu[N][N];                                                                   // products
static inline int M(long a){return (int)(a%q);}static inline int sub(int a,int b){int d=a-b;return d<0?d+q:d;}
static inline int br(int a,int b){return a==q?(b==q?0:1):b==q?q-1:sub(a,b);}
static int part(int a,int b,int c,int d){int l=mu[mu[br(a,c)][br(b,d)]][inv[mu[br(a,d)][br(b,c)]]],s=!sq[mu[mu[br(a,b)][br(b,c)]][br(c,a)]];return id[2*l+s];}
static inline void sort(int*v,int k){for(int i=1;i<k;i++){int x=v[i],j=i;while(j&&v[j-1]>x){v[j]=v[j-1];j--;}v[j]=x;}}
// one name for all images of k points under the maps x -> sx + t: the smallest list left when two of the points go to 0 and 1. With squares set, s is a square
static u64 name(const int*p,int k,int squares){int f[6],m=0,o=0;for(int i=0;i<k;i++)if(p[i]==q)o=1;else f[m++]=p[i];u64 best=~0ull;
  for(int a=0;a<m;a++)for(int b=0;b<m;b++)if(a!=b){int d=sub(f[b],f[a]);if(squares&&!sq[d])continue;int r[4],z=0;const u16*w=mu[inv[d]];for(int c=0;c<m;c++)if(c!=a&&c!=b)r[z++]=w[sub(f[c],f[a])];sort(r,z);u64 h=o;for(int i=0;i<z;i++)h=h<<11|r[i];if(h<best)best=h;}return best;}
typedef struct{u64 k;int i;}Cell;typedef struct{Cell*c;long cap,used;}Tab;
static Tab mk(long cap){Tab t={calloc(cap,sizeof(Cell)),cap,0};return t;}
static Cell*at(Tab*t,u64 k,int*fresh){u64 h=k*0x9E3779B97F4A7C15ULL;h^=h>>29;h*=0xBF58476D1CE4E5B9ULL;h^=h>>32;for(h&=t->cap-1;;h=(h+1)&(t->cap-1)){Cell*c=t->c+h;if(c->k==k+1){*fresh=0;return c;}if(!c->k){if(++t->used>t->cap*.7){fprintf(stderr,"table full\n");exit(1);}c->k=k+1;*fresh=1;return c;}}}
static const int Q4[15][4]={{0,1,2,3},{0,1,2,4},{0,1,2,5},{0,1,3,4},{0,1,3,5},{0,1,4,5},{0,2,3,4},{0,2,3,5},{0,2,4,5},{0,3,4,5},{1,2,3,4},{1,2,3,5},{1,2,4,5},{1,3,4,5},{2,3,4,5}};
// the pieces: one group of four that stands for each, its color now and its color in the near miss
static int np,(*rep)[4];static u8*val,*val0;static Tab T;
// the small sets: set j breaks when all of its pieces lit[first[j]] ... lit[first[j+1]-1] have color ct[j]
static long ns,nl,cap_s=1<<20,cap_l=1<<23;static u32*first,*lit;static u8*ct;
static inline int free4(const int*w){for(int j=0;j<4;j++)if(w[j]==q)return 1;return held[part(w[0],w[1],w[2],w[3])]==2;}
static int piece(const int*w){int fr;Cell*c=at(&T,name(w,4,0),&fr);if(fr){if(np==1<<18){fprintf(stderr,"too many pieces\n");exit(1);}c->i=np;memcpy(rep[np],w,16);val[np]=val0[np]=P[part(w[0],w[1],w[2],w[3])];np++;}return c->i;}
// adds a set of six, once for each color that its held groups allow
static void add(const int*r){int L[15],k=0,s=0;for(int e=0;e<15;e++){int w[4];for(int j=0;j<4;j++)w[j]=r[Q4[e][j]];if(!free4(w)){s|=1<<held[part(w[0],w[1],w[2],w[3])];continue;}int x=piece(w),i=0;while(i<k&&L[i]!=x)i++;if(i==k)L[k++]=x;}
  if(s==3)return;if(!k){puts("a small set is broken for good with these parts held");exit(1);}
  for(int co=0;co<2;co++)if(!(s&(co?1:2))){if(ns+2>cap_s){cap_s*=2;first=realloc(first,4*(cap_s+1));ct=realloc(ct,cap_s);}if(nl+16>cap_l){cap_l*=2;lit=realloc(lit,4*cap_l);}memcpy(lit+nl,L,4*k);nl+=k;ct[ns++]=co;first[ns]=nl;}}
#define BOTH(s) (((s)&3)==3)       // a held part of each color: such a set can never break
static void list_sets(void){static u8 A[3][N][N],B[N];int fr;
  // without infinity: found through sets that hold infinity, 0 and 1 (or G), each moved by all the maps that take one of its points to infinity
  Tab D=mk(1<<25);for(int h=0;h<2;h++){int g=h?G:1;
    for(int x=0;x<q;x++)for(int y=0;y<q;y++)if(x!=y){if(x&&y)A[0][x][y]=held[part(q,0,x,y)];if(x!=g&&y!=g)A[1][x][y]=held[part(q,g,x,y)];if(x&&y&&x!=g&&y!=g)A[2][x][y]=held[part(0,g,x,y)];}
    for(int x=1;x<q;x++)if(x!=g)B[x]=held[part(q,0,g,x)];
    for(int x=1;x<q;x++)if(x!=g)for(int y=x+1;y<q;y++)if(y!=g){int s1=1<<B[x]|1<<B[y]|1<<A[0][x][y]|1<<A[1][x][y]|1<<A[2][x][y];if(BOTH(s1))continue;
      for(int z=y+1;z<q;z++)if(z!=g){int s=s1|1<<B[z]|1<<A[0][x][z]|1<<A[1][x][z]|1<<A[2][x][z]|1<<A[0][y][z]|1<<A[1][y][z]|1<<A[2][y][z];if(BOTH(s))continue;s|=1<<held[part(q,x,y,z)]|1<<held[part(0,x,y,z)]|1<<held[part(g,x,y,z)];if(BOTH(s))continue;
        int p[6]={q,0,g,x,y,z};Cell*c=at(&D,name(p,6,0),&fr);if(!fr)continue;D.used--;c->k=0;
        for(int t=0;t<=q;t++){int r[6],o=0;memcpy(r,p,24);if(t!=q)for(int e=0;e<6;e++){int y1=p[e];r[e]=y1==q?t:y1==t?q:sub(t,inv[sub(y1,t)]);}at(&D,name(r,6,0),&fr);if(!fr)continue;for(int e=0;e<6;e++)o|=r[e]==q;if(!o)add(r);}}}}
  free(D.c);long n1=ns;
  // with infinity: every group that holds infinity is free, so only the five groups among 0, 1, x, y, z can be held
  D=mk(1<<24);int p[6]={q,0,1};for(int x=2;x<q;x++)for(int y=x+1;y<q;y++){int s1=1<<held[part(0,1,x,y)];for(int z=y+1;z<q;z++){int s=s1|1<<held[part(0,1,x,z)];if(BOTH(s))continue;s|=1<<held[part(0,1,y,z)]|1<<held[part(0,x,y,z)]|1<<held[part(1,x,y,z)];if(BOTH(s))continue;
    p[3]=x;p[4]=y;p[5]=z;at(&D,name(p+1,5,0),&fr);if(fr)add(p);}}free(D.c);printf("small sets without infinity %ld, with infinity %ld\n",n1,ns-n1);}
typedef struct{u32 xr,cnt;}Rec;static Rec*S;                // for each set: how many of its pieces keep it from breaking, and the xor of their numbers (the piece itself when there is one)
static u32*L;static int*pos,nb;                              // the broken sets, and each one's place in the list
static float*w;static int*b0;static double*b1;               // pressure on each set. What a flip of each piece costs: sets broken less sets mended, and the same by pressure
static inline void all(long j,int s){for(u32 i=first[j];i<first[j+1];i++){b0[lit[i]]-=s;b1[lit[i]]-=s*(double)w[j];}}   // a broken set makes every one of its pieces cheaper
static inline void one(int x,long j,int s){b0[x]+=s;b1[x]+=s*(double)w[j];}                                           // a set that one piece keeps from breaking makes that piece dearer
int main(int c,char**v){if(c<17){fprintf(stderr,"see the top of rush.c\n");return 1;}setvbuf(stdout,0,_IOLBF,0);q=atoi(v[1]);long start=atol(v[3]),flip=atol(v[4]),steps=atol(v[6]);
  double REST=atof(v[7]),RA=atof(v[8]),RB=atof(v[9]);int LOOKS=atoi(v[10]);double PRESSURE=atof(v[11]),PH=atof(v[12]);long CYCLE=atol(v[13]);double HIGH=atof(v[14]),LOW=atof(v[15]),HOLD=atof(v[16]);
  if(q%4!=3||q>=N||CYCLE<1){puts("q has to be 3 mod 4 and below 1024, and a cycle has to be 1 flip or longer");return 1;}
  for(int i=1;i<q;i++)sq[M((long)i*i)]=1;inv[1]=1;for(int i=2;i<q;i++)inv[i]=M((long)(q-q/i)*inv[q%i]);G=2;while(sq[G])G++;for(int i=0;i<q;i++)for(int j=0;j<q;j++)mu[i][j]=M((long)i*j);
  char b[300];sprintf(b,"wide_%d.bin",q);FILE*f=fopen(b,"rb");if(!f){perror(b);return 1;}int qq;long m;size_t ok=fread(&qq,4,1,f);ok+=fread(&n,4,1,f);ok+=fread(&m,8,1,f);fseek(f,24*m,SEEK_CUR);ok+=fread(id,4,2*q,f);fclose(f);
  f=fopen(v[2],"r");if(!f){perror(v[2]);return 1;}u64 X[3];int got=0;while(fgets(b,300,f)){int a,y,z;long s,t;if(sscanf(b,"%d %ld %ld %d %d %lx %lx %lx",&a,&s,&t,&y,&z,X,X+1,X+2)==8&&a==q&&s==start&&t==flip){got=1;break;}}fclose(f);if(!got){puts("no such near miss");return 1;}
  f=fopen(v[5],"r");if(!f){perror(v[5]);return 1;}for(int i=0;i<n;i++){if(fscanf(f,"%d",held+i)!=1||held[i]<0||held[i]>2){puts("bad parts file");return 1;}P[i]=held[i]==2?X[i>>6]>>(i&63)&1:held[i];}fclose(f);
  // a part whose mirror image is held in another way, or has another color, is set free with it
  int even=0;for(int x=1;x<q;x++)for(int g=1;g<=G;g+=G-1)if(x!=g){int a=part(q,0,g,x),e=part(q,0,mu[G][g],mu[G][x]);if(a!=e&&(held[a]!=held[e]||P[a]!=P[e])){held[a]=held[e]=2;P[e]=P[a];even++;}}if(even)printf("%d parts evened out with their mirror images\n",even);
  T=mk(1<<20);rep=malloc(sizeof(*rep)<<18);val=malloc(1<<18);val0=malloc(1<<18);first=malloc(4*(cap_s+1));lit=malloc(4*cap_l);ct=malloc(cap_s);first[0]=0;list_sets();
  // where each piece appears: 2 * set + the color that breaks it
  u32*from=calloc(np+2,4),*in=malloc(4*nl);for(long i=0;i<nl;i++)from[lit[i]+1]++;for(int i=0;i<np;i++)from[i+1]+=from[i];{u32*k=malloc(4*np);memcpy(k,from,4*np);for(long j=0;j<ns;j++)for(u32 i=first[j];i<first[j+1];i++)in[k[lit[i]]++]=(u32)j<<1|ct[j];free(k);}
  S=calloc(ns,sizeof(Rec));pos=malloc(4*ns);L=malloc(4*ns);w=calloc(ns,4);b0=calloc(np,4);b1=calloc(np,8);float*rest=calloc(np,4);long*when=calloc(np,8);
  for(long j=0;j<ns;j++){for(u32 i=first[j];i<first[j+1];i++)if(val[lit[i]]!=ct[j]){S[j].cnt++;S[j].xr^=lit[i];}if(!S[j].cnt){pos[j]=nb;L[nb++]=j;all(j,1);}else if(S[j].cnt==1)one(S[j].xr,j,1);}
  printf("%d points, start %ld flip %ld: %d free pieces, %ld small sets that can break, %d broken\n",q+1,start,flip,np,ns,nb);
  // pressure fades: instead of fading every weight at each flip, new weight is added at a growing scale and read back divided by it
  double scale=1,grow=exp2(1/PH),mean=nb,mix=1-exp2(-1/5e5);long now=0,in_cycle=0;int cur=0,best=nb,low=nb;clock_t t0=clock();
  for(;now<steps&&nb;now++){double half=RA*nb+RB,cost=1e30,back=1/scale;int x=-1,looks=nb<LOOKS?nb:LOOKS;
    if(cur>=nb)cur=0;{u32 j=L[cur];float a=(float)(PRESSURE*scale);w[j]+=a;for(u32 i=first[j];i<first[j+1];i++)b1[lit[i]]-=a;}
    for(int k=0;k<looks;k++){if(cur>=nb)cur=0;u32 j=L[cur++];for(u32 i=first[j];i<first[j+1];i++){int y=lit[i];double g=b0[y]+b1[y]*back;if(rest[y]>0&&g<cost)g+=rest[y]*exp2(-(now-when[y])/half);if(g<cost){cost=g;x=y;}}}
    int to=!val[x];val[x]=to;u32 end=from[x+1];
    for(u32 o=from[x];o<end;o++){if(o+24<end)__builtin_prefetch(S+(in[o+24]>>1),1);u32 j=in[o];int breaks=j&1;j>>=1;Rec*s=S+j;
      if(breaks!=to){int k=s->cnt++;if(k==0){all(j,-1);one(x,j,1);int p=pos[j];nb--;L[p]=L[nb];pos[L[p]]=p;s->xr=x;}else{if(k==1)one(s->xr,j,-1);s->xr^=x;}}
      else{int k=--s->cnt;s->xr^=x;if(k==0){one(x,j,-1);all(j,1);pos[j]=nb;L[nb++]=j;}else if(k==1)one(s->xr,j,1);}}
    rest[x]=(float)((rest[x]>0?rest[x]*exp2(-(now-when[x])/half):0)+REST*(HIGH-(HIGH-LOW)*(double)in_cycle/CYCLE));when[x]=now;
    scale*=grow;if(scale>1e15){for(long j=0;j<ns;j++)w[j]*=1e-15f;scale*=1e-15;memset(b1,0,8*np);for(long j=0;j<ns;j++)if(w[j]>0){if(!S[j].cnt){for(u32 i=first[j];i<first[j+1];i++)b1[lit[i]]-=w[j];}else if(S[j].cnt==1)b1[S[j].xr]+=w[j];}}
    mean+=(nb-mean)*mix;if(in_cycle<CYCLE-1)in_cycle++;else if(mean>=HOLD)in_cycle=0;
    if(nb<best)best=nb;if(nb<low)low=nb;if(now%1000000==999999){printf("flip %ld broken %d, fewest since the last line %d, %.0f s\n",now+1,nb,low,(double)(clock()-t0)/CLOCKS_PER_SEC);low=1<<30;}}
  // the answer: a color for every cross-ratio and half, then a group of four for every piece that ended up flipped, and its mirror image where the maps with square s don't reach it
  if(!nb){sprintf(b,"rush_answer_%d.txt",q+1);f=fopen(b,"w");fprintf(f,"# %d points. Colors are kept by the maps x -> sx + t, s a nonzero square mod %d. Point %d is infinity.\n# coordinate: bloom puzzle %d start %ld flip %ld, then rush",q+1,q,q,q,start,flip);for(int i=7;i<17;i++)fprintf(f," %s",v[i]);fprintf(f,", flip %ld\n# parts free:",now);for(int i=0;i<n;i++)if(held[i]==2)fprintf(f," %d",i);fprintf(f,"\nq %d\n",q);
    for(int l=0;l<2*q;l++)if(id[l]>=0)fprintf(f,"c %d %d %d\n",l/2,l&1,P[id[l]]);int z=0;
    for(int i=0;i<np;i++)if(val[i]!=val0[i]){int*r=rep[i],r2[4];for(int j=0;j<4;j++)r2[j]=r[j]==q?q:mu[G][r[j]];z++;fprintf(f,"f %d %d %d %d\n",r[0],r[1],r[2],r[3]);if(name(r,4,1)!=name(r2,4,1))fprintf(f,"f %d %d %d %d\n",r2[0],r2[1],r2[2],r2[3]);}fclose(f);printf("wrote %s, %d flipped pieces\n",b,z);}
  printf("END flips %ld broken %d best %d, %.0f s%s\n",now,nb,best,(double)(clock()-t0)/CLOCKS_PER_SEC,nb?"":" SOLVED");return 0;}
