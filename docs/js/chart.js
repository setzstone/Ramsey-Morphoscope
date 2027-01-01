/* The chart: points on a circle, and every line between two of them.
   A line and the line straight across the circle from it are two sides of a rectangle, and the rectangle's four corners
   are a group of four points. Each line carries the color of that group.
   Up to 300 points the lines themselves are drawn, long lines first. Past 300 points each line is drawn as a short mark
   at the place where it passes closest to the center, which is what the drawn lines add up to. */
(function () {
  'use strict';
  var RED = [239, 68, 68], BLUE = [59, 130, 246], CASE = [11, 21, 34];
  var LINES_UP_TO = 300;
  var TAU = Math.PI * 2;

  function rgb(c, a) { return 'rgba(' + c[0] + ',' + c[1] + ',' + c[2] + ',' + (a === undefined ? 1 : a) + ')'; }

  // color(i, d): 1 red, 0 blue, for the line from point i to point i + d, d = 1 .. N/2 - 1 (whole-circle numbering)
  function decode(e) {
    var N = e.points, W = N / 2 - 1;
    if (e.turn === 1) { var r = e.rows[0]; return function (i, d) { return r.charCodeAt(d - 1) - 48; }; }
    if (e.turn === 2) { var a = e.rows[0], b = e.rows[1]; return function (i, d) { return ((i & 1) ? b : a).charCodeAt(d - 1) - 48; }; }
    var bytes = unpack(e.b64);
    return function (i, d) { var p = i * W + d - 1; return (bytes[p >> 3] >> (p & 7)) & 1; };
  }
  function unpack(b64) { var bin = atob(b64), bytes = new Uint8Array(bin.length); for (var k = 0; k < bin.length; k++) bytes[k] = bin.charCodeAt(k); return bytes; }

  function Chart(canvas) {
    this.cv = canvas; this.g = canvas.getContext('2d');
    this.base = document.createElement('canvas');
    this.N = 0; this.m = 0; this.color = null; this.job = 0; this.sel = null; this.shapes = null; this.onpick = null; this.pickable = false;
    this.marked = null; this.showMarked = false;
    this.maps = null; this.size = 0;
    var self = this;
    if (window.ResizeObserver) new ResizeObserver(function () { self.rebuild(); }).observe(canvas);
    else window.addEventListener('resize', function () { self.rebuild(); });
    var down = false;
    function pick(ev) {
      if (!self.pickable || !self.color) return;
      var b = canvas.getBoundingClientRect(), x = ev.clientX - b.left - b.width / 2, y = ev.clientY - b.top - b.height / 2;
      self.pickAt(x, y);
    }
    canvas.addEventListener('pointerdown', function (ev) { down = true; pick(ev); });
    canvas.addEventListener('pointermove', function (ev) { if (down && ev.pointerType === 'mouse') pick(ev); });
    window.addEventListener('pointerup', function () { down = false; });
  }

  // show the lines among m of the coloring's N points; color is a function (i, d) -> 0 or 1
  Chart.prototype.show = function (N, m, color, turn, tag) {
    var same = this.N === N && this.m === m && this.tag === tag;
    this.N = N; this.m = m; this.color = color; this.turn = turn || 0; this.tag = tag;
    if (!same) this.sel = null;
    this.rebuild();
  };
  Chart.prototype.geometry = function () {
    var w = this.cv.clientWidth || 300, dpr = Math.min(window.devicePixelRatio || 1, 2.5);
    return { w: w, dpr: dpr, c: w / 2, R: w * 0.43 };
  };
  Chart.prototype.rebuild = function () {
    if (!this.color || !this.cv.clientWidth) return;      // nothing to draw on while the view is hidden
    var G = this.geometry(), px = Math.round(G.w * G.dpr);
    if (this.cv.width !== px || this.cv.height !== px) { this.cv.width = px; this.cv.height = px; }
    if (this.base.width !== px) { this.base.width = px; this.base.height = px; }
    this.job++;
    if (this.m > LINES_UP_TO) { this.buildMap(G); this.draw(); }
    else this.buildLines(G, this.job);
  };

  // ---- up to 300 points: the lines themselves, long lines first so that short ones stay on top
  Chart.prototype.buildLines = function (G, job) {
    var self = this, b = this.base.getContext('2d'), m = this.m, s = this.N / m, col = this.color;
    b.setTransform(G.dpr, 0, 0, G.dpr, 0, 0); b.clearRect(0, 0, G.w, G.w);
    var X = new Float32Array(m), Y = new Float32Array(m);
    for (var i = 0; i < m; i++) { X[i] = G.c + G.R * Math.sin(TAU * i / m); Y[i] = G.c - G.R * Math.cos(TAU * i / m); }
    b.lineWidth = m <= 26 ? 1.6 : m <= 40 ? 1.1 : m <= 80 ? 0.5 : m <= 150 ? 0.32 : 0.24; b.lineCap = 'round';
    var mark = this.showMarked && this.marked, alpha = mark ? 0.3 : 0.9, d = m / 2 - 1, wide = b.lineWidth;
    function some() {
      if (job !== self.job) return;
      var budget = 9000, a, e;
      while (d >= 1 && budget > 0) {
        for (var c = 0; c < 2; c++) {
          b.strokeStyle = rgb(c ? RED : BLUE, alpha); b.beginPath();
          for (a = 0; a < m; a++) if (col(a * s, d * s) === c) { e = (a + d) % m; b.moveTo(X[a], Y[a]); b.lineTo(X[e], Y[e]); }
          b.stroke();
        }
        budget -= m; d--;
      }
      if (d >= 1) { self.draw(); requestAnimationFrame(some); return; }
      if (mark) {
        b.strokeStyle = '#F5F2EA'; b.lineWidth = Math.max(0.7, wide); b.beginPath();
        for (d = 1; d < m / 2; d++) for (a = 0; a < m; a++) if (mark(a * s, d * s)) { e = (a + d) % m; b.moveTo(X[a], Y[a]); b.lineTo(X[e], Y[e]); }
        b.stroke();
      }
      var r = m <= 26 ? 4.2 : m <= 40 ? 3.2 : m <= 80 ? 2.2 : m <= 150 ? 1.5 : 1;
      b.fillStyle = '#F5F2EA'; b.beginPath();
      for (var k = 0; k < m; k++) { b.moveTo(X[k] + r, Y[k]); b.arc(X[k], Y[k], r, 0, TAU); }
      b.fill(); self.draw();
    }
    some();
  };

  // ---- past 300 points: one mark for each line, at the place where the line passes closest to the center.
  // Marks are thinner than a screen dot near the rim, so each dot takes the share of red among the marks it covers.
  Chart.prototype.buildMap = function (G) {
    var m = this.m, P = Math.round(2 * G.R * G.dpr) + 2, rings = this.turn === 1;
    var key = P + ':' + m + ':' + (rings ? 'r' : 'g');
    if (this.mapsP !== P || this.mapsM !== m) { this.mapsByKey = {}; this.mapsP = P; this.mapsM = m; }      // one map of each kind is kept, so going back to one costs nothing
    this.maps = this.mapsByKey[key];
    if (!this.maps) {
      var h = P / 2, n = P * P, k = 0, x, y, dx, dy;
      var M = { key: key, P: P, img: null, done: null };
      if (rings) {                                   // every color depends on the distance from the center only
        var B = new Uint16Array(n), SUB = 4, top = Math.ceil((h + 1) * SUB);
        for (y = 0; y < P; y++) for (x = 0; x < P; x++, k++) {
          dx = x + 0.5 - h; dy = y + 0.5 - h; var b = Math.floor(Math.sqrt(dx * dx + dy * dy) * SUB);
          B[k] = b > top ? top : b;
        }
        M.B = B; M.SUB = SUB; M.top = top; M.lut = new Uint32Array(top + 1);
      }
      this.maps = this.mapsByKey[key] = M;
    }
    this.paintMap(G);
  };
  function mix(f, a) {                                // f = share of red, a = cover of the dot
    var r = Math.round(BLUE[0] + (RED[0] - BLUE[0]) * f), g = Math.round(BLUE[1] + (RED[1] - BLUE[1]) * f), b = Math.round(BLUE[2] + (RED[2] - BLUE[2]) * f);
    return ((Math.round(a * 255) << 24) | (b << 16) | (g << 8) | r) >>> 0;
  }
  function marked(f, share, a) {                      // the chart dimmed, with ivory where marked lines pass
    var w = Math.min(1, share * 2.5), d = 0.3, c = [0, 0, 0], k;
    for (k = 0; k < 3; k++) { var base = CASE[k] + (BLUE[k] + (RED[k] - BLUE[k]) * f - CASE[k]) * d; c[k] = Math.round(base + (245 - base) * w); }
    return ((Math.round(a * 255) << 24) | (c[2] << 16) | (c[1] << 8) | c[0]) >>> 0;
  }
  Chart.prototype.paintMap = function (G) {
    var M = this.maps, P = M.P, m = this.m, s = this.N / m, col = this.color, half = m / 2, h = P / 2 - 1, n = P * P, k;
    var b = this.base.getContext('2d');
    if (!M.img) M.img = b.createImageData(P, P);
    var px = new Uint32Array(M.img.data.buffer);
    function ring(rho) { var d = m / Math.PI * Math.acos(rho); return d < 0.5 ? 0.5 : d > half - 0.5 ? half - 0.5 : d; }
    if (M.B) {
      var S = new Float64Array(half + 1), d;          // S[k] = red rings among 1..k
      for (d = 1; d < half; d++) S[d] = S[d - 1] + col(0, d * s);
      S[half] = S[half - 1];
      var C = function (v) { var q = Math.floor(v + 0.5); return S[q - 1] + (S[q] - S[q - 1]) * (v + 0.5 - q); };   // red up to ring position v
      for (k = 0; k <= M.top; k++) {
        var r = (k + 0.5) / M.SUB, lo = (r - 0.5) / h, hi = (r + 0.5) / h, cover = Math.max(0, Math.min(1, h - r + 0.5));
        if (cover <= 0) { M.lut[k] = 0; continue; }
        var a = ring(Math.min(1, hi)), z = ring(Math.max(0, Math.min(1, lo)));
        var f = z - a > 1e-6 ? (C(z) - C(a)) / (z - a) : col(0, Math.max(1, Math.min(half - 1, Math.round(a))) * s);
        M.lut[k] = mix(f, cover);
      }
      var B = M.B, lut = M.lut;
      for (k = 0; k < n; k++) px[k] = lut[B[k]];
    } else if (M.done !== this.tag + (this.showMarked ? '+' : '')) {   // colors change around each ring too: four samples in each dot
      var OFF = [[0.375, 0.125], [0.875, 0.375], [0.125, 0.625], [0.625, 0.875]], c = P / 2, x, y, j;
      var mk = this.showMarked && this.marked;
      k = 0;
      for (y = 0; y < P; y++) for (x = 0; x < P; x++, k++) {
        var red = 0, inside = 0, hit = 0;
        for (j = 0; j < 4; j++) {
          var dx = (x + OFF[j][0] - c) / h, dy = (y + OFF[j][1] - c) / h, rho = Math.sqrt(dx * dx + dy * dy);
          if (rho >= 1) continue;
          inside++;
          var dd = Math.round(m / Math.PI * Math.acos(rho)); if (dd < 1) dd = 1; if (dd > half - 1) dd = half - 1;
          var t = Math.round(Math.atan2(dx, -dy) / TAU * m - dd / 2) % m; if (t < 0) t += m;
          red += col(t * s, dd * s);
          if (mk) hit += mk(t * s, dd * s);
        }
        px[k] = !inside ? 0 : !mk ? mix(red / inside, inside / 4) : marked(red / inside, hit / inside, inside / 4);
      }
      M.done = this.tag + (this.showMarked ? '+' : '');
    }
    b.setTransform(1, 0, 0, 1, 0, 0); b.clearRect(0, 0, this.base.width, this.base.height);
    var off = Math.round(G.c * G.dpr - P / 2);
    b.putImageData(M.img, off, off);
  };
  // repaint with new colors and the same points (used while a run plays)
  Chart.prototype.recolor = function (color) {
    this.color = color;
    if (this.m > LINES_UP_TO && this.maps) { this.paintMap(this.geometry()); this.draw(); } else this.rebuild();
  };

  // ---- the visible canvas: the chart, then whatever lies on top of it
  Chart.prototype.draw = function () {
    var G = this.geometry(), g = this.g;
    g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, this.cv.width, this.cv.height);
    g.drawImage(this.base, 0, 0);
    g.setTransform(G.dpr, 0, 0, G.dpr, 0, 0);
    // brass ring
    var clear = this.shapes && !this.shapes.length;
    g.strokeStyle = clear ? '#E6CC84' : '#AE8A3A'; g.lineWidth = clear ? 2.5 : 1.5; g.beginPath(); g.arc(G.c, G.c, G.w * 0.472, 0, TAU); g.stroke();
    if (this.shapes && this.shapes.length) { g.fillStyle = rgb(CASE, 0.66); g.beginPath(); g.arc(G.c, G.c, G.R + 1, 0, TAU); g.fill(); }   // the chart steps back behind the sets
    if (this.dots && this.m > LINES_UP_TO) this.drawDots(G);
    if (this.shapes) this.drawShapes(G);
    if (this.sel) this.drawGroup(G);
  };

  // ---- groups marked on a chart of more than 300 points: an ivory dot on each of the group's four lines.
  // dots[i * (m / 2 - 1) + d - 1] = 1 marks the group whose lines start at point i with side d (i below m / 2)
  Chart.prototype.drawDots = function (G) {
    var g = this.g, m = this.m, half = m / 2, D = this.dots, s = 1.05, o = s / 2, k = 0, i, d, r, t, x, y;
    g.fillStyle = 'rgba(245,242,234,.62)';
    for (i = 0; i < half; i++) for (d = 1; d < half; d++, k++) if (D[k]) {
      r = G.R * Math.cos(Math.PI * d / m); t = TAU * (i + d / 2) / m; x = r * Math.sin(t); y = r * Math.cos(t);
      g.fillRect(G.c + x - o, G.c - y - o, s, s); g.fillRect(G.c - x - o, G.c + y - o, s, s);
      r = G.R * Math.sin(Math.PI * d / m); t = TAU * (i + d + (half - d) / 2) / m; x = r * Math.sin(t); y = r * Math.cos(t);
      g.fillRect(G.c + x - o, G.c - y - o, s, s); g.fillRect(G.c - x - o, G.c + y - o, s, s);
    }
  };

  // ---- a group of four, picked by touching the chart: the line whose closest place to the center is under the finger
  Chart.prototype.pickAt = function (x, y) {
    var G = this.geometry(), m = this.m, half = m / 2, rho = Math.min(0.9995, Math.sqrt(x * x + y * y) / G.R);
    var d = Math.round(m / Math.PI * Math.acos(rho)); if (d < 1) d = 1; if (d > half - 1) d = half - 1;
    var a = Math.round(Math.atan2(x, -y) / TAU * m - d / 2) % m; if (a < 0) a += m;
    this.pick(a, d);
  };
  Chart.prototype.pick = function (a, d) {
    var m = this.m, s = this.N / m, half = m / 2;
    this.sel = { a: a, d: d };
    var pts = [a, (a + d) % m, (a + half) % m, (a + d + half) % m].map(function (p) { return p * s + 1; }).sort(function (u, v) { return u - v; });
    this.draw();
    if (this.onpick) this.onpick(pts, this.color(a * s, d * s));
  };
  Chart.prototype.drawGroup = function (G) {
    var g = this.g, m = this.m, s = this.N / m, half = m / 2, a = this.sel.a, d = this.sel.d;
    var c = this.color(a * s, d * s) ? RED : BLUE, P = [a, (a + d) % m, (a + half) % m, (a + d + half) % m];
    function xy(p) { return [G.c + G.R * Math.sin(TAU * p / m), G.c - G.R * Math.cos(TAU * p / m)]; }
    g.lineJoin = 'round';
    for (var pass = 0; pass < 2; pass++) {
      g.strokeStyle = pass ? rgb(c) : '#F5F2EA'; g.lineWidth = pass ? 2.6 : 5.2; g.beginPath();
      P.forEach(function (p, k) { var q = xy(p); if (k) g.lineTo(q[0], q[1]); else g.moveTo(q[0], q[1]); });
      g.closePath(); g.stroke();
    }
    g.fillStyle = '#F5F2EA';
    P.forEach(function (p) { var q = xy(p); g.beginPath(); g.arc(q[0], q[1], 5, 0, TAU); g.fill(); });
  };

  // ---- sets of points drawn over the chart: [color, p0, p1, ...] with whole-circle positions
  Chart.prototype.drawShapes = function (G) {
    var g = this.g, N = this.N, S = this.shapes, n = S.length, k, j, sh;
    if (!n) return;
    g.lineJoin = 'round';
    var fillA = 0.13 * Math.min(1, 10 / n), lineA = Math.max(0.3, Math.min(0.95, 16 / n)), lineW = n > 40 ? 0.8 : 1.6;
    for (var pass = 0; pass < 2; pass++) for (k = 0; k < n; k++) {
      sh = S[k]; var c = sh[0] ? [255, 107, 107] : [110, 168, 255];
      g.beginPath();
      for (j = 1; j < sh.length; j++) { var x = G.c + G.R * Math.sin(TAU * sh[j] / N), y = G.c - G.R * Math.cos(TAU * sh[j] / N); if (j > 1) g.lineTo(x, y); else g.moveTo(x, y); }
      g.closePath();
      if (!pass) { g.fillStyle = rgb(c, fillA); g.fill(); } else { g.strokeStyle = rgb(c, lineA); g.lineWidth = lineW; g.stroke(); }
    }
    if (n > 40) return;
    for (k = 0; k < n; k++) {
      sh = S[k]; g.fillStyle = sh[0] ? '#FFB4B4' : '#B9D4FF';
      for (j = 1; j < sh.length; j++) { g.beginPath(); g.arc(G.c + G.R * Math.sin(TAU * sh[j] / N), G.c - G.R * Math.cos(TAU * sh[j] / N), 2.4, 0, TAU); g.fill(); }
    }
  };

  window.RAMSEY = window.RAMSEY || {};
  window.RAMSEY.Chart = Chart; window.RAMSEY.decode = decode; window.RAMSEY.unpack = unpack; window.RAMSEY.LINES_UP_TO = LINES_UP_TO;
})();
