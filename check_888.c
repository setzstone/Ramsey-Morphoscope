// check_888 <answer file> : a separate check of an R(5,7;4) coloring. It shares no code with the search.
// It works with real points and the cross-ratio computed by modular arithmetic (no logarithms, no class list).
// 1. The six cross-ratios that four points can give, in any order, must have one color. This is checked for every cross-ratio.
//    Projective maps never change a cross-ratio. Random groups and maps are tried too, to catch a slip in this program.
// 2. A projective map carries any three points to infinity, 0 and 1, so it is enough to check every set of five and seven that holds those three.
//    Every such set is reached: points are added in increasing order and a set is dropped only when some group of four in it has the other color.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int q,inv[4096];static signed char col[4096];
static long d(int u,int w){return u==q||w==q?1:((u-w)%q+q)%q;}
static int color(int a,int b,int c,int e){long r=d(a,c)*d(b,e)%q*inv[d(a,e)]%q*inv[d(b,c)]%q;return col[r];}
static int map(int*M,int x){long u,v;if(x==q){u=M[0];v=M[2];}else{u=((long)M[0]*x+M[1])%q;v=((long)M[2]*x+M[3])%q;}return v?(int)(u*inv[v]%q):q;}
int main(int c,char**v){if(c<2){fprintf(stderr,"check_888 <answer file>\n");return 2;}FILE*f=fopen(v[1],"r");char l[512];memset(col,-1,sizeof col);if(!f){perror(v[1]);return 2;}while(fgets(l,512,f)){int a,b;if(*l=='#')continue;if(sscanf(l,"q %d",&a)==1)q=a;else if(sscanf(l,"%d %d",&a,&b)==2){if(a<2||a>=4096||a>=q||b<0||b>1||col[a]>=0){puts("NOT VALID: bad line");return 1;}col[a]=b;}}
 if(q<5||q>=4096){puts("NOT VALID: q is missing or past 4095, the most this program takes");return 1;}
 for(int k=2;k*k<=q;k++)if(q%k==0){puts("NOT VALID: q is not prime");return 1;}
 for(int a=2;a<q;a++)if(col[a]<0){puts("NOT VALID: table incomplete");return 1;}
 for(int a=1;a<q;a++){long r=1,b=a;for(int e=q-2;e;e>>=1,b=b*b%q)if(e&1)r=r*b%q;inv[a]=r;}
 for(int l=2;l<q;l++){long i1=inv[(q+1-l)%q],i2=inv[l-1],o[5]={inv[l],(q+1-l)%q,i1,l*i2%q,(l-1)*(long)inv[l]%q};for(int i=0;i<5;i++)if(col[o[i]]!=col[l]){puts("NOT VALID: color depends on the order");return 1;}}
 srand(7);for(int t=0;t<2000000;t++){int p[4];for(int i=0;i<4;i++){int ok;do{p[i]=rand()%(q+1);ok=1;for(int j=0;j<i;j++)ok&=p[i]!=p[j];}while(!ok);}int k=color(p[0],p[1],p[2],p[3]);
   for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int e=0;e<4;e++)if(a!=b&&a!=e&&b!=e&&color(p[a],p[b],p[e],p[6-a-b-e])!=k){puts("NOT VALID: color depends on the order");return 1;}
   int M[4];do for(int i=0;i<4;i++)M[i]=rand()%q;while(((long)M[0]*M[3]-(long)M[1]*M[2])%q==0);if(color(map(M,p[0]),map(M,p[1]),map(M,p[2]),map(M,p[3]))!=k){puts("NOT VALID: a projective map changed a color");return 1;}}
 long bad5=0,bad7=0,n5=0,n6=0;
 for(int side=1;side>=0;side--){int want=side?5:7;
#pragma omp parallel for schedule(dynamic,1) reduction(+:bad5,bad7,n5,n6)
  for(int x=2;x<q;x++){if(color(q,0,1,x)!=side)continue;int*L[2];for(int i=0;i<2;i++)L[i]=malloc(4*q);
    int S[7]={q,0,1,x};int n=0;for(int y=x+1;y<q;y++)if(color(q,0,1,y)==side&&color(q,0,x,y)==side&&color(q,1,x,y)==side&&color(0,1,x,y)==side)L[0][n++]=y;
    if(want==5){bad5+=n;}
    else for(int i=0;i<n;i++){int y=S[4]=L[0][i];n5++;int m=0;
#define FIT(k,z) ({int ok=1;for(int a=0;a<k-1&&ok;a++)for(int b=a+1;b<k-1&&ok;b++)ok=color(S[a],S[b],S[k-1],z)==side;ok;})
      for(int j=i+1;j<n;j++)if(FIT(5,L[0][j]))L[1][m++]=L[0][j];
      for(int j=0;j<m;j++){S[5]=L[1][j];n6++;for(int k=j+1;k<m;k++)if(FIT(6,L[1][k]))bad7++;}}
    free(L[0]);free(L[1]);}}
 printf("sets with infinity, 0 and 1: %ld fives all A; sevens all B: %ld (from %ld fives and %ld sixes all B)\n",bad5,bad7,n5,n6);
 if(bad5+bad7){puts("NOT VALID");return 1;}printf("VALID: %d points, no five all A, no seven all B, so R(5,7;4) >= %d\n",q+1,q+2);return 0;}
