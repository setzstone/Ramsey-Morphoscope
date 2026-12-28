// A second, separate check of an answer file. Shares no code with the hunt or with verify_710.py.
// Points of the projective line are pairs [u:v]. The cross-ratio of four points is (ac)(bd)/((ad)(bc)) with (xy) = xu*yv - xv*yu.
// check_710 <file> [random triples] : 1) q is prime, and all six cross-ratios that four points can give, in any order, have one color, for every cross-ratio
//   2) on 200000 random groups, all 24 orders and one random projective map leave the color the same. The cross-ratio itself guarantees this.
//      The test is there to catch a slip in this program.
//   3) for the triple infinity,0,1 and for some random triples, every six points that contain the triple are checked one by one, all 15 groups.
//      A projective map carries any three points to infinity, 0 and 1, so that one triple is enough. The random ones are extra.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int q,col[2000],inv[2000],U[2000],V[2000];
static int br(int a,int b){return (int)((((long)U[a]*V[b]-(long)V[a]*U[b])%q+q)%q);}
static int color(int a,int b,int c,int d){long n=(long)br(a,c)*br(b,d)%q,m=(long)br(a,d)*br(b,c)%q;int l=(int)(n*inv[m]%q);if(l<2){printf("bad cross-ratio\n");exit(1);}return col[l];}
static int map(const int*M,int x){long u=((long)M[0]*U[x]+(long)M[1]*V[x])%q,w=((long)M[2]*U[x]+(long)M[3]*V[x])%q;return w?(int)(u*inv[w]%q):q;}
int main(int c,char**v){if(c<2){fprintf(stderr,"check_710 <file> [random triples]\n");return 2;}memset(col,-1,sizeof col);FILE*f=fopen(v[1],"r");if(!f){perror(v[1]);return 2;}
  char s[400];while(fgets(s,400,f)){int a,b;if(s[0]=='#')continue;if(sscanf(s,"q %d",&a)==1){q=a;continue;}if(sscanf(s,"%d %d",&a,&b)==2){if(a<2||a>=1999||b<0||b>1||col[a]>=0){puts("NOT VALID: bad line");return 1;}col[a]=b;}}
  if(q<5||q>1998){puts("NOT VALID: q is missing or past 1998, the most this program takes");return 1;}for(int k=2;k*k<=q;k++)if(q%k==0){puts("NOT VALID: q is not prime");return 1;}
  int N=q+1;for(int i=2;i<q;i++)if(col[i]!=0&&col[i]!=1){printf("table incomplete at %d\n",i);return 1;}
  for(int i=1;i<q;i++)for(int j=1;j<q;j++)if((long)i*j%q==1)inv[i]=j;
  for(int l=2;l<q;l++){long i1=inv[(q+1-l)%q],i2=inv[l-1],o[5]={inv[l],(q+1-l)%q,i1,l*i2%q,(l-1)*(long)inv[l]%q};for(int i=0;i<5;i++)if(col[o[i]]!=col[l]){puts("NOT VALID: color depends on the order");return 1;}}
  for(int i=0;i<q;i++){U[i]=i;V[i]=1;}U[q]=1;V[q]=0;srand(12345);
  for(int t=0;t<200000;t++){int p[4];for(int i=0;i<4;i++){again:p[i]=rand()%N;for(int j=0;j<i;j++)if(p[j]==p[i])goto again;}int k=color(p[0],p[1],p[2],p[3]);
    for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int e=0;e<4;e++)for(int g=0;g<4;g++){if(a==b||a==e||a==g||b==e||b==g||e==g)continue;if(color(p[a],p[b],p[e],p[g])!=k){printf("NOT VALID: order changes a color\n");return 1;}}
    int M[4];do for(int i=0;i<4;i++)M[i]=rand()%q;while(((long)M[0]*M[3]-(long)M[1]*M[2])%q==0);if(color(map(M,p[0]),map(M,p[1]),map(M,p[2]),map(M,p[3]))!=k){printf("NOT VALID: a projective map changes a color\n");return 1;}}
  printf("%d points. q is prime. The order of the four points never changes a color (all cross-ratios), and neither did 200000 random projective maps.\n",N);
  int T=1+(c>2?atoi(v[2]):0);static unsigned char C2[3][2000][2000];long total=0;
  for(int t=0;t<T;t++){int p[3]={q,0,1};if(t)for(int i=0;i<3;i++){ag:p[i]=rand()%N;for(int j=0;j<i;j++)if(p[j]==p[i])goto ag;}
    int L[2000],n=0;for(int i=0;i<N;i++)if(i!=p[0]&&i!=p[1]&&i!=p[2])L[n++]=i;
    static unsigned char tr[2000];for(int i=0;i<n;i++)tr[i]=color(p[0],p[1],p[2],L[i]);
    int pr[3][2]={{0,1},{0,2},{1,2}};for(int k=0;k<3;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j)C2[k][i][j]=color(p[pr[k][0]],p[pr[k][1]],L[i],L[j]);
    long bad=0,cnt=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){cnt++;int s=tr[i]+tr[j]+tr[k];if(s!=0&&s!=3)continue; // 3 groups with the whole triple
      for(int x=0;x<3;x++)s+=C2[x][i][j]+C2[x][i][k]+C2[x][j][k];if(s!=0&&s!=12)continue;                              // 9 groups with a pair of it
      for(int x=0;x<3;x++)s+=color(p[x],L[i],L[j],L[k]);if(s==0||s==15)bad++;}                                             // 3 groups with one of it
    total+=cnt;printf("triple %d,%d,%d: %ld sets of six, %ld all one color\n",p[0],p[1],p[2],cnt,bad);if(bad){printf("NOT VALID\n");return 1;}}
  printf("VALID by the second check: %ld sets of six\n",total);return 0;}
