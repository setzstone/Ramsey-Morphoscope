#!/usr/bin/env python3
"""python3 verify_888.py answer_888.txt
A second check, written apart from check_888.c and the search. It colors groups of four straight from the cross-ratio, first checks that
the color does not depend on the order of the points (for every cross-ratio) or on projective maps, then takes three ordinary points (2, 5 and 11, not infinity, 0
and 1) and looks at every set of five and of seven that holds them. A projective map carries any three points to these three. Needs numpy."""
import sys,numpy as np
from itertools import combinations,permutations
q=None;t={}
if len(sys.argv)<2: sys.exit('python3 verify_888.py answer_888.txt')
for l in open(sys.argv[1]):
    a=l.split()
    if not a or a[0]=='#': continue
    if a[0]=='q': q=int(a[1])
    else:
        assert int(a[0]) not in t; t[int(a[0])]=int(a[1])
assert q and all(q%d for d in range(2,int(q**.5)+1)) and set(t)==set(range(2,q)) and set(t.values())<={0,1}
col=np.full(q,-9,np.int8)
for k,v in t.items(): col[k]=v
inv=np.array([0]+[pow(a,-1,q) for a in range(1,q)],dtype=np.int64);INF=q
for l in range(2,q):
    o=[inv[l],(1-l)%q,inv[(1-l)%q],l*inv[l-1]%q,(l-1)*inv[l]%q];assert (col[o]==col[l]).all(),'order matters'
def df(u,v):
    u,v=np.broadcast_arrays(np.asarray(u,np.int64),np.asarray(v,np.int64));return np.where((u==INF)|(v==INF),1,(u-v)%q)
def color(a,b,c,d): return col[df(a,c)*df(b,d)%q*inv[df(a,d)*df(b,c)%q]%q]
rng=np.random.default_rng(5);P=rng.integers(0,q+1,(300000,4));P=P[[len(set(r))==4 for r in P.tolist()]]
base=color(*P.T);assert (base>=0).all()
for p in permutations(range(4)): assert (color(*P[:,p].T)==base).all(),'order matters'
for f in (lambda x:np.where(x==INF,INF,(x+1)%q),lambda x:np.where(x==INF,INF,x*5%q),lambda x:np.where(x==INF,0,np.where(x==0,INF,inv[np.where(x==INF,0,x)]))):
    assert (color(*f(P).T)==base).all(),'a map changed a color'
g=next(g for g in range(2,q) if all(pow(g,(q-1)//p,q)!=1 for p in range(2,q) if (q-1)%p==0 and all(p%d for d in range(2,p))))
if g!=5: assert (color(*np.where(P==INF,INF,P*g%q).T)==base).all()
print('one color per group, whatever the order (all cross-ratios); unchanged by x+1, %d x and 1/x, which generate every projective map (%d random groups)'%(g,len(P)))
T=[2,5,11];out={}
for side,size in ((1,5),(0,7)):
    X=np.array([x for x in range(q+1) if x not in T]);X=X[color(*T,X)==side];n4=len(X);sets5=sets6=bad=0
    for i,x in enumerate(X):
        Y=X[i+1:]
        for a,b in combinations(T,2): Y=Y[color(a,b,x,Y)==side]
        sets5+=len(Y)  # each y left makes a set of five whose five groups are all this color: two with all of T, three with a pair of T and x,y
        if size==5: continue
        # pairs y,z that fit with the three points and x, as a yes/no table
        Yr,Yc=Y[:,None],Y[None,:];B=T+[x];M=~np.eye(len(Y),dtype=bool)
        for a,b in combinations(B,2): M&=color(a,b,Yr,Yc)==side
        r,c=np.nonzero(np.triu(M));sets6+=len(r)
        for y,z in zip(r,c):
            W=np.nonzero(M[y]&M[z])[0];W=W[W>z]
            for a in B:
                if len(W): W=W[color(a,Y[y],Y[z],Y[W])==side]
            bad+=len(W)
    if size==5: bad=sets5;print('sets of five all color A:',bad)
    else: print('all color B, holding the three points: %d fives, %d sixes, %d sevens'%(sets5,sets6,bad))
    out[size]=bad
ok=not any(out.values());print('VALID: %d points, R(5,7;4) >= %d'%(q+1,q+2) if ok else 'NOT VALID');sys.exit(not ok)
