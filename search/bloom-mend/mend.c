// MEND: the step after Bloom. A near miss of the PSL(2,q) puzzle keeps its colors, but from here on only the maps x -> sx + t (s a nonzero square)
// have to preserve them. Each part comes apart into about q+1 pieces, and a broken rule into about q+1 small broken sets of six. Pieces flip one at a time.
// Each step finds the broken set with the cheapest piece and flips that piece. The cost of a piece is the number of sets its flip breaks, minus the number
// it mends, plus its rest. The color of any group of four is one lookup in a table of {0,1,u,v} and {infinity,0,u,v}. No random numbers are used.
// mend <q> <near-miss file> <start> <flip> <parts to flip first: 11,62,124 or -> <steps> <rest> <a> <b> <looks> <pressure> <tide> <high> <low> [step:b,...]
//   rest      added to the cost of a piece each time it flips. It fades with a half-life of a * (broken sets) + b steps
//   looks     a set's cheapest piece is worked out again only when it comes up. This is how many are worked out again at each step, at most
//   pressure  taken off the cost of a set's pieces for every step the set has been broken, divided by the number of broken sets
//   tide      the rest is multiplied by a factor that falls from high to low over this many steps and then starts over. 0 = no tide
//   step:b    from that step on, b has a new value
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef uint64_t u64;typedef uint16_t u16;typedef uint8_t u8;
#define N 1024
static int q,n,G,q3,inv[2048],id[4096];static char sq[2048];static u8 P[192];
static u16 mu[N][N];              // products
static u8 Col[2][N][N],Z[N][N];   // colors of {0,1,u,v} and {0,G,u,v} (index q = infinity), and of {infinity,0,u,v}
static inline int M(long a){return (int)(a%q);}static inline int sub(int a,int b){int d=a-b;return d<0?d+q:d;}
static inline int br(int a,int b){return a==q?(b==q?0:1):b==q?q-1:sub(a,b);}
static int part(int a,int b,int c,int d){int l=M((long)M((long)br(a,c)*br(b,d))*inv[M((long)br(a,d)*br(b,c))]),s=!sq[M((long)M((long)br(a,b)*br(b,c))*br(c,a))];return id[2*l+s];}
static inline void so(int*v,int k){for(int i=1;i<k;i++){int x=v[i],j=i;while(j&&v[j-1]>x){v[j]=v[j-1];j--;}v[j]=x;}}
static u64 name(const int*p,int k){int f[6],m=0,o=0;for(int i=0;i<k;i++)if(p[i]==q)o=1;else f[m++]=p[i];u64 best=~0ull;for(int a=0;a<m;a++)for(int b=0;b<m;b++)if(a!=b){int d=sub(f[b],f[a]),s=sq[d];if(!s&&(q3||(best>>62)==0))continue;int k2=s?inv[d]:mu[G][inv[d]],r[4],z=0;const u16*w=mu[k2];for(int c=0;c<m;c++)if(c!=a&&c!=b)r[z++]=w[sub(f[c],f[a])];so(r,z);u64 h=(s?0:2)|o;for(int i=0;i<z;i++)h=h<<11|r[i];h|=(u64)(!s)<<62;if(h<best)best=h;}return best;}
typedef struct{u64 k;double t;float w;int i;}Cell;typedef struct{Cell*c;long cap,used;}Tab;
static Tab mk(long cap){Tab t={calloc(cap,sizeof(Cell)),cap,0};return t;}
static Cell*at(Tab*t,u64 k,int make){u64 h=k*0x9E3779B97F4A7C15ULL;h^=h>>29;h*=0xBF58476D1CE4E5B9ULL;h^=h>>32;for(h&=t->cap-1;;h=(h+1)&(t->cap-1)){Cell*c=t->c+h;if(c->k==k+1)return c;if(!c->k){if(!make)return 0;if(++t->used>t->cap*.8){fprintf(stderr,"table full\n");exit(1);}c->k=k+1;return c;}}}
static Tab F,B; // pieces: rest and whether flipped; broken sets: place in the list
// where the pair (a,b) goes to (0,1) or (0,G): the origin, the row of products, the table
typedef struct{int a;const u16*w;const u8(*t)[N];}Map;
static inline Map map(int a,int b){Map m;int d=sub(b,a);if(sq[d]){m.a=a;m.w=mu[inv[d]];m.t=Col[0];}else if(q3){m.a=b;m.w=mu[inv[q-d]];m.t=Col[0];}else{m.a=a;m.w=mu[mu[G][inv[d]]];m.t=Col[1];}return m;}
#define GO(m,x) ((x)==q?q:(m).w[sub(x,(m).a)])
static int color(const int*T){int f[4],m=0;int o=0;for(int i=0;i<4;i++)if(T[i]==q)o=1;else f[m++]=T[i];if(o)f[3]=q;Map p=map(f[0],f[1]);return p.t[GO(p,f[2])][GO(p,f[3])];}
static void paint(const int*T,int c){int f[4],m=0,o=0;for(int i=0;i<4;i++)if(T[i]==q)o=1;else f[m++]=T[i];
  for(int a=0;a<m;a++)for(int b=0;b<m;b++)if(a!=b){int d=sub(f[b],f[a]);if(!sq[d]&&q3)continue;const u16*w=mu[sq[d]?inv[d]:mu[G][inv[d]]];int r[2],z=0;for(int e=0;e<m;e++)if(e!=a&&e!=b)r[z++]=w[sub(f[e],f[a])];if(o)r[z++]=q;Col[!sq[d]][r[0]][r[1]]=Col[!sq[d]][r[1]][r[0]]=c;}
  if(o)for(int a=0;a<3;a++){int u=sub(f[(a+1)%3],f[a]),v=sub(f[(a+2)%3],f[a]);for(int s=1;s<q;s++)if(sq[s]){int x=mu[s][u],y=mu[s][v];Z[x][y]=Z[y][x]=c;}}}
typedef struct{int p[6];}Six;
// all sets of six around T whose fifteen groups all have color c (T itself is taken to have it). Returns how many, and lists them if out is given.
static int around(const int*T0,int c,Six*out){int T[4],k=0,o=0;for(int i=0;i<4;i++)if(T0[i]==q)o=1;else T[k++]=T0[i];if(o)T[3]=q;
  Map a=map(T[0],T[1]),b=map(T[0],T[2]),d=map(T[1],T[2]);const u8*r1=a.t[GO(a,T[2])],*r2=a.t[GO(a,T[3])],*r3=b.t[GO(b,T[3])],*r4=d.t[GO(d,T[3])];int U[N],u=0;u16 A[6][N];
   for(int x=0;x<q;x++){int xa=a.w[sub(x,a.a)];if((r1[xa]^c)|(r2[xa]^c))continue;if((r3[b.w[sub(x,b.a)]]^c)|(r4[d.w[sub(x,d.a)]]^c))continue;if(x==T[0]||x==T[1]||x==T[2]||x==T[3])continue;U[u++]=x;}
  if(!o&&r1[q]==c&&r2[q]==c&&r3[q]==c&&r4[q]==c)U[u++]=q;
  const u8(*t[6])[N];t[0]=a.t;t[1]=b.t;t[2]=d.t;for(int i=0;i<u;i++){int x=U[i];A[0][i]=GO(a,x);A[1][i]=GO(b,x);A[2][i]=GO(d,x);}
  for(int j=0;j<3;j++){if(o){t[3+j]=Z;for(int i=0;i<u;i++)A[3+j][i]=sub(U[i],T[j]);}else{Map e=map(T[j],T[3]);t[3+j]=e.t;for(int i=0;i<u;i++)A[3+j][i]=GO(e,U[i]);}}
  int m=0;for(int i=0;i<u;i++){const u8*s[6];for(int j=0;j<6;j++)s[j]=t[j][A[j][i]];for(int j=i+1;j<u;j++){if((s[0][A[0][j]]^c)|(s[3][A[3][j]]^c))continue;if((s[1][A[1][j]]^c)|(s[2][A[2][j]]^c)|(s[4][A[4][j]]^c)|(s[5][A[5][j]]^c))continue;if(out){if(m>=20000){fprintf(stderr,"too many\n");exit(1);}Six z={{T[0],T[1],T[2],T[3],U[i],U[j]}};out[m]=z;}m++;}}
  return m;}
static const int Q4[15][4]={{0,1,2,3},{0,1,2,4},{0,1,2,5},{0,1,3,4},{0,1,3,5},{0,1,4,5},{0,2,3,4},{0,2,3,5},{0,2,4,5},{0,3,4,5},{1,2,3,4},{1,2,3,5},{1,2,4,5},{1,3,4,5},{2,3,4,5}};
typedef struct{Six s;u64 k;float v;long t;int e;long b;}Br;static Br*L;static int nb;
static double RE,RA,RB,PR,TH,TL;static long TP;static long now;
static void add(Six s){u64 k=name(s.p,6);Cell*c=at(&B,k,1);if(c->i)return;L[nb]=(Br){s,k,-1000,now,0,now};c->i=++nb;if(nb>=1<<20){fprintf(stderr,"list full\n");exit(1);}}
static void del(Six s){u64 k=name(s.p,6);Cell*c=at(&B,k,0);if(!c||!c->i)return;int i=c->i-1;c->i=0;nb--;if(i<nb){L[i]=L[nb];at(&B,L[i].k,0)->i=i+1;}}
static void weigh(Br*r){int c=-1;double bv=1e30;int be=0;for(int e=0;e<15;e++){int T[4];for(int j=0;j<4;j++)T[j]=r->s.p[Q4[e][j]];if(c<0)c=color(T);int a=around(T,c,0),z=around(T,!c,0);Cell*x=at(&F,name(T,4),0);double g=z-a+(x&&x->w>0?x->w*exp2(-(now-x->t)/(RA*nb+RB)):0);if(g<bv){bv=g;be=e;}}r->v=(float)bv;r->e=be;r->t=now;}
static long ds[64];static double dv[64];static int dn,di;
int main(int c,char**v){if(c<15){fprintf(stderr,"see the top of mend.c\n");return 1;}for(char*e=c>15?v[15]:"";*e&&dn<64;){ds[dn]=strtol(e,&e,10);if(*e!=':')break;dv[dn++]=strtod(e+1,&e);if(*e==',')e++;}
setvbuf(stdout,0,_IOLBF,0);q=atoi(v[1]);long wst=atol(v[3]),wfl=atol(v[4]),steps=atol(v[6]);RE=atof(v[7]);RA=atof(v[8]);RB=atof(v[9]);int LK=atoi(v[10]);PR=atof(v[11]);TP=atol(v[12]);TH=atof(v[13]);TL=atof(v[14]);int cb=9999;
  q3=q%4==3;for(int i=1;i<q;i++)sq[M((long)i*i)]=1;inv[1]=1;for(int i=2;i<q;i++)inv[i]=M((long)(q-q/i)*inv[q%i]);G=2;while(sq[G])G++;for(int i=0;i<q;i++)for(int j=0;j<q;j++)mu[i][j]=M((long)i*j);
  char fn[64];sprintf(fn,"wide_%d.bin",q);FILE*f=fopen(fn,"rb");int qq;long m;size_t ok=fread(&qq,4,1,f);ok+=fread(&n,4,1,f);ok+=fread(&m,8,1,f);fseek(f,24*m,SEEK_CUR);ok+=fread(id,4,2*q,f);fclose(f);
  f=fopen(v[2],"r");if(!f){perror(v[2]);return 1;}char b[300];int low=0;u64 S[3];long st,fl;int got=0;while(fgets(b,300,f)){int a,x;if(sscanf(b,"%d %ld %ld %d %d %lx %lx %lx",&a,&st,&fl,&x,&low,S,S+1,S+2)==8&&a==q&&st==wst&&fl==wfl){got=1;break;}}fclose(f);if(!got){printf("no such near miss\n");return 1;}
  for(int i=0;i<n;i++)P[i]=S[i>>6]>>(i&63)&1;for(char*e=v[5];*e>='0'&&*e<='9';){long i=strtol(e,&e,10);if(i>=n){printf("no such part\n");return 1;}P[i]^=1;if(*e==',')e++;}memset(Col,2,sizeof Col);memset(Z,2,sizeof Z);
  for(int g=0;g<2;g++){int h=g?G:1;for(int x=0;x<=q;x++)for(int y=0;y<=q;y++)if(x!=y&&x&&y&&x!=h&&y!=h)Col[g][x][y]=P[part(0,h,x,y)];}for(int x=1;x<q;x++)for(int y=1;y<q;y++)if(x!=y)Z[x][y]=P[part(q,0,x,y)];
  F=mk(1<<23);B=mk(1<<24);L=malloc(sizeof(Br)<<20);static Six o[20000];
  for(int g=0;g<2;g++){int g1=g?G:1;for(int x=1;x<q;x++)if(x!=g1){int T[4]={q,0,g1,x};int z=around(T,color(T),o);for(int j=0;j<z;j++)for(int t=0;t<=q;t++){Six s=o[j];if(t!=q)for(int e=0;e<6;e++){int y=o[j].p[e];s.p[e]=y==q?t:y==t?q:sub(t,inv[sub(y,t)]);}add(s);}}}
  int nb0=nb,best=nb;clock_t t0=clock();printf("%d points, start %ld flip %ld, parts flipped first: %s, %d small broken sets\n",q+1,st,fl,v[5],nb);for(int i=0;i<nb;i++)weigh(L+i);
  int*tl=malloc(16*steps+16);long k;for(k=0;k<steps&&nb;k++){now=k;while(di<dn&&k>=ds[di]){RB=dv[di++];printf("step %ld: b %g\n",k,RB);}int bi=-1;double bv=1e30;
    for(int lk=0;lk<LK;lk++){int i1=0;double v1=1e30;for(int i=0;i<nb;i++){double x=L[i].v-.01*(k-L[i].t)/(1+.02*nb);if(L[i].t==k&&L[i].v>-999)x=L[i].v;x-=PR*(k-L[i].b)/nb;if(x<v1){v1=x;i1=i;}}if(L[i1].t==k&&L[i1].v>-999){bi=i1;break;}weigh(L+i1);{double y=L[i1].v-PR*(k-L[i1].b)/nb;if(y<bv){bv=y;bi=i1;}}}
    int T[4];for(int j=0;j<4;j++)T[j]=L[bi].s.p[Q4[L[bi].e][j]];memcpy(tl+4*k,T,16);int cc=color(T);int a=around(T,cc,o);for(int i=0;i<a;i++)del(o[i]);paint(T,!cc);int z=around(T,!cc,o);int n0=nb;for(int i=0;i<z;i++)add(o[i]);for(int i=n0;i<nb;i++)weigh(L+i);
    Cell*r=at(&F,name(T,4),1);r->w=(float)((r->w>0?r->w*exp2(-(k-r->t)/(RA*nb+RB)):0)+RE*(TP?TH-(TH-TL)*(double)(k%TP)/TP:1));r->t=k;r->i^=1;
    if(nb<best)best=nb;if(nb<cb)cb=nb;if(k%20000==19999){printf("step %ld broken %d, fewest since the last line %d, %.0f s\n",k+1,nb,cb,(double)(clock()-t0)/CLOCKS_PER_SEC);cb=9999;}}
  // the answer: a color for every cross-ratio and half, then one group of four for every piece that ended up flipped
  if(nb==0){char an[160];sprintf(an,"mend_answer_%d.txt",q+1);f=fopen(an,"w");fprintf(f,"# %d points. Colors are kept by the maps x -> sx + t, s a nonzero square mod %d. Point %d is infinity.\n# coordinate: bloom puzzle %d start %ld flip %ld, then mend",q+1,q,q,q,st,fl);for(int i=5;i<c;i++)if(i!=6)fprintf(f," %s",v[i]);fprintf(f,", step %ld\nq %d\n",k,q);
    for(int l=0;l<2*q;l++)if(id[l]>=0)fprintf(f,"c %d %d %d\n",l/2,l&1,P[id[l]]);long z=0;Tab D=mk(1<<22);for(long i=0;i<k;i++){u64 h=name(tl+4*i,4);Cell*y=at(&F,h,0),*x=at(&D,h,1);if(y->i&&!x->i){x->i=1;z++;fprintf(f,"f %d %d %d %d\n",tl[4*i],tl[4*i+1],tl[4*i+2],tl[4*i+3]);}}fclose(f);printf("wrote %s, %ld flipped pieces\n",an,z);}
  printf("END steps %ld broken %d best %d of %d, %.0f s%s\n",k,nb,best,nb0,(double)(clock()-t0)/CLOCKS_PER_SEC,nb?"":" SOLVED");return 0;}
