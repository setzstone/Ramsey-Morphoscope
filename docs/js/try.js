/* The small game at the top: color the lines between 5 or 6 points so that no triangle has one color. */
(function () {
  'use strict';
  var root = document.getElementById('try'), NS = 'http://www.w3.org/2000/svg', S = 320, RED = '#EF4444', BLUE = '#3B82F6', n = 5, games = {}, lines = [], tris = [], svg, seg, count, note, show;
  // 1 red, 0 blue. A finished coloring for 5 points, and one with 2 one-color triangles for 6 points, which is the fewest possible
  var best = { 5: function (a, b) { var d = (b - a + 5) % 5; return d === 1 || d === 4 ? 1 : 0; }, 6: function (a, b) { return a % 2 === b % 2 ? 1 : 0; } };
  function el(tag, attrs, text) { var e = document.createElement(tag), k; for (k in attrs || {}) e.setAttribute(k, attrs[k]); if (text) e.textContent = text; return e; }
  function s(tag, attrs) { var e = document.createElementNS(NS, tag), k; for (k in attrs) e.setAttribute(k, attrs[k]); return e; }
  function at(i) { var a = 2 * Math.PI * i / n; return [S / 2 + 128 * Math.sin(a), S / 2 + (n === 5 ? 10 : 0) - 128 * Math.cos(a)]; }
  function each(f) { for (var a = 0; a < n; a++) for (var b = a + 1; b < n; b++) f(a, b, a + '-' + b); }
  // each game keeps its own colors, so switching between 5 and 6 points loses nothing. Every line starts red
  function game() { if (!games[n]) { games[n] = { mine: {}, shown: false, was: null }; each(function (a, b, key) { games[n].mine[key] = 1; }); } return games[n]; }
  function answer() { var o = {}; each(function (a, b, key) { o[key] = best[n](a, b); }); return o; }
  function total(v) { return tris.filter(function (t) { return v[t.keys[0]] === v[t.keys[1]] && v[t.keys[1]] === v[t.keys[2]]; }).length; }
  function turn(key) { var g = game(); if (g.shown) { g.mine = answer(); g.shown = false; } g.was = total(g.mine); g.mine[key] ^= 1; paint(); }
  function paint() {
    var g = game(), state = g.shown ? answer() : g.mine, c = 0; show.setAttribute('aria-pressed', String(g.shown)); lines.forEach(function (l) { var red = state[l.key]; l.line.setAttribute('stroke', red ? RED : BLUE); l.hit.setAttribute('aria-label', 'Line from point ' + (l.a + 1) + ' to point ' + (l.b + 1) + ', ' + (red ? 'red' : 'blue')); });
    tris.forEach(function (t) { var v = t.keys.map(function (k) { return state[k]; }), one = v[0] === v[1] && v[1] === v[2]; if (one) c++; t.shape.setAttribute('fill', one ? (v[0] ? RED : BLUE) : 'none'); });
    count.textContent = c; note.textContent = c === (n === 5 ? 0 : 2) ? (n === 5 ? 'None left: 5 points work.' : '2 is the lowest for 6 points.') : g.was === null ? 'Tap a line. How low can it go?' : 'Last tap: from ' + g.was + ' to ' + c;
  }
  function build(m) {
    n = m; svg.textContent = ''; lines = []; tris = [];
    [].forEach.call(seg.children, function (b) { b.setAttribute('aria-pressed', String(+b.getAttribute('data-n') === n)); });
    for (var a = 0; a < n; a++) for (var b = a + 1; b < n; b++) for (var c = b + 1; c < n; c++) {
      var t = s('polygon', { points: [a, b, c].map(function (i) { return at(i).join(','); }).join(' '), 'fill-opacity': '.2', stroke: 'none', 'pointer-events': 'none' }); svg.appendChild(t); tris.push({ shape: t, keys: [a + '-' + b, a + '-' + c, b + '-' + c] });
    }
    var hits = [];
    each(function (a, b, key) {
      var p = at(a), q = at(b), o = { x1: p[0], y1: p[1], x2: q[0], y2: q[1], 'stroke-linecap': 'round' }, line = s('line', o), hit = s('line', o);
      line.setAttribute('stroke-width', 6); hit.setAttribute('stroke-width', 24); hit.setAttribute('stroke', 'transparent'); hit.setAttribute('class', 'hit'); hit.setAttribute('role', 'button'); hit.setAttribute('tabindex', '0');
      hit.addEventListener('click', function () { turn(key); }); hit.addEventListener('keydown', function (e) { if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); turn(key); } });
      svg.appendChild(line); hits.push(hit); lines.push({ a: a, b: b, key: key, line: line, hit: hit });
    });
    hits.forEach(function (h) { svg.appendChild(h); });
    for (a = 0; a < n; a++) svg.appendChild(s('circle', { cx: at(a)[0], cy: at(a)[1], r: 9, fill: '#F5F2EA', 'pointer-events': 'none' }));
    paint();
  }
  seg = el('div', { class: 'seg', role: 'group', 'aria-label': 'Number of points' });
  [5, 6].forEach(function (m) { var b = el('button', { type: 'button', 'data-n': m }, m + ' points'); b.addEventListener('click', function () { build(m); }); seg.appendChild(b); });
  svg = s('svg', { viewBox: '0 0 ' + S + ' ' + S, class: 'board', role: 'group', 'aria-label': 'Points and the lines between them' });
  var facts = el('div', { class: 'score', 'aria-live': 'polite' }), k = el('span', { class: 'k' }, 'One-color triangles'); count = el('b', {}); note = el('span', { class: 'n' }); facts.appendChild(k); facts.appendChild(count); facts.appendChild(note);
  show = el('button', { type: 'button', class: 'btn' }, 'Show the best answer'); show.addEventListener('click', function () { var g = game(); g.shown = !g.shown; paint(); });
  var again = el('button', { type: 'button', class: 'btn' }, 'Start over'), acts = el('div', { class: 'acts' }); again.addEventListener('click', function () { delete games[n]; paint(); }); acts.appendChild(again); acts.appendChild(show);
  var box = el('div', { class: 'case' }); box.appendChild(svg); [seg, box, facts, acts].forEach(function (e) { root.appendChild(e); });
  build(5);
})();
