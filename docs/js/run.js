/* A recorded run, played as a picture that is put together: a block or tile stays faint until the flip that gives it its final color. */
(function () {
  'use strict';
  var R = window.RAMSEY = window.RAMSEY || {}, TAU = Math.PI * 2;
  var RED = [239, 68, 68], BLUE = [59, 130, 246], CASE = [11, 21, 34], IVORY = [245, 242, 234], GOLD = [255, 210, 92];
  function mixc(a, b, f) { return [a[0] + (b[0] - a[0]) * f, a[1] + (b[1] - a[1]) * f, a[2] + (b[2] - a[2]) * f]; }
  function u32(c) { return ((255 << 24) | (Math.round(c[2]) << 16) | (Math.round(c[1]) << 8) | Math.round(c[0])) >>> 0; }
  var FULL = [BLUE, RED], FAINT = [mixc(CASE, BLUE, 0.2), mixc(CASE, RED, 0.2)];
  function bytes(t) { var s = atob(t), o = new Uint8Array(s.length); for (var i = 0; i < s.length; i++) o[i] = s.charCodeAt(i); return o; }
  function words(t) { var b = bytes(t), o = new Uint16Array(b.length / 2); for (var i = 0; i < o.length; i++) o[i] = b[2 * i] | b[2 * i + 1] << 8; return o; }
  function numbers(t) { var b = bytes(t), o = [], v = 0, m = 1; for (var i = 0; i < b.length; i++) { v += (b[i] & 127) * m; if (b[i] & 128) m *= 128; else { o.push(v); v = 0; m = 1; } } return o; }
  function lists(t) { var n = numbers(t), o = [], i = 0, k, c, p; while (i < n.length) { c = n[i++]; p = -1; var l = []; for (k = 0; k < c; k++) { p += n[i++] + 1; l.push(p); } o.push(l); } return o; }
  function hex(t, n) { var o = new Uint8Array(n); for (var i = 0; i < n; i++) o[i] = parseInt(t.charAt(i >> 2), 16) >> (i & 3) & 1; return o; }

  // frames of a run: the first flips one by one, samples, the last flips one by one
  function frames(run) {
    var a = run.head + 1, m = run.middle.length, n = a + m + run.tail + 1;
    return { n: n, a: a, b: a + m, flip: function (k) { return k < a ? k : k < a + m ? run.middle[k - a] : run.flips - (n - 1 - k); } };
  }

  // ---- Bloom, and the 888 and 710 runs: blocks
  function Blocks(run) {
    this.run = run; this.f = frames(run); this.n = run.blocks; this.init = hex(run.init, this.n); this.tail = hex(run.tailstate, this.n); this.final = hex(run.final, this.n);
    this.first = bytes(run.first); this.last = bytes(run.last); this.total = this.n; this.word = 'blocks'; this.ratio = 1;
  }
  Blocks.prototype.colors = function (k) {
    var f = this.f, s, i;
    if (k < f.a) { s = this.init.slice(); for (i = 0; i < k; i++) s[this.first[i]] ^= 1; }
    else if (k < f.b) s = hex(this.run.states[k - f.a], this.n);
    else { s = this.tail.slice(); for (i = 0; i < k - f.b; i++) s[this.last[i]] ^= 1; }
    return s;
  };
  Blocks.prototype.left = function (k) { return this.f.n - 1 - k; };                       // flips to the end, for the last stretch
  Blocks.prototype.placed = function (k) { var c = 0, w = this.run.lock, l = this.run.flips - this.f.flip(k); for (var i = 0; i < w.length; i++) c += w[i] >= l; return c; };
  Blocks.prototype.sets = function (k) {   // forbidden sets in the whole coloring: those through three fixed points, times the triples, over the triples in one set
    var N = this.run.points, T = N * (N - 1) * (N - 2) / 6, v = 0; this.run.sets.forEach(function (s) { v += s[1][k] * T / (s[0] * (s[0] - 1) * (s[0] - 2) / 6); }); return Math.round(v);
  };
  Blocks.prototype.slots = function (cols, rows) {     // where each block stands: red ones from the left, blue ones from the right, first to settle outermost
    var at = new Int16Array(this.n), l = 0, r = cols * rows - 1, fin = this.final; this.run.order.forEach(function (b) { at[b] = fin[b] ? l++ : r--; }); return at;
  };
  Blocks.prototype.mount = function (hero, strip) { this.hero = hero; this.strip = strip; this.R = null; };
  Blocks.prototype.draw = function (k, rate) {
    var s = this.colors(k), run = this.run, left = run.flips - this.f.flip(k), n = this.n, c = [], i, glow = Math.max(1, rate * 0.35);
    for (i = 0; i < n; i++) {
      var age = run.lock[i] - left;                 // flips since the block took its final color
      c.push(age < 0 ? FAINT[s[i]] : k < this.f.n - 1 && age < glow ? mixc(IVORY, FULL[s[i]], age / glow) : FULL[s[i]]);
    }
    this.disc(c, this.sets(k) === 0); this.grid(c);
  };
  Blocks.prototype.disc = function (c, done) {
    var cv = this.hero, w = cv.clientWidth; if (!w) return;
    var P = Math.round(w * Math.min(window.devicePixelRatio || 1, 2.5)), h = P / 2, rad = P * 0.445, SUB = 3, m = this.run.points, half = m / 2, k, j, g = cv.getContext('2d');
    if (!this.R || this.R.P !== P) {
      cv.width = cv.height = P; var top = Math.ceil((h * 1.42) * SUB), B = new Uint16Array(P * P), x, y; k = 0;
      for (y = 0; y < P; y++) for (x = 0; x < P; x++) B[k++] = Math.min(top, Math.sqrt((x + .5 - h) * (x + .5 - h) + (y + .5 - h) * (y + .5 - h)) * SUB);
      this.R = { P: P, B: B, top: top, lut: new Uint32Array(top + 1), img: g.createImageData(P, P) };
    }
    var M = this.R, shape = this.run.shape, S = [new Float64Array(half + 1), new Float64Array(half + 1), new Float64Array(half + 1)];
    for (j = 0; j < 3; j++) { for (k = 1; k < half; k++) S[j][k] = S[j][k - 1] + c[shape[k - 1]][j]; S[j][half] = S[j][half - 1]; }
    function ring(r) { var d = m / Math.PI * Math.acos(Math.max(0, Math.min(1, r))); return d < .5 ? .5 : d > half - .5 ? half - .5 : d; }
    function sum(a, v) { var q = Math.floor(v + .5); return a[q - 1] + (a[q] - a[q - 1]) * (v + .5 - q); }
    for (k = 0; k <= M.top; k++) {
      var r = (k + .5) / SUB, cover = Math.max(0, Math.min(1, rad - r + .5)); if (!cover) { M.lut[k] = 0; continue; }
      var a = ring((r + .5) / rad), z = ring((r - .5) / rad), q = Math.max(1, Math.min(half - 1, Math.round(a))), o = [0, 0, 0];
      for (j = 0; j < 3; j++) o[j] = z - a > 1e-6 ? (sum(S[j], z) - sum(S[j], a)) / (z - a) : c[shape[q - 1]][j];
      M.lut[k] = u32(mixc(CASE, o, cover));
    }
    var px = new Uint32Array(M.img.data.buffer), n = P * P; for (k = 0; k < n; k++) px[k] = M.lut[M.B[k]];
    g.putImageData(M.img, 0, 0); g.strokeStyle = done ? '#E6CC84' : '#AE8A3A'; g.lineWidth = P * (done ? 0.009 : 0.005); g.beginPath(); g.arc(h, h, P * 0.476, 0, TAU); g.stroke();
  };
  Blocks.prototype.grid = function (c) {
    var cv = this.strip, w = cv.clientWidth, h = cv.clientHeight; if (!w) return;
    var d = Math.min(window.devicePixelRatio || 1, 2.5), rows = 4, cols = Math.ceil(this.n / rows), at = this.at || (this.at = this.slots(cols, rows)), g = cv.getContext('2d'), sx = w / cols, sy = h / rows;
    cv.width = Math.round(w * d); cv.height = Math.round(h * d); g.setTransform(d, 0, 0, d, 0, 0);
    for (var i = 0; i < this.n; i++) { var x = Math.floor(at[i] / rows), y = at[i] % rows; g.fillStyle = 'rgb(' + c[i].map(Math.round).join(',') + ')'; g.fillRect(x * sx + .25, y * sy + .25, sx - .5, sy - .5); }
  };

  // ---- Rush: tiles. A tile is every group that the maps x -> sx + t make from one group, so its groups share a color.
  // s is any nonzero number when the coloring is its own mirror image (mirror), and a nonzero square otherwise
  function numbering(q, ids, mirror) {
    var inv = [0, 1], sq = new Uint8Array(q), W = q + 1, tid = new Uint16Array(W * W).fill(65535), part = [], T = 0, i, j, u, v;
    for (i = 2; i < q; i++) inv[i] = (q - Math.floor(q / i)) * inv[q % i] % q;
    for (i = 1; i < q; i++) sq[i * i % q] = 1;
    function move(a, b, x) { if (x === q) return q; var d = (b - a + q) % q, w = (x - a + q) % q * inv[d] % q; return sq[d] ? w : (1 - w + q) % q; }
    function minus(a, b) { return a === q ? (b === q ? 0 : 1) : b === q ? q - 1 : (a - b + q) % q; }
    for (u = 2; u <= q; u++) for (v = 2; v <= q; v++) if (u !== v && tid[u * W + v] === 65535) {
      var p = [0, 1, u, v];
      for (i = 0; i < 4; i++) for (j = 0; j < i; j++) if (p[i] !== q && p[j] !== q) {
        var o = []; for (var k = 0; k < 4; k++) if (k !== i && k !== j) o.push(move(p[i], p[j], p[k]));
        tid[o[0] * W + o[1]] = tid[o[1] * W + o[0]] = T;
        if (mirror) { o = o.map(function (x) { return x === q ? q : (1 - x + q) % q; }); tid[o[0] * W + o[1]] = tid[o[1] * W + o[0]] = T; }
      }
      var l = minus(0, u) * minus(1, v) % q * inv[minus(0, v) * minus(1, u) % q] % q, s = sq[minus(0, 1) * minus(1, u) % q * minus(u, 0) % q] ? 0 : 1;
      part.push(mirror ? ids[l] : ids[2 * l + s]); T++;
    }
    return { count: T, part: part, tid: tid, move: move };
  }
  function Tiles(run) {
    var i, k; this.run = run; this.f = frames(run); var q = run.points - 1, nb = this.nb = numbering(q, words(run.ids), run.mirror); this.total = nb.count; this.word = 'tiles';
    if (nb.count !== run.tiles) throw new Error('tile numbering');
    this.base = new Uint8Array(nb.count); for (i = 0; i < nb.count; i++) this.base[i] = +run.part.charAt(nb.part[i]);
    this.first = words(run.first); this.last = words(run.last);
    var acc = new Uint8Array(nb.count); this.mid = lists(run.turned).map(function (l) { l.forEach(function (t) { acc[t] ^= 1; }); return acc.slice(); });   // turned tiles at each sample; the last one opens the last stretch
    this.lit = lists(run.lit); this.lock = new Float64Array(nb.count).fill(1e12); var ev = lists(run.ever)[0], lk = numbers(run.lock); for (k = 0; k < ev.length; k++) this.lock[ev[k]] = lk[k];
    var srt = lk.slice().sort(function (a, b) { return b - a; }); this.srt = srt; this.litAt = -1; this.litNow = new Uint8Array(nb.count);
  }
  Tiles.prototype.placed = function (k) { var l = this.run.flips - this.f.flip(k), a = 0, b = this.srt.length; while (a < b) { var m = a + b >> 1; if (this.srt[m] >= l) a = m + 1; else b = m; } return this.total - this.srt.length + a; };
  Tiles.prototype.sets = function (k) { return this.run.sixes[k]; };
  Tiles.prototype.colors = function (k) {
    var f = this.f, s = this.base.slice(), i, t = null;
    if (k < f.a) for (i = 0; i < k; i++) s[this.first[i]] ^= 1;
    else { t = this.mid[Math.min(k - f.a, this.mid.length - 1)]; for (i = 0; i < s.length; i++) s[i] ^= t[i]; for (i = 0; i < k - f.b; i++) s[this.last[i]] ^= 1; }
    return s;
  };
  Tiles.prototype.broken = function (k) {                // tiles that belong to a forbidden set
    if (this.litAt > k) { this.litAt = -1; this.litNow.fill(0); }
    while (this.litAt < k) { var l = this.lit[++this.litAt]; for (var i = 0; i < l.length; i++) this.litNow[l[i]] ^= 1; }
    return this.litNow;
  };
  Tiles.prototype.mount = function (hero, strip, order, red) {   // order and red: the places of the blocks in step 1, so that a block stays on its side
    this.hero = hero; var run = this.run, cols = 14, rows = 9, tw = 11, th = 17, z = 6, gap = 7, CW = tw * z + gap, CH = th * z + gap, i, self = this;
    this.W = cols * CW - gap; this.H = rows * CH - gap; hero.width = this.W; hero.height = this.H; this.img = hero.getContext('2d').createImageData(this.W, this.H); this.px = new Uint32Array(this.img.data.buffer);
    var per = {}; for (i = 0; i < this.total; i++) { var p = this.nb.part[i], b = run.block[p]; (per[b] = per[b] || []).push(i); }
    var l = 0, r = cols * rows - 1; this.at = new Uint32Array(this.total); this.z = z; this.largest = 0;
    order.forEach(function (b) {
      var t = per[b]; t.sort(function (x, y) { return self.nb.part[x] - self.nb.part[y] || x - y; }); self.largest = Math.max(self.largest, t.length); if (t.length > tw * th) throw new Error('block too large');
      var slot = red[b] ? l++ : r--, cx = Math.floor(slot / rows) * CW, cy = slot % rows * CH;
      t.forEach(function (tile, j) { self.at[tile] = (cy + Math.floor(j / tw) * z) * self.W + cx + j % tw * z; });
    });
  };
  Tiles.prototype.draw = function (k) {
    var s = this.colors(k), lit = this.broken(k), left = this.run.flips - this.f.flip(k), px = this.px, W = this.W, z = this.z, pal = [u32(FAINT[0]), u32(FAINT[1]), u32(FULL[0]), u32(FULL[1])], gold = u32(GOLD), i, x, y;
    for (i = 0; i < this.total; i++) { var c = lit[i] ? gold : pal[(this.lock[i] >= left ? 2 : 0) + s[i]], o = this.at[i]; for (y = 0; y < z; y++, o += W) for (x = 0; x < z; x++) px[o + x] = c; }
    this.hero.getContext('2d').putImageData(this.img, 0, 0);
  };
  R.Blocks = Blocks; R.Tiles = Tiles; R.hexbits = hex;
})();
