#!/usr/bin/env python3
"""python3 verify_710.py answer_710.txt

Checks an answer without using any of the search code. It colors groups of four straight from the cross-ratio formula,
then looks for six points whose fifteen groups all have one color. A projective map can carry any three points to
infinity, 0 and 1, so it is enough to look at every set of six that contains those three. Needs numpy.
"""
import sys, random
import numpy as np

if len(sys.argv) < 2: sys.exit('python3 verify_710.py answer_710.txt')
q, color = None, {}
for line in open(sys.argv[1]):
    a = line.split()
    if not a or a[0].startswith('#'): continue
    if a[0] == 'q': q = int(a[1])
    else: color[int(a[0])] = int(a[1])
if q is None or any(q % d == 0 for d in range(2, int(q ** .5) + 1)): sys.exit('NOT VALID: q is missing or not prime')
if set(color) != set(range(2, q)) or not set(color.values()) <= {0, 1}: sys.exit('NOT VALID: the color table is incomplete')
inv = [0] + [pow(a, -1, q) for a in range(1, q)]
for l in range(2, q):  # listing the four points in another order must not change the color
    for m in (inv[l], (1 - l) % q, inv[(1 - l) % q], l * inv[(l - 1) % q] % q, (l - 1) * inv[l] % q):
        if color[m] != color[l]: sys.exit('NOT VALID: the color depends on the order of the points')

INF = q
def diff(u, v): return 1 if INF in (u, v) else (u - v) % q
def group(a, b, c, d): return color[diff(a, c) * diff(b, d) * inv[diff(a, d) * diff(b, c) % q] % q]
def move(M, x):
    a, b, c, d = M
    if x == INF: return INF if c % q == 0 else a * inv[c] % q
    e = (c * x + d) % q
    return INF if e == 0 else (a * x + b) * inv[e] % q
rng = random.Random(1)
for _ in range(20000):  # projective maps must not change any color
    P = rng.sample(range(q + 1), 4)
    while True:
        M = [rng.randrange(q) for _ in range(4)]
        if (M[0] * M[3] - M[1] * M[2]) % q: break
    if group(*P) != group(*[move(M, x) for x in P]): sys.exit('NOT VALID: a projective map changed a color')

col = np.full(q, -1, np.int8)
for k, v in color.items(): col[k] = v
I = np.array(inv, dtype=np.int64)
# cr is only used on ordinary points, never on infinity
def cr(a, b, c, d): return col[(a - c) % q * ((b - d) % q) % q * I[(a - d) % q * ((b - c) % q) % q] % q]
bad = sets = 0
for x in range(2, q):
    y = np.arange(x + 1, q)
    sets += len(y) * (len(y) - 1) // 2
    # groups using infinity, 0 and 1 with x and y
    keep = (col[y] == col[x]) & (col[x * I[y] % q] == col[x]) & (col[(x - 1) * I[y - 1] % q] == col[x]) & (cr(0, 1, x, y) == col[x])
    y = y[keep]
    if len(y) < 2: continue
    a, b = np.triu_indices(len(y), 1); Y, Z = y[a], y[b]
    for f in (lambda Y, Z: col[Y * I[Z] % q], lambda Y, Z: col[(Y - 1) * I[Z - 1] % q], lambda Y, Z: cr(0, 1, Y, Z),
              lambda Y, Z: col[(x - Z) % q * I[(Y - Z) % q] % q], lambda Y, Z: cr(0, x, Y, Z), lambda Y, Z: cr(1, x, Y, Z)):
        k = f(Y, Z) == col[x]; Y, Z = Y[k], Z[k]
    bad += len(Y)
print(f'{sets} sets of six checked, {bad} all one color')
print(f'VALID: {q + 1} points' if bad == 0 else 'NOT VALID')
sys.exit(0 if bad == 0 else 1)
