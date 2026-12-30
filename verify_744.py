#!/usr/bin/env python3
"""python3 verify_744.py answer_744.txt        (needs numpy, takes under a minute)

Checks that no six of the 744 points have all fifteen of their groups of four in one color. Shares no code with the search.

The points are 0..742 and infinity, written 743. The colors do not change under the maps x -> s x + t, s a nonzero square mod 743.
For two finite points a and b, exactly one of b - a and a - b is a square, because -1 is not one. So exactly one map sends the pair to 0, 1
in one order or the other, and every group of four can be moved to the form 0, 1, u, v. T[u, v] holds the color of that group.

1. T is worked out from the answer file: a color for each cross-ratio and half ("c" lines), turned over for the images of each piece ("f" lines).
2. T must give each group one color, whichever two of its points are sent to 0 and 1. Then the coloring is well defined, and the maps keep it.
3. Six points hold at least five finite ones, so a map takes them to six points that hold 0, 1 and another finite x. Every such six is ruled out."""
import sys
import numpy as np
if len(sys.argv) < 2: sys.exit('python3 verify_744.py answer_744.txt')
def need(ok, what):
    if not ok: sys.exit('NOT VALID: ' + what)
q, lab, pieces = None, {}, []
for line in open(sys.argv[1]):
    a = line.split()
    if not a or a[0][0] == '#': continue
    n = [int(x) for x in a[1:]]
    if a[0] == 'q' and len(n) == 1 and q is None: q = n[0]
    elif a[0] == 'c' and len(n) == 3 and tuple(n[:2]) not in lab and n[1] in (0, 1) and n[2] in (0, 1): lab[n[0], n[1]] = n[2]
    elif a[0] == 'f' and len(set(n)) == 4 == len(n): pieces.append(n)
    else: sys.exit('NOT VALID: bad line: ' + line.strip())
need(q and 6 < q < 2000 and all(q % k for k in range(2, int(q ** .5) + 1)) and q % 4 == 3, 'q must be a prime below 2000 that is 3 mod 4')
need(set(lab) == {(l, h) for l in range(2, q) for h in (0, 1)}, 'the c lines do not match the cross-ratios')
need(all(0 <= x <= q for p in pieces for x in p), 'a piece has a point that is not there')
INF = q
inv = np.array([0] + [pow(k, -1, q) for k in range(1, q)])
square = np.zeros(q, bool); square[[k * k % q for k in range(1, q)]] = True

def move(a, b, x):
    """x (a number or an array) after the map that sends a, b to 0, 1 or to 1, 0. a and b are finite."""
    d = (b - a) % q; u = (x - a) * inv[d] % q
    return np.where(x == INF, INF, np.where(square[d], u, (1 - u) % q))
def minus(a, b): return 1 if a == INF else q - 1 if b == INF else (a - b) % q
def first_color(a, b, c, d):
    """from the c lines: the cross-ratio of a, b, c, d, and whether (a-b)(b-c)(c-a) is a square (half 0) or not (half 1)"""
    l = minus(a, c) * minus(b, d) * inv[minus(a, d) * minus(b, c) % q] % q
    return lab[int(l), 0 if square[minus(a, b) * minus(b, c) * minus(c, a) % q] else 1]

R = np.arange(2, q + 1)
T = np.full((q + 1, q + 1), 9, np.int8)
for u in R:
    for v in R:
        if u != v: T[u, v] = first_color(0, 1, int(u), int(v))
turned = set()
for p in pieces:
    images = set()
    for i in range(4):
        for j in range(i):
            if INF in (p[i], p[j]): continue
            u, v = (int(move(p[i], p[j], p[k])) for k in range(4) if k not in (i, j)); images |= {(u, v), (v, u)}
    need(not images & turned, 'a piece is listed twice'); turned |= images
    for k in images: T[k] ^= 1

need((T == T.T).all(), 'order matters')
for u in range(2, q):
    v = R[R != u]
    need((T[u, v] == T[move(0, u, 1), move(0, u, v)]).all() and (T[u, v] == T[move(1, u, 0), move(1, u, v)]).all(), 'a map changes a color')
print(f'{q + 1} points, {len(pieces)} pieces. Every group of four has one color, whatever the order, and the maps keep it.')
m = np.where(R == INF, INF, (1 - R) % q)                      # x -> 1 - x swaps 0 and 1. It is one of the maps with a non-square s, and with the others it makes all of them
print('Maps with a non-square s keep the colors too:', 'yes' if (T[np.ix_(R, R)] == T[np.ix_(m, m)]).all() else 'no', '(not needed for the check)')

threes = 0
for x in range(2, q):
    m0, m1 = move(0, x, np.arange(q + 1)), move(1, x, np.arange(q + 1))
    for c in (0, 1):
        V = R[(R != x) & (T[x, R] == c)]                        # 0, 1, x, y has color c
        A = (T[np.ix_(V, V)] == c) & (T[np.ix_(m0[V], m0[V])] == c) & (T[np.ix_(m1[V], m1[V])] == c)   # y, z with each pair from 0, 1, x
        i, j = np.nonzero(np.triu(A, 1))
        k = A[i] & A[j]; k &= np.arange(len(V)) > j[:, None]
        e, w = np.nonzero(k)                                    # y < z < w that match all pairs from 0, 1, x
        y, z, w = V[i[e]], V[j[e]], V[w]; threes += len(y)       # y and z are finite, because infinity comes last
        for a in (0, 1, x):                                     # what is left: each of 0, 1, x with y, z, w
            ok = T[move(a, y, z), move(a, y, w)] == c; y, z, w = y[ok], z[ok], w[ok]
        if len(y): sys.exit(f'NOT VALID: {[0, 1, x, int(y[0]), int(z[0]), int(w[0])]} have every group in color {c}')
print(f'all sixes that hold 0, 1 and a third finite point are ruled out ({threes:,} of them down to their last three groups)')
print(f'VALID: {q + 1} points, so R(6,6;4) >= {q + 2}')
