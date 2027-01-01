// Sizes, bounds, names, dates and sources: the one file to change when a number changes.
// The line data in lines.js and the run data in runs.js are built from the answer files by add744.py, build_data.py and build_runs744.py, which are kept with the build tools and not in this folder.
window.RAMSEY = window.RAMSEY || {};
window.RAMSEY.facts = {
  author: "setz",
  date: "December 29, 2026",
  searched: "December 29, 2026",

  // the two puzzles, in the order in which the page shows them. Red is color 1 in the answer files, blue is color 0
  puzzles: [
    { number: "R(6,6;4)", rule: "Forbidden: six points whose groups are all the same color.", earlier: ["hashimoto-684", "vanhorn-684"], now: ["744", "710"] },
    { number: "R(5,7;4)", rule: "Forbidden: five points whose groups are all red, or seven whose groups are all blue.", earlier: ["lysenstoen-858", "hashimoto-710"], now: ["888"] }
  ],

  colorings: {
    "744": { number: "R(6,6;4)", points: 744, proves: 745, by: "setz", date: "December 29, 2026", file: "answer_744.txt" },
    "888": { number: "R(5,7;4)", points: 888, proves: 889, by: "setz", date: "December 28, 2026", file: "answer_888.txt" },
    "710": { number: "R(6,6;4)", points: 710, proves: 711, by: "setz", date: "December 26, 2026", file: "answer_710.txt" },
    "hashimoto-684": { number: "R(6,6;4)", points: 684, proves: 685, by: "Hashimoto", date: "November 23, 2026", file: "R664_684_points_rule.json" },
    "vanhorn-684": { number: "R(6,6;4)", points: 684, proves: 685, by: "Van Horn", date: "December 6, 2026", file: "R466/Defs.lean" },
    "lysenstoen-858": { number: "R(5,7;4)", points: 858, proves: 859, by: "Lysenstøen", date: "November 26, 2026", file: "R574_858_points_rule.json" },
    "hashimoto-710": { number: "R(5,7;4)", points: 710, proves: 711, by: "Hashimoto", date: "November 23, 2026", file: "R574_710_points_rule.json" }
  },

  // the names of the three steps of solve 1, here and nowhere else. The page leads with what a step does and shows the name after it.
  // The coordinates below are the lines of the config files, so they keep the keywords of the programs.
  steps: [
    { name: "Symmetry breaking", does: "Change whole blocks", how: "a few seconds",
      why: "The name of this step is <b>symmetry breaking</b>. Now and then, the run briefly lets some blocks come apart into two halves with a color each. In physics, giving up part of a symmetry like that is called symmetry breaking." },
    { name: "Partial melting", does: "Break some blocks into tiles", how: "",
      why: "The name of this step is <b>partial melting</b>. Some blocks stay solid and others come apart, as in ice that has partly melted." },
    { name: "Relaxation", does: "Change single tiles", how: "26 minutes",
      why: "The name of this step is <b>relaxation</b>. In physics, a system that was disturbed and then settles is said to relax. Here that happens over and over." }
  ],

  // dials and coordinate of each run: name, setting, what it does
  runOrder: ["bloom", "rush", "888", "710"],
  runs: {
    "bloom": {
      title: "Step 1",
      coordinate: "rules 6 6   puzzle 743   start 1032531\nbloom 5 40 3",
      dials: [["Cooldown", "0.8", "Makes a block that just changed harder to change back"], ["Cooldown half-life", "12 changes", "How fast that fades"],
              ["Stress", "0.04", "Added to the pull of a clash for every change it lasts"], ["Stress half-life", "10,000 changes", "How fast that fades"],
              ["Recoil", "1", "Extra cooldown for a block that changes although that adds clashes"],
              ["Halves are tried at", "5 broken rules or fewer", "When the run also tries some blocks in two halves"], ["Length of a try", "40 changes at most", ""], ["Good enough for step 2", "3 broken rules or fewer", ""]]
    },
    "rush": {
      title: "Steps 2 and 3",
      coordinate: "split 301430 .002\nrush 1.2 4 40 60 .0005 2000000 4000000 1.3 .6 6",
      dials: [["Step 2 starts at", "change 301,430 of step 1", ""], ["Broken into tiles", "parts that settle between 0.2% and 99.8% red", "Step 2 lets a part be both colors at once and finds its balance"],
              ["Cooldown", "1.2", "Makes a tile that just changed harder to change back"], ["Cooldown half-life", "4 × broken sets + 40 changes", "How fast that fades"],
              ["Broken sets looked at", "60 at most", "Before each change"], ["Stress", "0.0005", "Added to the pull of a broken set for as long as it lasts"], ["Stress half-life", "2,000,000 changes", "How fast that fades"],
              ["Cycle", "4,000,000 changes", "Over a cycle, cooldown goes from 1.3 times its setting down to 0.6 times"], ["A new cycle waits", "while fewer than 6 sets are broken on average", ""]]
    },
    "888": {
      title: "",
      coordinate: "rules 5 7   puzzle 887   start 68037   recoil .8 6 .015 .013 30000 1 .75 0",
      dials: [["Cooldown", "0.8", "Makes a block that just changed harder to change back"], ["Cooldown half-life", "6 changes", "How fast that fades"],
              ["Stress", "0.015 for red, 0.013 for blue", "Added to the pull of a clash for every change it lasts"], ["Stress half-life", "30,000 changes", "How fast that fades"],
              ["Recoil", "1", "Extra cooldown for a block that changes although that adds clashes"], ["Starting weight", "1 for red, 0.75 for blue", "The pull of a clash before any stress"]]
    },
    "710": {
      title: "Dials for this replay",
      coordinate: "rules 6 6   puzzle 709   start 70014   recoil 1.25 12 .04 .04 10000 0 1 0",
      dials: [["Cooldown", "1.25", "Makes a block that just changed harder to change back"], ["Cooldown half-life", "12 changes", "How fast that fades"],
              ["Stress", "0.04", "Added to the pull of a clash for every change it lasts"], ["Stress half-life", "10,000 changes", "How fast that fades"], ["Recoil", "0", "Extra cooldown for a block that changes although that adds clashes"]]
    }
  },

  // published best and new best
  records: [
    { number: "R(6,6;4)", was: "≥ 685", who: "Hashimoto", when: "November 23, 2026", source: "hashimoto", now: "≥ 745", nowWhen: "December 29, 2026" },
    { number: "R(5,7;4)", was: "≥ 859", who: "Lysenstøen", when: "November 26, 2026", source: "lysenstoen", now: "≥ 889", nowWhen: "December 28, 2026" }
  ],
  // bounds that follow from the two above by known theorems; "implied" is what the published 859 and 685 already give
  follows: [
    { number: "R(6,7;4)", was: "≥ 3,551", who: "Hashimoto", implied: "≥ 4,291", now: "≥ 4,441" },
    { number: "R(7,7;4)", was: "≥ 21,301", who: "Hashimoto", implied: "≥ 25,741", now: "≥ 26,641" },
    { number: "R(7,9;5)", was: "> 2^858", who: "Lysenstøen", implied: "> 2^858", now: "> 2^888" },
    { number: "R(8,8;5)", was: "> 2^632", who: "MathWorld, a math encyclopedia", implied: "> 2^684", now: "> 2^744" }
  ],

  sources: {
    hashimoto: { text: "K. Hashimoto, Improved Constructive Lower Bounds for Small Hypergraph Ramsey Numbers, Zenodo, version 1.1.0, November 23, 2026", url: "https://doi.org/10.5281/zenodo.24474219", license: "MIT", used: "the 684-point coloring for R(6,6;4) and the 710-point coloring for R(5,7;4)" },
    vanhorn: { text: "M. Van Horn, A Pure-Kernel Lean 4 Proof of R_5(6,6) ≥ 87 and Stronger-Symmetry Formalization of R_4(6,6) ≥ 685, Zenodo, December 6, 2026", url: "https://doi.org/10.5281/zenodo.24918814", license: "Apache 2.0", used: "a second 684-point coloring for R(6,6;4)" },
    lysenstoen: { text: "C. Lysenstøen, Improving the stepping-up lemma for hypergraph Ramsey numbers, with proofs verified in Lean, arXiv:2612.00040", url: "https://arxiv.org/abs/2612.00040", license: "MIT", used: "the 858-point coloring for R(5,7;4)" }
  }
};
