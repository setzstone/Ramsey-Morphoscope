// MORPHOSCOPE: one morphoscope, pointed at a puzzle by a config file.
//
//   morphoscope replay <config> [minutes]                              run the config's first setting from its start. If it lands, write the answer
//   morphoscope hunt   <config> <minutes> [cores] [seconds per start]  the same setting on one new start after another, on every core, until one lands
//   morphoscope race   <config> <million flips> <starts> [cores]       every setting in the config on the same starts, best first
//
// A config file is a coordinate written out, one item per line. Lines that begin with # are notes.
//   rules 6 6                                       no six points all A, no six points all B. The other choice is 5 7
//   puzzle 709                                      a prime. The puzzle has one more point than that: 710
//   start 70014                                     the numbered start. A hunt or a race counts up from it
//   strongest recoil 1.25 12 .04 .04 10000 0 1 0    a setting: its name, its kind, its dials. recoil.h lists the dials
//
// An answer is a file answer_<rules>_<points>.txt: one line per cross-ratio with its color. The checkers read that file and share no code with this one.
#include "medium.h"

static const char*KIND[]={"recoil","anneal","probsat"};static const int DIALS[]={8,4,2};
static const char*DIAL[3][NDIALS]={{"tire","tire half-life","pressure on A rules","pressure on B rules","pressure half-life","recoil","weight of a B rule","extra tire for a part that turns A"},
                                   {"temperature when a cooling begins","temperature when it ends","sweeps per cooling","weight of a B rule"},
                                   {"number added to the rules a flip would break","power the odds fall by"}};
static const char*WORD[]={"zero","one","two","three","four","five","six","seven","eight","nine"};
#define MAXSET 1024
typedef struct{const Puzzle*P;int q;long start;Setting E[MAXSET];int n;}Config;

static void stop(const char*why,const char*what){fprintf(stderr,why,what);fprintf(stderr,"\n");exit(1);}
static Config*read_config(const char*path){static Config c;static char l[1024];int a=0,b=0;c.start=-1;FILE*f=fopen(path,"r");if(!f){perror(path);exit(1);}
  while(fgets(l,sizeof l,f)){char*s=strtok(l," \t\r\n");if(!s||*s=='#')continue;
    if(!strcmp(s,"rules")){char*x=strtok(0," \t\r\n"),*y=strtok(0," \t\r\n");a=x?atoi(x):0;b=y?atoi(y):0;continue;}
    if(!strcmp(s,"puzzle")){s=strtok(0," \t\r\n");c.q=s?atoi(s):0;continue;}
    if(!strcmp(s,"start")){s=strtok(0," \t\r\n");c.start=s?atol(s):-1;continue;}
    if(c.n==MAXSET)stop("%s holds more than 1024 settings",path);
    Setting*e=c.E+c.n++;snprintf(e->name,sizeof e->name,"%s",s);s=strtok(0," \t\r\n");e->kind=-1;for(int k=0;k<3;k++)if(s&&!strcmp(s,KIND[k]))e->kind=k;
    if(e->kind<0)stop("setting %s: the kind has to be recoil, anneal or probsat",e->name);
    for(int i=0;i<=NDIALS;i++){if(s)s=strtok(0," \t\r\n");if(s&&*s=='#')s=0;if(s&&i>=DIALS[e->kind])stop("setting %s has more dials than its kind takes",e->name);if(i<NDIALS)e->D[i]=s?atof(s):0;}}
  fclose(f);
  c.P=a==6&&b==6?&PUZZLE_6_6:a==5&&b==7?&PUZZLE_5_7:0;if(!c.P)stop("%s: the rules line has to read \"rules 6 6\" or \"rules 5 7\"",path);
  if(c.P->missing)stop("%s",c.P->missing);
  if(c.q<5)stop("%s: the puzzle line is missing. It names a prime, such as \"puzzle 709\"",path);for(int k=2;k*k<=c.q;k++)if(c.q%k==0)stop("%s: the puzzle has to be a prime",path);
  if(c.start<0)stop("%s: the start line is missing, such as \"start 70014\"",path);
  if(!c.n)stop("%s holds no setting. A setting is a line with a name, a kind and dials",path);
  for(int i=0;i<c.n;i++){const char*why=c.P->cannot(c.E+i);if(why){fprintf(stderr,"setting %s: %s\n",c.E[i].name,why);exit(1);}}
  return &c;}

static void dials(FILE*f,const Setting*e){fprintf(f,"%s",KIND[e->kind]);for(int i=0;i<DIALS[e->kind];i++)fprintf(f," %g",e->D[i]);}
static void dials_in_words(const Setting*e){printf("%s, %s:",e->name,KIND[e->kind]);for(int i=0;i<DIALS[e->kind];i++)printf("%s %s %g",i?",":"",DIAL[e->kind][i],e->D[i]);printf("\n");}
static void*make(const Config*c){double t=now();void*m=c->P->make(c->q);printf("rules %d %d, puzzle %d: ",c->P->size_A,c->P->size_B,c->q);c->P->describe(m,stdout);printf(" (%.0f s to set up)\n",now()-t);return m;}
static void answer_name(const Config*c,char*fn){snprintf(fn,64,"answer_%d_%d_%d.txt",c->P->size_A,c->P->size_B,c->q+1);}
static void write_answer(const Config*c,void*m,const Setting*e,long start){char fn[64];answer_name(c,fn);FILE*f=fopen(fn,"w");if(!f){perror(fn);exit(1);}
  fprintf(f,"# %d points. Color of a group of four, looked up by its cross-ratio (prime field, points 0..q-1 and infinity)\n",c->q+1);
  fprintf(f,"# 1 = color A (no %s points all A), 0 = color B (no %s points all B)\n",WORD[c->P->size_A],WORD[c->P->size_B]);
  fprintf(f,"# coordinate: puzzle %d start %ld kind and dials ",c->q,start);dials(f,e);fprintf(f,"\nq %d\n",c->q);
  for(int a=2;a<c->q;a++)fprintf(f,"%d %d\n",a,c->P->color(m,a));fclose(f);}

// Every setting gets the same starts and the same number of flips, so the counts do not depend on the speed of the computer. race.csv lists every run.
// Solves count first in the order, then how often a setting comes within one or two broken rules.
static int race(Config*c,double million,int ns,int cores){int n=c->n;const Puzzle*P=c->P;long most=(long)(million*1e6/16+.5)*16;if(most<16)stop("%s","a race needs a number of flips above 0, in millions");
  typedef struct{int ok;double one,two,flips,sec;}Run;Run*res=mmap(0,sizeof(Run)*n*ns,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);int*next=mmap(0,64,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
  void*m=make(c);fflush(stdout);
  for(int p=0;p<cores;p++)if(!fork()){int j;static Watch w;while((j=__sync_fetch_and_add(next,1))<n*ns){Run*r=res+j;double t=now();
      r->ok=P->run(m,c->E+j/ns,c->start+j%ns,INFINITY,most,&w,0);r->sec=now()-t;r->one=w.one;r->two=w.two;r->flips=P->flips(m);if(r->ok&&P->recount&&P->recount(m))printf("BUG: a solved state has broken rules\n");}
      _exit(0);}
  while(wait(0)>0);
  FILE*f=fopen("race.csv","w");if(f){fprintf(f,"setting,start,solved,flips,seconds\n");for(int j=0;j<n*ns;j++)fprintf(f,"%s,%ld,%d,%.0f,%.1f\n",c->E[j/ns].name,c->start+j%ns,res[j].ok,res[j].flips,res[j].sec);fclose(f);}
  static Run sum[MAXSET];static int o[MAXSET];static double score[MAXSET];
  for(int i=0;i<n;i++){Run*t=sum+i;o[i]=i;for(int s=0;s<ns;s++){Run*r=res+i*ns+s;t->ok+=r->ok;t->one+=r->one;t->two+=r->two;t->flips+=r->flips;t->sec+=r->sec;}score[i]=t->ok*1e9+(24*t->one+t->two)/t->flips*1e6;}
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(score[o[j]]>score[o[i]]){int t=o[i];o[i]=o[j];o[j]=t;}
  printf("at most %.3f million flips a start. One-off and two-off are counted per million flips\n%-22s %8s %10s %10s %14s %10s   %s\n",most/1e6,"name","solved","one-off","two-off","flips a solve","flips/s","kind and dials");
  for(int k=0;k<n;k++){int i=o[k];Run*r=sum+i;char per[32]="none";if(r->ok)snprintf(per,32,"%.0f",r->flips/r->ok);
    printf("%-22s %4d/%-3d %10.2f %10.1f %14s %10.0f   ",c->E[i].name,r->ok,ns,r->one/r->flips*1e6,r->two/r->flips*1e6,per,r->flips/r->sec);dials(stdout,c->E+i);printf("\n");}return 0;}

// A replay is one start on one core. A hunt gives every core its own run of starts and moves each core to a new start when the time for one is up.
static int hunt(Config*c,double minutes,int cores,double per,int replay){const Puzzle*P=c->P;const Setting*e=c->E;long first=c->start;if(cores>64)cores=64;
  dials_in_words(e);void*m=make(c);fflush(stdout);
  double*sh=mmap(0,8192,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);pid_t pid[64];double T0=now();  // one shared row per core so the parent can report progress
  for(int p=0;p<cores;p++){double*r=sh+1+9*p;r[2]=r[6]=1e9;pid[p]=fork();if(!pid[p]){long s=first+p;static Watch w;
      while(1){double left=minutes*60-(now()-T0);if(left<1)break;int ok=P->run(m,e,s,fmin(left,per),0,&w,r+5);r[5]=r[7]=r[8]=0;r[6]=1e9;r[0]+=P->flips(m);r[1]+=1;if(w.closest<r[2])r[2]=w.closest;r[3]+=w.one;r[4]+=w.two;
        if(ok){if(P->recount&&P->recount(m)){printf("BUG: a solved state has broken rules\n");_exit(3);}write_answer(c,m,e,s);char fn[64];answer_name(c,fn);
          printf("SOLVED %d points: %s. start %ld, %ld flips, ",c->q+1,fn,s,P->flips(m));dials(stdout,e);printf("\n");fflush(stdout);sh[0]=1;_exit(7);}
        s+=cores;}
      _exit(0);}}
  int solved=0,alive=cores;double said=now();
  while(alive){int st;pid_t z=waitpid(-1,&st,WNOHANG);if(z>0){alive--;if(WIFEXITED(st)&&WEXITSTATUS(st)==7){solved=1;for(int p=0;p<cores;p++)if(pid[p]!=z)kill(pid[p],15);}continue;}usleep(200000);
    if(now()-said>60){said=now();double cl=1e9,one=0,fl=0;for(int p=0;p<cores;p++){double*r=sh+1+9*p;cl=fmin(cl,fmin(r[2],r[6]));one+=r[3]+r[7];fl+=r[0]+r[5];}printf("%5.1f min  closest %.0f  one-offs %.0f  flips %.1fM\n",(now()-T0)/60,cl,one,fl/1e6);fflush(stdout);}}
  double mins=(now()-T0)/60,fl=0,st=0,cl=1e9,one=0,two=0;for(int p=0;p<cores;p++){double*r=sh+1+9*p;fl+=r[0];st+=r[1];one+=r[3];two+=r[4];if(r[2]<cl)cl=r[2];}
  if(!replay){FILE*lg=fopen("hunts.csv","a");if(lg){if(ftell(lg)==0)fprintf(lg,"finished,rules,points,minutes,cores,first_start,starts,flips,closest,one_offs,two_offs,solved,setting\n");
      char ts[32];time_t tt=time(0);strftime(ts,32,"%Y-%m-%dT%H:%M:%SZ",gmtime(&tt));fprintf(lg,"%s,%d %d,%d,%.1f,%d,%ld,%.0f,%.0f,%.0f,%.0f,%.0f,%d,",ts,P->size_A,P->size_B,c->q+1,mins,cores,first,st,fl,solved?0:cl,one,two,solved);dials(lg,e);fprintf(lg,"\n");fclose(lg);}}
  printf("%s: %d points, %.1f minutes on %d core%s, closest %.0f broken, one-offs seen %.0f.",solved?"solved":"not yet",c->q+1,mins,cores,cores>1?"s":"",solved?0:cl,one);
  if(!replay)printf(" Next unused start: %ld",(long)(first+cores*ceil(st/cores)));printf("\n");return !solved;}

int main(int n,char**v){setvbuf(stdout,0,_IOLBF,0);int all=sysconf(_SC_NPROCESSORS_ONLN);
  if(n>=3&&!strcmp(v[1],"replay"))return hunt(read_config(v[2]),n>3?atof(v[3]):30,1,1e9,1);
  if(n>=4&&!strcmp(v[1],"hunt"))return hunt(read_config(v[2]),atof(v[3]),n>4&&atoi(v[4])>0?atoi(v[4]):all,n>5&&atof(v[5])>0?atof(v[5]):120,0);
  if(n>=5&&!strcmp(v[1],"race"))return race(read_config(v[2]),atof(v[3]),atoi(v[4]),n>5&&atoi(v[5])>0?atoi(v[5]):all);
  fprintf(stderr,"morphoscope replay <config> [minutes]\nmorphoscope hunt   <config> <minutes> [cores] [seconds per start]\nmorphoscope race   <config> <million flips> <starts> [cores]\nSee the top of morphoscope.c.\n");return 1;}
