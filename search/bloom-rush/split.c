// SPLIT: picks the parts of a near miss that are worth taking apart. It lets every part hold both colors at once, in any share. If the pieces of a part are
// spread evenly, a small set of six is broken with a chance that follows from the shares of its fifteen parts. The shares move, step by step, toward the balance
// between two pulls: fewer broken sets, and more ways to spread the pieces. A part whose share settles near 0 or 1 is held in that color. The rest are free.
// split <q> <near-miss file> <start> <flip> <spare> <out file>       needs wide_<q>.bin from ./build q. Takes a few minutes on one core
//   spare   a part is free when its share settles between spare and 1 - spare
// The out file has one number for each part: 0 or 1 = held in that color, 2 = free. No random numbers are used.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64;typedef uint8_t u8;
static int q,n,G,id[4096],inv[2048];static char sq[2048];
static inline int M(long a){return (int)(a%q);}static inline int sub(int a,int b){int d=a-b;return d<0?d+q:d;}
static inline int br(int a,int b){return a==q?(b==q?0:1):b==q?q-1:sub(a,b);}
static int part(int a,int b,int c,int d){int l=M((long)M((long)br(a,c)*br(b,d))*inv[M((long)br(a,d)*br(b,c))]),s=!sq[M((long)M((long)br(a,b)*br(b,c))*br(c,a))];return id[2*l+s];}
// a kind of six: its fifteen parts in order, and how many sets of six have them (counted per q+1)
typedef struct{u8 g[15],full;float w;}Kind;static Kind*R;static long nr;static u64(*K)[3];
static double size[192];          // pieces in each part, counted per q+1
#define CAP (1L<<23)
static void list_kinds(void){Kind*t=calloc(CAP,sizeof(Kind));u8*A[3];for(int i=0;i<3;i++)A[i]=malloc((size_t)q*q);
  // every set of six can be moved to hold infinity, 0 and 1, or infinity, 0 and G (a non-square)
  for(int h=0;h<2;h++){int g=h?G:1;
    for(int x=0;x<q;x++)for(int y=0;y<q;y++)if(x!=y){if(x&&y)A[0][x*q+y]=part(q,0,x,y);if(x!=g&&y!=g)A[1][x*q+y]=part(q,g,x,y);if(x&&y&&x!=g&&y!=g)A[2][x*q+y]=part(0,g,x,y);}
    for(int x=1;x<q;x++)if(x!=g){int px=part(q,0,g,x);size[px]+=1./24;
      for(int y=x+1;y<q;y++)if(y!=g){int py=part(q,0,g,y),a=A[0][x*q+y],b=A[1][x*q+y],c=A[2][x*q+y];
        for(int z=y+1;z<q;z++)if(z!=g){u8 v[15]={px,py,part(q,0,g,z),a,b,c,A[0][x*q+z],A[1][x*q+z],A[2][x*q+z],A[0][y*q+z],A[1][y*q+z],A[2][y*q+z],part(q,x,y,z),part(0,x,y,z),part(g,x,y,z)};
          for(int i=1;i<15;i++){u8 k=v[i];int j=i;while(j&&v[j-1]>k){v[j]=v[j-1];j--;}v[j]=k;}
          u64 k0,k1=0;memcpy(&k0,v,8);memcpy(&k1,v+8,7);u64 H=(k0*0x9E3779B97F4A7C15ULL)^(k1*0xC2B2AE3D27D4EB4FULL);H^=H>>31;H*=0xBF58476D1CE4E5B9ULL;H^=H>>29;
          for(long i=H&(CAP-1);;i=(i+1)&(CAP-1)){if(!t[i].full){if(++nr>CAP*.8){fprintf(stderr,"table full\n");exit(1);}memcpy(t[i].g,v,15);t[i].full=1;}if(!memcmp(t[i].g,v,15)){t[i].w++;break;}}}}}}
  long m=0;for(long i=0;i<CAP;i++)if(t[i].full){t[m]=t[i];t[m++].w/=120;}R=t;
  K=calloc(nr,24);for(long i=0;i<nr;i++)for(int j=0;j<15;j++)K[i][R[i].g[j]>>6]|=1ULL<<(R[i].g[j]&63);for(int i=0;i<3;i++)free(A[i]);}
// d: how the expected number of broken sets grows with the share x of each part. A share within WHOLE of 0 or 1 counts as whole
#define WHOLE .02f
static void slope(const float*x,double*d){memset(d,0,8*n);float y[192];u64 H[2][3]={{0}};for(int i=0;i<n;i++){y[i]=1-x[i];if(x[i]<WHOLE)H[0][i>>6]|=1ULL<<(i&63);if(y[i]<WHOLE)H[1][i>>6]|=1ULL<<(i&63);}
  for(long r=0;r<nr;r++)for(int s=0;s<2;s++){u64 a=K[r][0]&H[s][0],b=K[r][1]&H[s][1],c=K[r][2]&H[s][2];int v=(a!=0)+(b!=0)+(c!=0);if(v>1||(v==1&&((a&(a-1))|(b&(b-1))|(c&(c-1)))))continue;
    const float*z=s?y:x;const u8*g=R[r].g;float w=s?-R[r].w:R[r].w;
    if(v){int p=a?__builtin_ctzll(a):b?64+__builtin_ctzll(b):128+__builtin_ctzll(c),m=0;float t=1;for(int i=0;i<15;i++)if(g[i]==p)m++;else t*=z[g[i]];if(m==1)d[p]+=w*t;continue;}
    float p[16],t=1,u=1;for(int i=0;i<15;i++){p[i]=t;t*=z[g[i]];}
    for(int i=14;i>=0;){int j=i;float zz=z[g[i]],m=1;while(j>=0&&g[j]==g[i])j--;float rest=p[j+1]*u;for(int k=i-j;k>1;k--)m*=zz;d[g[i]]+=w*(i-j)*rest*m;u*=m*zz;i=j;}}}
int main(int c,char**v){if(c<7){fprintf(stderr,"see the top of split.c\n");return 1;}q=atoi(v[1]);long start=atol(v[3]),flip=atol(v[4]);double spare=atof(v[5]);
  for(int i=1;i<q;i++)sq[M((long)i*i)]=1;inv[1]=1;for(int i=2;i<q;i++)inv[i]=M((long)(q-q/i)*inv[q%i]);G=2;while(sq[G])G++;
  char b[300];sprintf(b,"wide_%d.bin",q);FILE*f=fopen(b,"rb");if(!f){perror(b);return 1;}int qq;long m;size_t ok=fread(&qq,4,1,f);ok+=fread(&n,4,1,f);ok+=fread(&m,8,1,f);fseek(f,24*m,SEEK_CUR);ok+=fread(id,4,2*q,f);fclose(f);
  f=fopen(v[2],"r");if(!f){perror(v[2]);return 1;}u64 S[3];int got=0;while(fgets(b,300,f)){int a,x,y;long s,t;if(sscanf(b,"%d %ld %ld %d %d %lx %lx %lx",&a,&s,&t,&x,&y,S,S+1,S+2)==8&&a==q&&s==start&&t==flip){got=1;break;}}fclose(f);if(!got){puts("no such near miss");return 1;}
  list_kinds();double h[192],d[192],pieces=0;float x[192];int nf=0;for(int p=0;p<n;p++)h[p]=(S[p>>6]>>(p&63)&1)?3.5:-3.5;   // h: the log of share / (1 - share)
  for(int t=0;t<120;t++){for(int p=0;p<n;p++)x[p]=(float)(1/(1+exp(-h[p])));slope(x,d);
    for(int p=0;p<n;p++){double w=(t<30?.4:.2)*(-d[p]/size[p]-h[p]);if(w>.8)w=.8;if(w<-.8)w=-.8;h[p]+=w;if(h[p]>9)h[p]=9;if(h[p]<-9)h[p]=-9;}}
  double gap=1;f=fopen(v[6],"w");for(int p=0;p<n;p++){double e=x[p]<.5?x[p]:1-x[p];int s=e>=spare?2:x[p]>.5;if(fabs(log(e/spare))<gap)gap=fabs(log(e/spare));fprintf(f,"%d ",s);if(s==2){nf++;pieces+=size[p]*(q+1);}}fprintf(f,"\n");fclose(f);
  printf("%d points: %ld kinds of six, %d of %d parts free, with about %.0f pieces under the maps with square s\n",q+1,nr,nf,n,pieces);if(getenv("SHOW"))for(int p=0;p<n;p++)printf("%d %.5f\n",p,x[p]);return 0;}
