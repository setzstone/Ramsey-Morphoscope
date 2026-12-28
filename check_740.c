// check_740 <file> [random pairs]      Compile: gcc -O2 -fopenmp check_740.c -o check_740
// Checks an answer file with "c" and "f" lines. It shares no code with the search or with verify_740.py, and leans on little: it writes out the
// color of every single group of four in one big table, then looks for six points whose fifteen groups all match.
//   1) q is prime. The table of all C(q+1,4) colors: one color for each cross-ratio and half (c lines), then every image of every piece is turned over (f lines)
//   2) every color is unchanged by x -> x+1 and by x -> gx for a generator g of the squares, checked on every group
//   3) every six points that hold a given pair, for the pairs {0,1} and {0,n} (n a non-square). Those maps take every six points to one of these
//   4) the same for random pairs, if a number is given. That part leans on no symmetry
// At 740 points it needs 3 GB of memory and takes about 7 minutes on 4 cores.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <omp.h>
static int q,N,iv[2000],issq[2000],lab[2000][2];static uint8_t*T;static long C2[2000],C3[2000],C4[2000];
static long ix(int a,int b,int c,int d){int v[4]={a,b,c,d};for(int i=0;i<3;i++)for(int j=0;j<3-i;j++)if(v[j]>v[j+1]){int t=v[j];v[j]=v[j+1];v[j+1]=t;}return C4[v[3]]+C3[v[2]]+C2[v[1]]+v[0];}
static int get(int a,int b,int c,int d){long i=ix(a,b,c,d);return T[i>>3]>>(i&7)&1;}
static long md(long x){x%=q;return x<0?x+q:x;}
// determinant of points written as (x,1) and infinity as (1,0)
static long det(int a,int b){long au=a==q?1:a,av=a!=q,bu=b==q?1:b,bv=b!=q;return md(au*bv-av*bu);}
static int basecol(int a,int b,int c,int d){long l=md(md(det(a,c)*det(b,d))*iv[md(det(a,d)*det(b,c))]);int s=!issq[md(md(det(a,b)*det(b,c))*det(c,a))];int k=lab[l][s];if(k<0){printf("NOT VALID: no color for %ld %d\n",l,s);exit(1);}return k;}
static long pairs(int p,int r){long bad=0;int*o=malloc(4*N);int m=0;for(int x=0;x<N;x++)if(x!=p&&x!=r)o[m++]=x;
#pragma omp parallel for schedule(dynamic,4) reduction(+:bad)
  for(int i=0;i<m;i++)for(int j=i+1;j<m;j++){int a=o[i],b=o[j],c=get(p,r,a,b);int U[2000],u=0;for(int k=j+1;k<m;k++){int x=o[k];if(get(p,r,a,x)==c&&get(p,r,b,x)==c&&get(p,a,b,x)==c&&get(r,a,b,x)==c)U[u++]=x;}
    for(int s=0;s<u;s++)for(int t=s+1;t<u;t++){int x=U[s],y=U[t];if(get(p,r,x,y)==c&&get(p,a,x,y)==c&&get(p,b,x,y)==c&&get(r,a,x,y)==c&&get(r,b,x,y)==c&&get(a,b,x,y)==c)bad++;}}
  free(o);return bad;}
int main(int c,char**v){if(c<2){fprintf(stderr,"check_740 <file> [random pairs]\n");return 2;}FILE*f=fopen(v[1],"r");if(!f){perror(v[1]);return 2;}char b[300];memset(lab,-1,sizeof lab);int*F=malloc(16*4000000);long nf=0;while(fgets(b,300,f)){int x,y,z,w;if(b[0]=='#'||b[0]=='\n')continue;
    if(sscanf(b,"q %d",&x)==1&&!q&&x>6&&x<1999)q=x;else if(sscanf(b,"c %d %d %d",&x,&y,&z)==3&&x>1&&x<q&&y>=0&&y<2&&z>=0&&z<2&&lab[x][y]<0)lab[x][y]=z;
    else if(sscanf(b,"f %d %d %d %d",&x,&y,&z,&w)==4&&x>=0&&y>=0&&z>=0&&w>=0&&x<=q&&y<=q&&z<=q&&w<=q&&x!=y&&x!=z&&x!=w&&y!=z&&y!=w&&z!=w&&nf<4000000){F[4*nf]=x;F[4*nf+1]=y;F[4*nf+2]=z;F[4*nf+3]=w;nf++;}
    else{printf("NOT VALID: bad line %s",b);return 1;}}
  if(!q){puts("NOT VALID: no q");return 1;}for(int k=2;k*k<=q;k++)if(q%k==0){puts("NOT VALID: q is not prime");return 1;}for(int l=2;l<q;l++)if(lab[l][0]<0||lab[l][1]<0){puts("NOT VALID: a cross-ratio has no color");return 1;}
  N=q+1;for(long i=1;i<q;i++){issq[i*i%q]=1;for(long j=1;j<q;j++)if(i*j%q==1)iv[i]=j;}for(long i=0;i<2000;i++){C2[i]=i*(i-1)/2;C3[i]=i*(i-1)*(i-2)/6;C4[i]=i*(i-1)*(i-2)/6*(i-3)/4;}
  long tot=C4[N];T=calloc(tot/8+8,1);if(!T){puts("not enough memory");return 2;}printf("%d points, %ld groups of four, %ld flipped pieces\n",N,tot,nf);
#pragma omp parallel for schedule(dynamic,1)
  for(int d=3;d<N;d++)for(int e=2;e<d;e++)for(int g=1;g<e;g++)for(int a=0;a<g;a++)if(basecol(a,g,e,d)){long i=C4[d]+C3[e]+C2[g]+a;__atomic_fetch_or(T+(i>>3),1<<(i&7),__ATOMIC_RELAXED);}
  // the coloring must give all 24 orders one color
  srand(1);for(int k=0;k<300000;k++){int p[4];for(int i=0;i<4;i++){again:p[i]=rand()%N;for(int j=0;j<i;j++)if(p[j]==p[i])goto again;}for(int i=3;i>0;i--){int j=rand()%(i+1),t=p[i];p[i]=p[j];p[j]=t;}if(basecol(p[0],p[1],p[2],p[3])!=get(p[0],p[1],p[2],p[3])){printf("NOT VALID: order matters\n");return 1;}}
  // turn over every image of every flipped piece, each group of four at most once per piece
  uint8_t*S=calloc(tot/8+8,1);if(!S){puts("not enough memory");return 2;}long turned=0;for(long k=0;k<nf;k++){
#pragma omp parallel for reduction(+:turned)
    for(int s=1;s<q;s++)if(issq[s])for(int t=0;t<q;t++){int p[4];for(int i=0;i<4;i++)p[i]=F[4*k+i]==q?q:(int)(((long)s*F[4*k+i]+t)%q);long i=ix(p[0],p[1],p[2],p[3]);if(!(__atomic_fetch_or(S+(i>>3),1<<(i&7),__ATOMIC_RELAXED)>>(i&7)&1)){__atomic_fetch_xor(T+(i>>3),1<<(i&7),__ATOMIC_RELAXED);turned++;}}}
  printf("groups turned over: %ld\n",turned);int g=2;for(;;g++){long x=1;int o=0;do{x=x*g%q;o++;}while(x!=1);if(o==(q-1)/2)break;}
  long diff=0;
#pragma omp parallel for schedule(dynamic,1) reduction(+:diff)
  for(int d=3;d<N;d++)for(int e=2;e<d;e++)for(int h=1;h<e;h++)for(int a=0;a<h;a++){long i=C4[d]+C3[e]+C2[h]+a;int k=T[i>>3]>>(i&7)&1;
#define A1(x) ((x)==q?q:((x)+1)%q)
#define A2(x) ((x)==q?q:(int)((long)(x)*g%q))
    diff+=get(A1(a),A1(h),A1(e),A1(d))!=k;diff+=get(A2(a),A2(h),A2(e),A2(d))!=k;}
  printf("colors changed by the maps: %ld\n",diff);int ns=2;while(issq[ns])ns++;long bad=pairs(0,1);long bad2=pairs(0,ns);printf("broken sets of six holding 0 and 1: %ld, holding 0 and %d: %ld\n",bad,ns,bad2);
  int R=c>2?atoi(v[2]):0;for(int k=0;k<R;k++){int x=rand()%N,y=rand()%N;if(x==y)continue;long z=pairs(x,y);bad+=z;printf("holding %d and %d: %ld\n",x,y,z);}
  if(diff||bad||bad2){printf("NOT VALID\n");return 1;}printf("VALID: %d points, no six match all the way through\n",N);return 0;}

