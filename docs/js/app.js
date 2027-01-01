/* The page: one long scroll with tabs that stay on screen. Everything shown comes from data/facts.js, data/lines.js and data/runs.js. */
(function () {
  'use strict';
  var R = window.RAMSEY, F = R.facts, LINES = R.lines, RUNS = R.runs, Chart = R.Chart;
  function $(id) { return document.getElementById(id); }
  function el(tag, attrs, kids) {
    var e = document.createElement(tag), k;
    for (k in (attrs || {})) { if (k === 'text') e.textContent = attrs[k]; else if (k === 'class') e.className = attrs[k]; else e.setAttribute(k, attrs[k]); }
    (kids || []).forEach(function (c) { e.appendChild(typeof c === 'string' ? document.createTextNode(c) : c); });
    return e;
  }
  function num(n) { return String(n).replace(/\B(?=(\d{3})+(?!\d))/g, ','); }
  function power(text) {                    // "> 2^888" with the exponent raised
    var m = /^(.*)\^(\d+)$/.exec(text); if (!m) return document.createTextNode(text);
    var s = document.createElement('span'); s.appendChild(document.createTextNode(m[1])); s.appendChild(el('sup', { text: m[2] })); return s;
  }
  function icon(id) { var s = document.createElementNS('http://www.w3.org/2000/svg', 'svg'), u = document.createElementNS('http://www.w3.org/2000/svg', 'use'); s.setAttribute('class', 'ic'); s.setAttribute('aria-hidden', 'true'); s.setAttribute('viewBox', '0 0 48 48'); u.setAttribute('href', '#' + id); s.appendChild(u); return s; }
  var still = window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  // runs f once, when the element is about to come on screen
  function near(e, f) {
    if (!window.IntersectionObserver) { f(); return; }
    var o = new IntersectionObserver(function (l) { if (l.some(function (x) { return x.isIntersecting; })) { o.disconnect(); f(); } }, { rootMargin: '700px 0px' }); o.observe(e);
  }
  function words(n) {                       // 5.24 billion, 272,691
    var u = [[1e12, 'trillion'], [1e9, 'billion'], [1e6, 'million']], i, v;
    for (i = 0; i < 3; i++) if (n >= u[i][0]) { v = n / u[i][0]; return [v >= 100 ? String(Math.round(v)) : v.toFixed(v >= 10 ? 1 : 2), u[i][1]]; }
    return [num(n), ''];
  }

  // ------------------------------------------------------------------ head and tabs
  $('byline').textContent = F.author + ' · ' + F.date;
  var TABS = [['records', 'Records', 'records'], ['question', 'Puzzle', 'puzzle'], ['method', 'Method', 'method'], ['solve1', '744 points', 'bloom'], ['solve2', '888 points', 'more'], ['details', 'Details', 'details']], tabs = TABS.map(function (t) {
    var a = el('a', { href: '#' + t[0] }, [icon('i-' + t[2]), el('span', { text: t[1] })]); $('tabs').appendChild(a); return a;
  });
  function spy() {
    var line = 90, on = 0; TABS.forEach(function (t, i) { if ($(t[0]).getBoundingClientRect().top <= line) on = i; });
    if (window.innerHeight + window.pageYOffset >= document.documentElement.scrollHeight - 2) on = TABS.length - 1;
    tabs.forEach(function (a, i) { if (i === on) a.setAttribute('aria-current', 'true'); else a.removeAttribute('aria-current'); });
  }
  window.addEventListener('scroll', spy, { passive: true }); window.addEventListener('resize', spy); spy();

  // ------------------------------------------------------------------ a run
  var playing = null;
  function Player(root, model, o) {
    var self = this, f = model.f, run = model.run; this.m = model; this.o = o; this.at = f.n - 1; this.dir = 0;
    this.hero = el('canvas', { role: 'img', 'aria-label': o.picture }); this.plot = el('canvas', { 'aria-hidden': 'true' });
    this.pos = el('input', { type: 'range', min: '0', max: '1000', step: '1', value: '1000', 'aria-label': 'Place in the replay' });
    this.btn = el('button', { type: 'button', class: 'btn pri', text: 'Play' });
    function fact(k) { var v = el('span', { class: 'v' }), u = el('span', { class: 'u' }); facts.appendChild(el('div', { class: 'fact' }, [el('span', { class: 'k', text: k }), v, u])); return [v, u]; }
    var facts = el('div', { class: 'facts' });
    this.f1 = fact('Change'); this.f2 = fact('Settled'); this.f3 = fact('Clashes');
    var tiles = model.word === 'tiles', kids = [el('div', { class: 'case' + (tiles ? ' tall' : '') }, [this.hero])];
    if (!tiles) { this.strip = el('canvas', { role: 'img', 'aria-label': 'All ' + model.total + ' blocks' }); kids.push(el('p', { class: 'note cap', text: 'The same ' + model.total + ' blocks, one square each. Those that end red are on the left' }), el('div', { class: 'strip' }, [this.strip])); }
    else kids.push(el('p', { class: 'note cap', text: 'Each square is one block, and each dot in it is one tile' }));
    kids.push(el('div', { class: 'time' }, [this.plot, this.pos]), this.btn);
    function keys(rows) { var u = el('ul', { class: 'key' }); rows.forEach(function (r) { u.appendChild(el('li', {}, [el('span', { class: 'chip ' + r[0] }), r[1]])); }); return u; }
    var one = tiles ? 'tile' : 'block', look = [['two', 'Bright: settled. This ' + one + ' keeps its color until the end' + (o.stages.length > 1 && !tiles ? ' of this step. That doesn’t mean there are no clashes left' : '')], ['two dim', 'Dim: not settled. This ' + one + ' will change again']];
    if (tiles) look.push(['gold', 'Yellow: this tile is part of a clash']);
    root.appendChild(el('p', { class: 'lede', text: o.intro })); root.appendChild(keys(look)); if (o.aside) root.appendChild(el('p', { class: 'note', text: o.aside }));
    kids.push(facts, keys([['line', 'Line: how many clashes there are. Each mark up the side is 10 times more'], ['area', 'Shaded: how much has settled, from none to all'], ['bar', 'Bar on top: the whole solve. The panels below it enlarge its start, its middle and its end']]));
    var beats = el('ol', { class: 'beats' });
    o.beats.forEach(function (b, i) {
      var c = el('button', { type: 'button', class: 'btn', text: 'Play part', 'aria-label': 'Play part: ' + b[0] });
      c.addEventListener('click', function () { self.stretch(i); }); beats.appendChild(el('li', {}, [el('b', { text: b[0] }), c, el('span', { text: b[1] })]));
    });
    root.appendChild(el('div', { class: 'player' }, [el('div', {}, kids), el('div', {}, [el('h4', { text: 'The replay in three parts' }), beats])]));
    model.mount(this.hero, this.strip, RUNS.bloom.order, R.hexbits(RUNS.bloom.final, RUNS.bloom.blocks));
    this.top = 0; this.low = Infinity; this.v = []; this.p = [];
    for (var i = 0; i < f.n; i++) { var s = model.sets(i); this.v.push(s); this.p.push(model.placed(i) / model.total); if (s > this.top) this.top = s; if (s && s < this.low) this.low = s; }
    this.low /= 3;
    this.btn.addEventListener('click', function () { if (self.dir) self.pause(); else self.play(); });
    this.pos.addEventListener('input', function () { self.pause(); self.at = self.frame(self.pos.value / 1000); self.show(); });
    if (window.ResizeObserver) new ResizeObserver(function () { self.back(); self.show(); }).observe(this.plot);
    if (window.IntersectionObserver) new IntersectionObserver(function (l) { if (!l[l.length - 1].isIntersecting) self.pause(); }).observe(this.hero);
    this.back(); this.show();
    if (document.fonts && document.fonts.load) document.fonts.load('500 11px "Hanken Grotesk"').then(function () { self.back(); self.show(); });
  }
  // the three stretches of the plot, as shares of its width
  Player.prototype.panes = function () { var f = this.m.f, w = this.o.widths; return [[0, w[0], 0, f.a - 1], [w[0], w[0] + w[1], f.a, f.b - 1], [w[0] + w[1], 1, f.b, f.n - 1]]; };
  Player.prototype.share = function (at) { var P = this.panes(), i = at <= P[0][3] ? 0 : at < P[2][2] ? 1 : 2, p = P[i]; return p[0] + (p[1] - p[0]) * Math.min(1, Math.max(0, (at - p[2]) / (p[3] - p[2]))); };
  Player.prototype.frame = function (x) { var P = this.panes(), i = x < P[0][1] ? 0 : x < P[1][1] ? 1 : 2, p = P[i]; return Math.round(p[2] + (p[3] - p[2]) * (x - p[0]) / (p[1] - p[0])); };
  Player.prototype.rate = function (at) { var P = this.panes(), i = at <= P[0][3] ? 0 : at < P[2][2] ? 1 : 2; return (P[i][3] - P[i][2]) / this.o.seconds[i]; };
  Player.prototype.show = function () {
    var k = Math.max(0, Math.min(this.m.f.n - 1, Math.floor(this.at))), s = words(this.v[k]); this.m.draw(k, this.rate(k));
    this.f1[0].textContent = num(this.m.f.flip(k)); this.f1[1].textContent = 'of ' + num(this.m.run.flips);
    this.f2[0].textContent = num(this.m.placed(k)); this.f2[1].textContent = 'of ' + num(this.m.total) + ' ' + this.m.word;
    this.f3[0].textContent = s[0]; this.f3[1].textContent = s[1] || (this.v[k] ? '' : 'solved');
    var x = this.share(k); if (document.activeElement !== this.pos || this.dir) this.pos.value = Math.round(x * 1000); this.cursor(x);
  };
  Player.prototype.geo = function () { var w = this.plot.clientWidth || 300, h = this.plot.clientHeight || 132; return { w: w, h: h, d: Math.min(window.devicePixelRatio || 1, 2.5), l: 40, r: w - 6, top: 50, bot: h - 18 }; };
  // whole run to scale on top, then lines down to the three stretches below it
  Player.prototype.back = function () {
    var G = this.geo(), c = this.base = this.base || document.createElement('canvas'); c.width = this.plot.width = Math.round(G.w * G.d); c.height = this.plot.height = Math.round(G.h * G.d);
    var g = c.getContext('2d'), o = this.o, P = this.panes(), f = this.m.f, run = this.m.run, W = G.r - G.l, self = this, i, k; g.setTransform(G.d, 0, 0, G.d, 0, 0); g.clearRect(0, 0, G.w, G.h);
    g.font = '500 11px "Hanken Grotesk","Helvetica Neue",Arial,sans-serif'; g.textBaseline = 'alphabetic';
    function X(flip) { return G.l + W * (o.before + flip) / o.whole; }
    function px(x) { return G.l + W * x; }
    var on = o.stages.length > 1 && o.stages.filter(function (s) { return s[3]; })[0];
    g.fillStyle = '#B4BAC0'; g.textAlign = 'left'; g.fillText(on ? on[0] + ' in the whole solve' : 'The whole solve', G.l, 10); g.textAlign = 'right'; g.fillText(num(o.whole) + ' changes in all', G.r, 10);
    o.stages.forEach(function (s) {
      var a = G.l + W * s[1] / o.whole, b = G.l + W * s[2] / o.whole; g.fillStyle = s[3] ? 'rgba(236,231,218,.3)' : 'rgba(236,231,218,.09)'; g.fillRect(a, 15, b - a - 1, 15);
      g.fillStyle = s[3] ? '#ECE7DA' : '#86909B'; g.textAlign = 'left'; if (g.measureText(s[0]).width + 10 < b - a) g.fillText(s[0], a + 5, 26.5);
    });
    var span = [[0, run.head], [run.head, run.flips - run.tail], [run.flips - run.tail, run.flips]], tint = ['rgba(127,176,255,.30)', 'rgba(236,231,218,.10)', 'rgba(230,204,132,.30)'];
    for (i = 0; i < 3; i++) {
      var a = X(span[i][0]), b = Math.max(a + .8, X(span[i][1])), x0 = px(P[i][0]) + (i ? 2 : 0), x1 = px(P[i][1]) - (i < 2 ? 2 : 0);
      g.fillStyle = tint[i]; g.beginPath(); g.moveTo(a, 30); g.lineTo(b, 30); g.lineTo(x1, G.top); g.lineTo(x0, G.top); g.closePath(); g.fill();
      g.fillStyle = '#0B1522'; g.fillRect(x0, G.top, x1 - x0, G.bot - G.top); g.fillStyle = tint[i]; g.fillRect(x0, G.top, x1 - x0, 2);
      if (i !== 1) { g.fillRect(a, 13, Math.max(1.6, b - a), 17); }
      g.fillStyle = '#B4BAC0'; g.textAlign = 'left'; g.fillText(o.captions[i], x0, G.bot + 13);
    }
    var lo = Math.log(this.low), hi = Math.log(this.top * 1.15);
    function Y(v) { return v ? G.bot - (Math.log(v) - lo) / (hi - lo) * (G.bot - G.top - 4) : G.bot; }
    g.textAlign = 'right'; g.fillStyle = '#86909B'; g.strokeStyle = 'rgba(236,231,218,.12)'; g.lineWidth = 1;
    var last = 1e9; for (var e = Math.floor(Math.log10(this.top)); Math.pow(10, e) > this.low * 2; e--) {
      var v = Math.pow(10, e), y = Y(v), u = words(v), t = u[1] ? Math.round(+u[0]) + ' ' + u[1].charAt(0).toUpperCase() : num(v); g.beginPath(); g.moveTo(G.l, y); g.lineTo(G.r, y); g.stroke();
      if (Math.abs(last - y) > 12 && y < G.bot - 13) { g.fillText(t, G.l - 4, y + 4); last = y; }
    }
    g.fillText('0', G.l - 4, G.bot + 1); g.textAlign = 'left'; g.fillText('Clashes', 0, G.top - 9);
    P.forEach(function (p, i) {
      var x0 = px(p[0]) + (i ? 2 : 0), x1 = px(p[1]) - (i < 2 ? 2 : 0), n = p[3] - p[2]; function x(k) { return x0 + (x1 - x0) * (k - p[2]) / n; }
      g.save(); g.beginPath(); g.rect(x0, G.top - 2, x1 - x0, G.bot - G.top + 3); g.clip();
      g.fillStyle = 'rgba(174,138,58,.42)'; g.beginPath(); g.moveTo(x0, G.bot); for (k = p[2]; k <= p[3]; k++) g.lineTo(x(k), G.bot - self.p[k] * (G.bot - G.top - 2)); g.lineTo(x1, G.bot); g.closePath(); g.fill();
      g.strokeStyle = '#ECE7DA'; g.lineWidth = 1.2; g.beginPath(); for (k = p[2]; k <= p[3]; k++) { if (k === p[2]) g.moveTo(x(k), Y(self.v[k])); else g.lineTo(x(k), Y(self.v[k])); } g.stroke(); g.restore();
    });
    var end = self.v[self.v.length - 1], ye = Y(end), t = end ? words(end).join(' ') + ' left' : '0 left', tw = g.measureText(t).width;
    g.fillStyle = 'rgba(10,17,27,.86)'; g.fillRect(G.r - tw - 17, ye - 16, tw + 8, 15); g.fillStyle = '#F5F2EA'; g.textAlign = 'right'; g.fillText(t, G.r - 13, ye - 4.5); g.beginPath(); g.arc(G.r, ye, 3.4, 0, 7); g.fill();
  };
  Player.prototype.cursor = function (x) {
    var G = this.geo(), g = this.plot.getContext('2d'), X = G.l + (G.r - G.l) * x, o = this.o, flip = this.m.f.flip(Math.floor(this.at)), T = G.l + (G.r - G.l) * (o.before + flip) / o.whole;
    g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, this.plot.width, this.plot.height); g.drawImage(this.base, 0, 0); g.setTransform(G.d, 0, 0, G.d, 0, 0);
    g.fillStyle = '#E6CC84'; g.fillRect(X - 1, G.top - 2, 2, G.bot - G.top + 2); g.beginPath(); g.arc(X, G.bot, 6, 0, 7); g.fill(); g.beginPath(); g.moveTo(T, 30); g.lineTo(T - 4, 36); g.lineTo(T + 4, 36); g.closePath(); g.fill();
  };
  Player.prototype.run = function (dir, stop) {
    var self = this; if (playing && playing !== this) playing.pause(); playing = this; this.dir = dir; this.stop = stop; this.btn.textContent = 'Pause'; this.last = performance.now(); this.tick = (this.tick || 0) + 1; var id = this.tick, x = this.share(this.at);
    function step(t) {
      if (!self.dir || self.tick !== id) return;
      var dt = Math.min(100, Math.max(0, t - self.last)) / 1000; self.last = t;
      if (self.dir < 0) { x -= dt / 2.6; if (x <= 0) { self.at = 0; self.show(); self.dir = 1; self.stop = self.m.f.n - 1; } else self.at = self.frame(x); }      // the finished picture comes apart, all the way back to the start
      else self.at = Math.min(self.stop, self.at + dt * self.rate(self.at));
      self.show(); if (self.dir > 0 && self.at >= self.stop) { self.pause(); return; } requestAnimationFrame(step);
    }
    requestAnimationFrame(step);
  };
  Player.prototype.play = function () { var end = this.m.f.n - 1; if (this.at >= end) { if (still) { this.at = 0; this.run(1, end); } else this.run(-1, end); } else this.run(1, end); };
  Player.prototype.stretch = function (i) { var p = this.panes()[i]; this.pause(); this.at = p[2]; this.show(); if (this.hero.getBoundingClientRect().top < 60 || this.hero.getBoundingClientRect().top > 200) this.hero.parentNode.scrollIntoView({ block: 'start', behavior: still ? 'auto' : 'smooth' }); this.run(1, p[3]); };
  Player.prototype.pause = function () { if (!this.dir) return; this.dir = 0; this.btn.textContent = 'Play'; this.show(); };

  function big(n) { var w = words(n); return w[0] + (w[1] ? ' ' + w[1] : ''); }
  function every(run) { return num(run.middle[1] - run.middle[0]); }
  function groups(N) { return N * (N - 1) / 2 * (N - 2) / 3 * (N - 3) / 4; }
  var B = RUNS.bloom, M = RUNS.rush, whole = B.flips + M.flips, ALL = groups(B.points);
  $('p-groups').textContent = num(ALL); $('p-blocks').textContent = B.blocks; $('p-blocks2').textContent = B.blocks;
  var PLAY = 'The picture shows the finished coloring. Press Play: it comes apart, then builds up again. Watch the white line below it: at the end it reaches 0.';
  $('b-lede').textContent = 'Each change recolors one whole block, about ' + big(ALL / B.blocks) + ' groups at once. In the drawing, the large square is all the groups and the gold square is one block.';
  $('m-lede').textContent = 'Each change recolors one tile. Most tiles hold ' + num(M.groups) + ' groups, about ' + Math.round(ALL / B.blocks / M.groups) + ' times fewer than a block. In the drawing, the dot is one tile. A clash has fewer copies in this step too, ' + num(M.groups) + ' at most.';
  (function () {                            // the three steps at a glance, and the names of the steps
    var c = [num(B.flips) + ' changes, ' + F.steps[0].how, 'One calculation', num(M.flips) + ' changes, ' + F.steps[2].how], ic = ['bloom', 'split', 'rush'];
    F.steps.forEach(function (s, i) {
      $('plan').appendChild(el('li', {}, [icon('i-' + ic[i]), el('div', {}, [el('b', { text: (i + 1) + '. ' + s.does }), el('span', { text: c[i] }), el('span', { class: 'left' })])]));
      document.querySelector('.named[data-step="' + (i + 1) + '"]').innerHTML = s.why;
    });
    var t = $('d-names'); t.appendChild(el('tr', {}, [el('th', { text: 'On this page' }), el('th', { text: 'In the write-up' })]));
    F.steps.map(function (s, i) { return ['Step ' + (i + 1) + ': ' + s.does.toLowerCase(), s.name]; }).concat([['Clash', 'Forbidden set, or broken rule'], ['Block', 'Part'], ['Tile', 'Piece'], ['Change', 'Flip'], ['Settings of a run', 'Coordinate'], ['A block that just changed is harder to change back', 'Cooldown'], ['A clash counts for more the longer it lasts', 'Stress']]).forEach(function (r) { t.appendChild(el('tr', {}, [el('td', { text: r[0] }), el('td', { text: r[1] })])); });
  })();
  function blockBeats(m, end) {
    var r = m.run, f = m.f, first = r.lock.reduce(function (a, b) { return Math.max(a, b); }, 0);
    return [
      ['First ' + num(r.head) + ' changes', 'Clashes drop fast, from ' + big(m.sets(0)) + ' to ' + big(m.sets(f.a - 1)) + '.'],
      ['Next ' + num(r.flips - r.head - r.tail) + ' changes', 'The long middle. Blocks change back and forth, and the number of clashes goes up and down without reaching 0. Only 1 change in ' + every(r) + ' is shown.'],
      ['Last ' + num(r.tail) + ' changes', 'One after another, the blocks settle. The first one does so ' + num(first) + ' changes before the end. ' + end]
    ];
  }
  function stages(on) { return [['Step 1', 0, B.flips, on === 0], ['Step 3', B.flips, whole, on === 1]]; }
  function captions(r) { return ['First ' + num(r.head), '1 in ' + every(r), 'Last ' + num(r.tail)]; }
  var W1 = [0.2, 0.24, 0.56], left = 0;
  (function () {
    var m = new R.Blocks(B); drawChange($('b-change'), 1 / B.blocks); left = m.sets(m.f.n - 1);
    new Player($('b-run'), m, { intro: 'The picture shows the coloring at the end of this step. Press Play: it comes apart into its parts, then builds up again in the order in which they settled. Watch the white line below it: a run is solved when the line reaches 0. In this step it doesn’t.', aside: 'During the run, nothing showed which change of a block would be its last. The page can mark it because the run is over.', picture: 'The coloring as rings, filling in block by block', before: 0, whole: whole, stages: stages(0), widths: W1, seconds: [4, 4, 18], captions: captions(B), beats: blockBeats(m, big(left) + ' clashes are left.') });
  })();
  (function () {
    drawChange($('m-change'), 1 / M.tiles); pieces();
    var m = new R.Tiles(M), f = m.f, at = function (k) { return num(m.placed(k)); };
    R.rush = m;
    [left, m.sets(0), 0].forEach(function (v, i) { document.querySelectorAll('#plan .left')[i].textContent = v ? big(v) + ' clashes left' : '0 clashes left: solved'; });
    $('s-free').textContent = M.free.length; $('s-whole').textContent = B.blocks - M.free.length;
    $('s-lede').textContent = 'So far, all groups in a block, or in half of one, had to share one color. This step works out which blocks need some of both. A calculation gives every block a mix of red and blue, and adjusts the mixes until they stop changing. A block that ends up close to one color stays whole. The others are broken into smaller pieces, called tiles, and in step 3 each tile can take its own color.';
    $('s-more').textContent = 'The picture shows the blocks in the same places as the small squares of step 1. The outlined one has changed from red to blue since the end of the replay above. With that, ' + big(m.sets(0)) + ' clashes are left.';
    new Player($('m-run'), m, { intro: 'Now every large square is a block, and every small dot in it is a tile. There are ' + num(M.tiles) + ' tiles. ' + num(M.can) + ' of them may change: all tiles of the ' + M.free.length + ' broken blocks, and one tile in each of the other ' + (B.blocks - M.free.length) + '. ' + PLAY + ' As it does, the yellow dots get fewer.', aside: 'In the finished picture, look for specks: tiles that ended in a different color from the rest of their block. The empty spaces are only gaps in the layout, and one block is half the size of the others.', picture: 'The coloring as tiles, settling one by one', before: B.flips, whole: whole, stages: stages(1), widths: [0.23, 0.47, 0.3], seconds: [8, 11, 11], captions: captions(M), beats: [
      ['First ' + num(M.head) + ' changes', 'Clashes drop from ' + big(m.sets(0)) + ' to ' + big(m.sets(f.a - 1)) + '. Most tiles, ' + at(0) + ' of ' + num(m.total) + ', never change in this step, so they are bright from the start. Most of them are in whole blocks.'],
      ['Next ' + num(M.flips - M.head - M.tail) + ' changes', 'Every 4 million changes, the program turns up how hard it is to change a tile back, then slowly turns it down again. The line jumps up each time and then falls. Only 1 change in ' + every(M) + ' is shown.'],
      ['Last ' + num(M.tail) + ' changes', 'The last ' + num(m.total - m.placed(f.b)) + ' tiles settle. On the very last change, the clashes go from ' + big(m.sets(f.n - 2)) + ' to 0. Those last clashes are all copies of one another, so one change ends them all. The 744 points work.']
    ] });
  })();
  (function () {
    var E = RUNS['888'], n = groups(888); drawChange($('e-change'), 1 / E.blocks);
    $('e-lede').textContent = '888 points have ' + big(n) + ' groups of four, tied into ' + E.blocks + ' blocks. Each change recolors one block, about ' + big(n / E.blocks) + ' groups at once.';
    [['888', PLAY], ['710', PLAY]].forEach(function (x) {
      var id = x[0], r = RUNS[id], m = new R.Blocks(r);
      new Player($('r-' + id), m, { intro: x[1], picture: 'The ' + id + '-point coloring as rings, filling in block by block', before: 0, whole: r.flips, stages: [[id + ' points', 0, r.flips, true]], widths: W1, seconds: [4, 4, 20], captions: captions(r), beats: blockBeats(m, 'On the very last change, the clashes go from ' + big(m.sets(m.f.n - 2)) + ' to 0. They are copies of just a few clashes, so one change ends them all. The ' + id + ' points work.') });
    });
  })();
  F.runOrder.forEach(function (k) {         // dials and settings
    var rf = F.runs[k], box = $('d-' + k); if (!box) return;
    var t = el('table', { class: 'dials' }); rf.dials.forEach(function (d) { t.appendChild(el('tr', {}, [el('th', { scope: 'row' }, [d[0]].concat(d[2] ? [el('small', { text: d[2] })] : [])), el('td', { text: d[1] })])); });
    if (rf.title) box.appendChild(el('h4', { text: rf.title })); box.appendChild(t); box.appendChild(el('h4', { text: 'Settings as the program reads them' })); box.appendChild(el('p', { class: 'mono', text: rf.coordinate }));
  });
  // one change, to scale: a square for the whole coloring and a patch for what one flip changes
  function drawChange(svg, share) {
    var s = 'http://www.w3.org/2000/svg', side = 84 * Math.sqrt(share); function a(n, o) { var e = document.createElementNS(s, n); for (var k in o) e.setAttribute(k, o[k]); svg.appendChild(e); }
    a('rect', { x: 2, y: 2, width: 84, height: 84, fill: '#ECE7DA', 'fill-opacity': '.14' }); a('rect', { x: 50 - side / 2, y: 38 - side / 2, width: side, height: side, fill: '#E6CC84' }); a('circle', { cx: 50, cy: 38, r: 9, fill: 'none', stroke: '#E6CC84', 'stroke-width': 1.5 });
  }
  function pieces() {                       // the blocks in the same places as the squares of step 1: broken ones in small pieces, and the block that changed color outlined
    var cv = $('m-pieces'), w = cv.clientWidth, h = cv.clientHeight, d = Math.min(window.devicePixelRatio || 1, 2.5), g = cv.getContext('2d'), rows = 4, cols = Math.ceil(B.blocks / rows), sx = w / cols, sy = h / rows, at = new R.Blocks(B).slots(cols, rows);
    cv.width = Math.round(w * d); cv.height = Math.round(h * d); g.setTransform(d, 0, 0, d, 0, 0);
    for (var i = 0; i < M.part.length; i++) {
      var x = Math.floor(at[i] / rows) * sx, y = at[i] % rows * sy, cw = (sx - 2) / 2, ch = (sy - 2) / 3; g.fillStyle = +M.part.charAt(i) ? '#EF4444' : '#3B82F6';
      if (M.free.indexOf(i) < 0) g.fillRect(x + .25, y + .25, sx - .5, sy - .5); else for (var k = 0; k < 6; k++) g.fillRect(x + 1 + k % 2 * cw + .4, y + 1 + Math.floor(k / 2) * ch + .4, cw - 1.2, ch - 1.4);
      if (M.changed.indexOf(i) >= 0) { g.strokeStyle = '#F5F2EA'; g.lineWidth = 1.8; g.strokeRect(x, y, sx, sy); }
    }
  }

  // ------------------------------------------------------------------ Compare: every coloring, side by side
  (function () {
    near($('t-0'), function () { [12, 62, 744].forEach(function (m, i) {
      var c = new Chart($('t-' + i)), col = R.decode(LINES['744']); c.show(744, m, col, LINES['744'].turn, 'thumb'); if (!i) c.pick(0, 2);
    }); });
    F.puzzles.forEach(function (n, i) {
      var root = $('c-' + (i + 1)), cards = [], ids = [n.earlier[0], n.now[0]].concat(n.earlier.slice(1), n.now.slice(1));
      var grid = el('div', { class: 'grid' }), range = el('input', { type: 'range', min: '0', max: '20', step: '1', value: '20', 'aria-label': 'Points shown, puzzle ' + (i + 1) });
      ids.forEach(function (id, k) {
        var c = F.colorings[id], cv = el('canvas', { role: 'img', 'aria-label': 'Chart of ' + c.points + ' points by ' + c.by }), shown = el('small', {}), tag = k === 0 ? 'Old record' : k === 1 ? 'New record' : i ? 'The record before that' : k === 2 ? 'Also 684 points, found separately' : 'First result past the old record';
        grid.appendChild(el('figure', { class: k === 1 ? 'mine' : '' }, [el('div', { class: 'case' }, [cv]), el('figcaption', {}, [el('b', { text: num(c.points) + ' points' }), el('span', { text: tag }), el('small', { text: c.by + ', ' + c.date }), shown])]));
        cards.push({ id: id, ch: new Chart(cv), e: LINES[id], shown: shown, m: 0 });
      });
      root.appendChild(grid); grid.insertAdjacentElement('beforebegin', el('div', { class: 'row' }, [el('span', { text: 'Fewer points' }), range, el('span', { text: 'All' })]));
      root.insertBefore(el('p', { class: 'note', text: 'With fewer points, the rings turn back into single rectangles.' }), root.firstChild);
      function set() {
        var f = range.value / 20; cards.forEach(function (c) {
          var want = Math.log(20) + f * (Math.log(c.e.points) - Math.log(20)), m = c.e.stops.reduce(function (a, b) { return Math.abs(Math.log(b) - want) < Math.abs(Math.log(a) - want) ? b : a; });
          if (m === c.m) return; c.m = m; c.ch.show(c.e.points, m, R.decode(c.e), c.e.turn, c.id); c.shown.textContent = num(m) + ' of ' + num(c.e.points) + ' points shown';
        });
      }
      range.addEventListener('input', set); near(grid, set);
    });
  })();

  // ------------------------------------------------------------------ Records: published best and new best
  var records = (function () {
    function link(key, label) { var s = F.sources[key]; return s ? el('a', { href: s.url, text: label, rel: 'noopener' }) : document.createTextNode(label); }
    return {
      start: function () {
        var f = $('r-follows'); f.textContent = '';
        f.appendChild(el('tr', {}, [el('th', { text: 'Number' }), el('th', { text: 'Printed value' }), el('th', { text: 'Implied by the old records' }), el('th', { text: 'Implied by the new ones' })]));
        F.follows.forEach(function (r) {
          f.appendChild(el('tr', {}, [el('td', { class: 'n', text: r.number }), el('td', {}, [power(r.was), el('small', { text: r.who })]), el('td', {}, [power(r.implied || '')]), el('td', {}, [el('b', {}, [power(r.now)])])]));
        });
        var s = $('r-sources'); s.textContent = '';
        Object.keys(F.sources).forEach(function (k) {
          var x = F.sources[k];
          s.appendChild(el('li', {}, [el('a', { href: x.url, text: x.text, rel: 'noopener' }), el('small', { text: 'Used here: ' + x.used + '. License: ' + x.license + '.' })]));
        });
      }
    };
  })();

  records.start();
  (function () {                            // the two puzzles side by side: rule, old record, new record
    $('searched').textContent = F.searched;
    F.puzzles.forEach(function (p, i) {
      var rec = F.records[i], old = F.colorings[p.earlier[0]], now = F.colorings[p.now[0]], src = F.sources[rec.source];
      function row(cls, label, c, who) { var b = el('i', {}); b.style.width = c.points / now.points * 100 + '%'; return el('div', { class: 'rec ' + cls }, [el('span', { class: 'k', text: label }), el('b', {}, [num(c.points)].concat(cls === 'new' ? [el('em', { text: '+' + (now.points - old.points) })] : [])), el('div', { class: 'track' }, [b]), el('small', {}, who)]); }
      $('duo').appendChild(el('article', {}, [el('h3', { text: 'Puzzle ' + (i + 1) }), el('p', { text: p.rule }),
        row('old', 'Old record', old, [el('a', { href: src.url, text: old.by, rel: 'noopener' }), ', ' + old.date.replace(/^(\w{3})\w* /, '$1 ')]), row('new', 'New record', now, [now.by + ', ' + now.date.replace(/^(\w{3})\w* /, '$1 ')])]));
    });
  })();
  spy();
})();
