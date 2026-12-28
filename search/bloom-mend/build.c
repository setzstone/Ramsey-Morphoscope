// ./build q [pgl]  writes wide_q.bin: parts and rules for q+1 points, q a prime or a prime power, with the smaller symmetry group PSL(2,q).
// An ordered group of four (a,b,c,d) is known up to PSL(2,q) by its cross-ratio l, the place d goes when a,b,c go to infinity,0,1, and by
// whether the product of brackets [ab][bc][ca] is a square (s=0) or not (s=1). Reordering the four points links these labels; each linked
// set is one part. With "pgl" the two values of s are linked too, which gives the parts of the puzzle with full symmetry.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int q,p,e,poly[8],*lg,*ex,Q;static short*sb; // sb[a*q+b]=a-b
static int add1(int a,int b){int r=0,m=1;while(a||b){r+=(a%p+b%p)%p*m;a/=p;b/=p;m*=p;}return r;}
static int neg1(int a){int r=0,m=1;while(a){r+=(p-a%p)%p*m;a/=p;m*=p;}return r;}
static int mulx(int a){int hi=a/(q/p),r=a%(q/p)*p;for(int k=0;k<hi;k++)for(int i=0,m=1;i<e;i++,m*=p)r=add1(r,(p-poly[i])%p*m);return r;} // times x, x^e = -sum poly_i x^i
static int field(int qq){q=qq;Q=q-1;for(p=2;q%p;p++);e=0;for(int t=q;t>1;t/=p){if(t%p)return 0;e++;}lg=calloc(q,4);ex=malloc(8*q);
  if(e==1){for(int g=2;g<q;g++){long t=1;int k=0;do{ex[k++]=t;t=t*g%q;}while(t!=1);if(k==Q)break;}}
  else{int ok=0;for(int c=1;c<q&&!ok;c++){int t=c;for(int i=0;i<e;i++){poly[i]=t%p;t/=p;}if(!poly[0])continue;int a=1,k=0;do{ex[k++]=a;a=mulx(a);}while(a!=1&&a&&k<Q);if(a==1&&k==Q)ok=1;}if(!ok)return 0;}
  for(int i=0;i<Q;i++){lg[ex[i]]=i;ex[i+Q]=ex[i];}
  sb=malloc(2L*q*q);for(int b=0;b<q;b++){int nb=neg1(b);for(int a=0;a<q;a++)sb[a*q+b]=e==1?(a-b+q)%q:add1(a,nb);}return 1;}
#define SUB(a,b) sb[(a)*q+(b)]
static int MD(int t){t%=Q;return t<0?t+Q:t;}
// log of the bracket [xy]; infinity is q. [inf,y]=1, [x,inf]=-1
static int mone;static int br(int x,int y){return x==q?0:y==q?mone:lg[SUB(x,y)];}
static int*uf;static int fd(int x){while(uf[x]!=x)x=uf[x]=uf[uf[x]];return x;}
static int node(int a,int b,int c,int d){ // (a,b,c)->(inf,0,1): l=[bd][ac]/([ad][bc])
  int l=ex[MD(br(b,d)+br(a,c)-br(a,d)-br(b,c))];int s=(br(a,b)+br(b,c)+br(c,a))&1;return 2*l+s;}
int main(int c,char**v){if(c<2||!field(atoi(v[1]))||!(q&1)){fprintf(stderr,"q must be an odd prime or prime power\n");return 1;}int tw2=c>2&&!strcmp(v[2],"twist"),pgl=c>2&&!strncmp(v[2],"pgl",3),fr=c>3?atoi(v[3]):0; // fr: also link l with l^(p^fr), for prime powers

  mone=lg[SUB(0,1)];int one=1;uf=malloc(8*q);for(int i=0;i<2*q;i++)uf[i]=i;
  for(int l=0;l<q;l++){if(l==0||l==one)continue;int P[4]={q,0,one,l};if(node(P[0],P[1],P[2],P[3])!=2*l+(node(P[0],P[1],P[2],P[3])&1)){fprintf(stderr,"cross-ratio bug\n");return 1;}
    // (inf,0,1,l) has some s0; the other s is reached by scaling with a non-square g: (inf,0,g,g*l)
    for(int tw=0;tw<2;tw++){int g=tw?ex[1]:one;int T[4]={q,0,g,ex[lg[g]+lg[l]]};int n0=node(T[0],T[1],T[2],T[3]);
      for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int cc=0;cc<4;cc++){int d=6-a-b-cc;if(a==b||a==cc||b==cc||d<0||d>3||d==a||d==b||d==cc)continue;int n1=node(T[a],T[b],T[cc],T[d]);uf[fd(n1)]=fd(n0);}}
    if(pgl)uf[fd(2*l)]=fd(2*l+1);if(fr){int t=lg[l];for(int i=0;i<fr;i++)t=MD((int)((long)t*p%Q));for(int s=0;s<2;s++)uf[fd(2*l+s)]=fd(2*ex[t]+(s^tw2));}} // "twist": the field map goes together with a switch of square class
  int*id=malloc(8*q);for(int i=0;i<2*q;i++)id[i]=-1;int n=0;for(int l=0;l<q;l++)if(l!=0&&l!=one)for(int s=0;s<2;s++){int r=fd(2*l+s);if(id[r]<0)id[r]=n++;id[2*l+s]=id[r];}
  int two=0;for(int l=0;l<q;l++)if(l!=0&&l!=one&&id[2*l]!=id[2*l+1])two++;
  if(n>192){fprintf(stderr,"%d parts is more than medium.h holds\n",n);return 1;}
  long HS=1L<<24;u64*h=calloc(HS*3,8);long m=0;
#define S(M,i) M[(i)>>6]|=1ULL<<((i)&63)
  // PSL carries any three points to infinity,0,1 or to infinity,0,g (g a non-square). The second case is the first with every s switched.
  int B[6][6];
  int L[2000];for(int i=0,k=0;i<q;i++)if(i!=0&&i!=one)L[k++]=i;int nL=q-2;
  // tables for groups with two or three of infinity,0,1
  #define N2(a,b,cc,d) (id[node(a,b,cc,d)]|id[node(a,b,cc,d)^1]<<8)
  unsigned short*T3=malloc(2L*q),*T2[3];for(int i=0;i<3;i++)T2[i]=malloc(2L*q*q);int F[3]={q,0,one},PR[3][2]={{0,1},{0,2},{1,2}};
  for(int i=0;i<nL;i++){int x=L[i];T3[x]=N2(q,0,one,x);for(int j=0;j<nL;j++)if(j!=i)for(int k=0;k<3;k++)T2[k][x*q+L[j]]=N2(F[PR[k][0]],F[PR[k][1]],x,L[j]);}
  int*lb=malloc(4L*q*q);for(int a=0;a<q;a++)for(int b=0;b<q;b++)lb[a*q+b]=a==b?0:lg[SUB(a,b)];
  int*nl=malloc(4L*3*Q*2);
  for(int i=0;i<nL;i++){int x=L[i];for(int j=i+1;j<nL;j++){int y=L[j];int U[2][6];int t0=T3[x],t1=T3[y];u64 b0[2][3]={{0}};
    #define P2(t) {S(b0[0],(t)&255);S(b0[1],(t)>>8);}
    P2(t0)P2(t1)for(int k=0;k<3;k++)P2(T2[k][x*q+y])
    for(int k=j+1;k<nL;k++){int z=L[k];u64 M[2][3];memcpy(M,b0,sizeof M);
      #define P3(t) {int _v=(t);S(M[0],_v&255);S(M[1],_v>>8);}
      P3(T3[z])for(int a=0;a<3;a++){P3(T2[a][x*q+z])P3(T2[a][y*q+z])}
      // groups f,x,y,z: node(f,x,y,z)=[xz][fy]/([fz][xy]), s=[fx][xy][yf]
      int xy=lb[x*q+y],xz=lb[x*q+z];for(int a=0;a<3;a++){int f=F[a],fx,fy,fz,yf;if(a==0){fx=fy=fz=0;yf=mone;}else{fx=lb[f*q+x];fy=lb[f*q+y];fz=lb[f*q+z];yf=lb[y*q+f];}
        int t=xz+fy-fz-xy;if(t<0)t+=Q;if(t<0)t+=Q;if(t>=Q)t-=Q;int nd=2*ex[t]+((fx+xy+yf)&1);P3(id[nd]|id[nd^1]<<8)}
      for(int w=0;w<((q&3)==3&&!pgl?1:pgl?1:2);w++){u64*W=M[w];u64 kk=(W[0]*0x9E3779B97F4A7C15ULL)^(W[1]*0xC2B2AE3D27D4EB4FULL)^(W[2]*0x165667B19E3779F9ULL);kk^=kk>>29;kk*=0xBF58476D1CE4E5B9ULL;kk^=kk>>32;long at=kk&(HS-1);
        while(1){u64*s=h+3*at;if(!(s[0]|s[1]|s[2])){memcpy(s,W,24);m++;break;}if(s[0]==W[0]&&s[1]==W[1]&&s[2]==W[2])break;at=(at+1)&(HS-1);}}
      if(m>HS*0.7){fprintf(stderr,"too many rules\n");return 1;}}}}
  u64*R=malloc(24*m);long k=0,cnt[16]={0};
#define ONES(t) (__builtin_popcountll((t)[0])+__builtin_popcountll((t)[1])+__builtin_popcountll((t)[2]))
  for(int s=1;s<=15;s++)for(long i=0;i<HS;i++){u64*t=h+3*i;if((t[0]|t[1]|t[2])&&ONES(t)==s){memcpy(R+3*k,t,24);k++;cnt[s]++;}}
  long small=0,dd=0;for(int s=1;s<=8;s++)small+=cnt[s];char*dead=calloc(m,1);
  for(long i=0;i<m;i++){u64*t=R+3*i;for(long j=0;j<small&&j<i;j++){if(dead[j])continue;u64*w=R+3*j;if((w[0]&~t[0])==0&&(w[1]&~t[1])==0&&(w[2]&~t[2])==0){dead[i]=1;dd++;break;}}}
  long left[16]={0};double lam=0;for(long i=0;i<m;i++)if(!dead[i]){int o=ONES(R+3*i);left[o]++;lam+=2.0/(1L<<o);}
  char fn[64];sprintf(fn,"wide_%d%s%s.bin",q,pgl?"_pgl":tw2?"_twist":"",fr?v[3]:"");FILE*f=fopen(fn,"wb");long mm=m-dd;fwrite(&q,4,1,f);fwrite(&n,4,1,f);fwrite(&mm,8,1,f);for(long i=0;i<m;i++)if(!dead[i])fwrite(R+3*i,24,1,f);fwrite(id,4,2*q,f);fwrite(poly,4,8,f);fclose(f);
  printf("%s: %d points, %d parts (%d cross-ratios split), %ld rules, start load %.1f, room %.1f, sizes",fn,q+1,n,two,mm,lam,n*0.693147-lam);for(int s=1;s<16;s++)if(left[s])printf(" %d:%ld",s,left[s]);printf("\n");
  if(cnt[1])printf("WARNING: some six points share a single part, so this size can never be solved this way\n");return 0;}
