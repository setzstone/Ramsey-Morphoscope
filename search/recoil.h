// THE MORPHOSCOPE. One loop, written once. Each medium file includes it, so the same lines run on every medium.
//
// House rules for a morphoscope (setz's method):
//   1. Don't aim at an answer. Set the conditions and see what appears.
//   2. Parts pull against each other through the rules, and nothing else moves them. No timer, no scripted path.
//   3. There is a way in and a way out: what builds up also fades, with a half-life.
//   4. Every force that disagrees has its own dial. NO random numbers while it runs.
//   5. Turn the dials.
//   6. When no rule is broken, keep the coordinate: puzzle, start, kind and dials. The same coordinate always replays to the same end.
//
// The medium file that includes this one supplies: real (the number type of its sums), Medium with n, nb, flips, S, scale, base[] and
// extra[], and flip(), is_A(), build_pressure() and start_at().

static int look(Medium*d,Watch*w){ // call after every flip. 1 = solved, 2 = out of time, 0 = carry on
  if(d->nb<w->closest)w->closest=d->nb;
  if(d->nb<=2){if(!d->nb)return 1;u64 h=hsh(d->S[0],d->S[1],d->S[2]);u64*s=w->seen+(h>>52);if(*s!=h){*s=h;if(d->nb==1)w->one++;else w->two++;}}  // near misses, each state counted once
  if(++w->tick&15)return 0;
  if(w->live){w->live[0]=d->flips;w->live[1]=w->closest;w->live[2]=w->one;w->live[3]=w->two;}
  return now()-w->t0>w->limit||(w->most&&d->flips>=w->most)?2:0;}  // looked at every 16 flips
#define LOOK {int z=look(d,w);if(z)return z==1;}

// RECOIL: the part with the most pull on it flips, then is harder to flip for a while ("tire"). A part that flips against its pull
// stays harder to flip for longer, by a share of the pull it went against, so the next flip rarely undoes it.
// Every rule that is broken right now gets a little heavier ("pressure"), and that weight fades.
// dials: 1 tire                      2 tire half-life (flips)
//        3 pressure on A rules       4 pressure on B rules       5 pressure half-life (flips, 0 = never fades)
//        6 recoil (share of the opposing pull added to the tire; 0 = the setting called strongest)
//        7 weight of a B rule (an A rule weighs 1)               8 extra tire for a part that turns A
static int recoil(Medium*d,const double*D,Watch*w){int n=d->n;real t1[MAXN]={0},f1=exp2(-1/D[1]);double rise=D[4]>0?exp2(1/D[4]):1;
  while(1){real s=1/d->scale,bv=-INFINITY,br=0;int b=0;for(int i=0;i<n;i++){real r=d->base[i]+d->extra[i]*s,g=r-t1[i];if(g>bv){bv=g;b=i;br=r;}}
    flip(d,b);LOOK
    for(int i=0;i<n;i++)t1[i]*=f1;t1[b]+=D[0]+(br<0?-(real)D[5]*br:0)+(is_A(d,b)?D[7]:0);
    build_pressure(d,D[2],D[3],rise);}}

// ANNEAL is NOT a morphoscope. It is the standard random search, kept here only as the thing to beat.
// dials: 1 temperature when a cooling begins   2 temperature when it ends   3 sweeps per cooling   4 weight of a B rule
static int anneal(Medium*d,const double*D,Watch*w){int n=d->n;double sweeps=D[2]>=1?D[2]:1;
  while(1)for(double t=0;t<sweeps;t++){double T=D[0]*pow(D[1]/D[0],t/sweeps);for(int k=0;k<n;k++){int i=rnd()%n;double g=d->base[i];if(g>=0||ur()<exp(g/T)){flip(d,i);LOOK}}
    if(now()-w->t0>w->limit)return 0;}}

// PROBSAT is NOT a morphoscope either. It is a second standard random search, of the type named in the papers behind the published 601 and 859:
// take one broken rule at random, then flip one of its parts, at random, with odds that fall with the number of rules that flip would break.
// dials: 1 number added to the rules a flip would break   2 power the odds fall by
#ifdef ALL_RULES_LISTED
static int probsat(Medium*d,const double*D,Watch*w){
  while(1){int mends[MAXN]={0};for(int k=0;k<d->nb;k++)EACH(d->R[d->broken[k]].m,j)mends[j]++;   // the pull is mended minus newly broken, so newly broken = mends - pull
    const u64*rule=d->R[d->broken[rnd()%d->nb]].m;int p[MAXN],n=0;double odds[MAXN],sum=0;EACH(rule,j){p[n]=j;sum+=odds[n]=pow(D[0]+mends[j]-d->base[j],-D[1]);n++;}
    double u=ur()*sum;int a=0;while(a<n-1&&(u-=odds[a])>0)a++;
    flip(d,p[a]);LOOK}}
#else
static int probsat(Medium*d,const double*D,Watch*w){(void)d;(void)D;(void)w;return 0;}
#endif

// one run: begin at a numbered start and let the setting move the medium until no rule is broken or the time is up
static int run(void*m,const Setting*e,long start,double seconds,long most_flips,Watch*w,double*live){Medium*d=m;start_at(d,start,e);memset(w,0,sizeof*w);w->live=live;w->closest=d->nb;w->t0=now();w->limit=seconds;w->most=most_flips;
  return e->kind==RECOIL?recoil(d,e->D,w):e->kind==ANNEAL?anneal(d,e->D,w):probsat(d,e->D,w);}
static long flips_so_far(void*m){return ((Medium*)m)->flips;}
