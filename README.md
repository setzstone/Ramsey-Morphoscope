# Two new records in a coloring puzzle: R(6,6;4) ≥ 745 and R(5,7;4) ≥ 889

stone, setz · December 29, 2026 · [doi:10.5281/zenodo.25886965](https://doi.org/10.5281/zenodo.25886965)

Take some points. Any four of them are a group, and every group is red or blue. One pattern is forbidden: in the first puzzle, six points whose groups of four all have the same color. The most points that anyone has colored without the forbidden pattern is the record. This repository holds two new records, the proofs that they are right, and the tool that found them.

### ▶ [Open the interactive page](https://setzstone.github.io/Ramsey-Morphoscope/)

It has the puzzle to try yourself and a replay of both solves, change by change. This page is a shorter tour of the same story.

<p align="center">
  <a href="https://setzstone.github.io/Ramsey-Morphoscope/"><img src="pictures/records.png" width="480" alt="Puzzle 1, where six points whose groups are all the same color are forbidden: the old record is 684 points (Hashimoto, November 23, 2026) and the new record is 744 points (setz, December 29, 2026). Puzzle 2, where five points whose groups are all red or seven whose groups are all blue are forbidden: the old record is 858 points (Lysenstøen, November 26, 2026) and the new record is 888 points (setz, December 28, 2026). A button says: Open the interactive page."></a>
</p>

Each disc is a picture of a new coloring, and [how to read it](#how-to-read-a-ring-picture) comes further down. The 745 and 889 in the title are the same two records in the notation that mathematicians use, which counts one more. That is explained below too.

The old records are the largest published colorings that web searches found up to December 29, 2026: [Hashimoto's](https://doi.org/10.5281/zenodo.24474219) for puzzle 1 and [Lysenstøen's](https://arxiv.org/abs/2612.00040) for puzzle 2. The full account, with the mathematics, is in [`WRITEUP.pdf`](WRITEUP.pdf).

## The puzzle, starting small

Start with a small version. Every two points are joined by a line, and every line is red or blue. The goal is to have no triangle with all three sides in one color. In the animation all lines start red, so every triangle counts. Then lines turn blue one at a time.

<p align="center">
  <a href="https://setzstone.github.io/Ramsey-Morphoscope/#question"><img src="pictures/puzzle-small.gif" width="440" alt="Animation. Five points with every line between them red make 10 one-color triangles. The five lines of the star turn blue one at a time, and the count falls from 10 to 0. Then six points: all lines red make 20 one-color triangles. The six outside lines turn blue one at a time, and the count falls to 2, the lowest possible for six points."></a>
</p>

With 5 points it can be done. With 6 points it can't: however the lines are colored, at least two one-color triangles remain. So 6 is the first number of points that can't work. Every version of the puzzle has such a first number.

### The records use the same game with bigger pieces

<p align="center">
  <img src="pictures/groups-of-four.png" width="440" alt="Left: a circle of points with two groups of four drawn as four-sided shapes, one red and one blue, sharing two points. Right: six points and their 15 groups of four, drawn one by one, all red.">
</p>

In the record puzzles, a color belongs to a group of four points and not to a line. What has to be avoided is called a **clash**.

- **Puzzle 1:** a clash is six points whose 15 groups all have the same color.
- **Puzzle 2:** the two colors have different rules. A clash is five points whose groups are all red, or seven points whose groups are all blue.

In these two puzzles, nobody knows the first number of points that can't work. What can be done is to show that some number of points still works, by finding a coloring of that many points with no clash. Each such coloring proves that the unknown number is larger. So the score is simple: **more points is better.**

Mathematicians call that first number a Ramsey number and write the rules in brackets. R(6,6;4) is puzzle 1 and R(5,7;4) is puzzle 2, and the 4 stands for groups of four. Since 744 points work in puzzle 1, R(6,6;4) ≥ 745. Since 888 points work in puzzle 2, R(5,7;4) ≥ 889.

## What found these colorings

A computer program that setz calls a **morphoscope**. It starts from a coloring full of clashes and changes it part by part, up to millions of times. A run is solved when no clash is left.

> It's a bit like tuning a radio, and using it to solve a problem is akin to tuning in to the solution.
>
> setz

setz uses the word for any tool in which many parts act on each other until a stable form appears, while a few dials steer what happens. setz's own introduction is the page [How a Morphoscope Works](https://setzstone.github.io/Morphoscope/).

### The parts are blocks of groups

744 points have 12,664,050,126 groups of four, too many to color one at a time. So the program only looks at colorings with a strong symmetry: when a group is moved around the circle, its copies must have the same color.

<p align="center">
  <img src="pictures/blocks.png" width="440" alt="Three drawings of points on a circle. One group of four, drawn red. The same group with a few of its copies, turned around the circle, also red. All copies together, called one block, all red.">
</p>

Turning the circle is only the simplest such move, and the picture shows that one alone. All the groups that are tied together by these moves form one **block**, and each block is red or blue. The 744 points have 124 blocks, and the 888 points have 148.

### What a run does

1. The run starts with some blocks red and some blue. There are billions of clashes.
2. For each block, the program weighs the clashes that a change of its color would end against the new ones that it would start. The block with the strongest pull changes color.
3. The change ends some clashes and starts others. All pulls are worked out again, the next block changes, and so on, often millions of times.
4. Two things keep the run from going in circles. A block that has just changed is harder to change back for a while. And a clash counts for more the longer it lasts.

The dials set how strong these two effects are and how fast they wear off. The same settings always give the same run, so every solve here can be replayed. The animations below are recordings of the real runs.

## Watch 888 points get to 0 clashes

### How to read a ring picture

The points stand on a circle. All groups at once would cover the picture, so it shows only the groups whose four points form a rectangle, each in its color. With hundreds of points the rectangles blend into rings, and where red and blue rings are too thin to tell apart, they look purple.

<p align="center">
  <img src="pictures/ring-reading.png" width="440" alt="Three round charts of the new 744-point coloring. With 12 of its points, single red and blue rectangles can be told apart, and one is outlined. With 62 points the rectangles overlap. With all 744 points they blend into rings.">
</p>

The example is the new 744-point coloring, drawn with 12 of its points, with 62, and with all of them. The discs at the top of this page are pictures of this kind.

### The replay

What to watch:

- **Dim and bright.** A block is dim while it is still going to change, and bright once it has its final color. For most of the run nearly everything stays dim, because nearly every block changes again later. Nothing in the run knew which change would be a block's last. The replay can mark it because the run is over.
- **The white line** counts the clashes. It falls fast at first, then wanders for millions of changes, and drops to 0 only on the very last change.
- **The bar on top** is the whole run. The three panels under it enlarge its start, its middle and its end: the first 100 changes one by one, then 1 change in every 44,932, then the last 4,100 one by one.

<p align="center">
  <a href="https://setzstone.github.io/Ramsey-Morphoscope/#solve2"><img src="pictures/solve-888.gif" width="440" alt="Animation of the run that solved puzzle 2 at 888 points. A ring picture of the coloring and a strip of 148 squares, one for each block, stay dim while blocks keep changing. Readings show the change number, the blocks that have settled, and the clashes, which start at 160 billion. In the last few thousand changes the blocks settle one after another and turn bright. On the last of 2,745,014 changes the clashes go to 0."></a>
</p>

The run took 2,745,014 changes. It was not the first try. Runs with these dial settings went on for about six hours on 4 processor cores, 1.7 billion changes in all, before this one reached 0.

## Puzzle 1 needed three steps

Puzzle 1 was harder. At 744 points, runs that only changed whole blocks kept ending with clashes left. So two more steps were added, in which some blocks are cut into smaller parts called **tiles**.

1. **Change whole blocks.** 301,430 changes of the same kind as in the 888-point run. Now and then, the run also lets some blocks come apart into two halves, each with its own color. Clashes are left at the end.
2. **Break some blocks into tiles.** One calculation works out which blocks need some of both colors: 51 of the 124. The others stay whole.
3. **Change single tiles.** There are 23,064 tiles in all, and 9,506 of them may change. This step made 18,176,214 changes, which took 26 minutes on one core. At the end no clash is left.

The animation shows the ring picture in steps 1 and 2. In step 3 it switches to another picture: every square is a block, every dot in it is a tile, and a yellow dot is a tile that is part of a clash. The bar on top is the whole solve, with step 1 as the thin sliver at its left end.

<p align="center">
  <a href="https://setzstone.github.io/Ramsey-Morphoscope/#solve1"><img src="pictures/solve-744.gif" width="440" alt="Animation of the whole solve of puzzle 1 at 744 points, in three steps. Step 1, change whole blocks: the ring picture brightens as the 124 blocks settle, and 513 million clashes are left. Step 2, break some blocks into tiles: 51 of the 124 blocks are broken, and 308 million clashes are left. Step 3, change single tiles: each block is drawn as a square of small dots, yellow dots are tiles in a clash, and the yellow dots die out until the clashes reach 0 on change 18,477,644."></a>
</p>

In the write-up the three steps are called symmetry breaking, partial melting and relaxation. The names are borrowed from physics.

This was not the first try either. The hunt at 744 points took about seven and a half hours on 4 processor cores in all.

## The new records beside the old ones

<p align="center">
  <img src="pictures/old-and-new.png" width="440" alt="Four ring pictures. Puzzle 1: the old record of 684 points by Hashimoto beside the new record of 744 points. Puzzle 2: the old record of 858 points by Lysenstøen beside the new record of 888 points. All four are made of thin red, blue and purple rings.">
</p>

All four colorings have 0 clashes. At this size they look alike, and the differences are in the widths of the rings. In puzzle 2 red has the stricter rule, so those colorings have more blue in them than red.

The two old records are drawn from the files that their authors published, both under the MIT license. [`docs/THIRD-PARTY.md`](docs/THIRD-PARTY.md) has the details.

<p align="center">
  <a href="https://setzstone.github.io/Ramsey-Morphoscope/"><img src="pictures/open-interactive.png" width="440" alt="Button: Open the interactive page. Try the puzzle and replay both solves."></a>
</p>

## What this shows, and what it doesn't

- Each coloring proves that its number of points works. Nothing here claims that 744 or 888 points is the most possible.
- Each coloring is checked by two separate programs and by a proof in Lean 4, a program that checks a proof step by step. The next section says how to run them yourself.
- Known theorems carry the two results over to other Ramsey numbers. The write-up lists them under "What follows".
- This work has not been peer reviewed.

## Check the results yourself

`WRITEUP.pdf` explains the results. `WRITEUP.md` is the same text. Everything below is for checking them on your own computer.

### Check the colorings in under a minute

Needs Python 3 with numpy:

    python3 verify_744.py answer_744.txt
    python3 verify_888.py answer_888.txt
    python3 verify_710.py answer_710.txt

Each ends with a line that starts with `VALID`. For each coloring a second checker, in C, shares no code with the first:

    gcc -O2 -fopenmp check_744.c -o check_744 && ./check_744 answer_744.txt
    gcc -O2 -fopenmp check_888.c -o check_888 && ./check_888 answer_888.txt
    gcc -O2 check_710.c -o check_710 && ./check_710 answer_710.txt 2

`check_744` writes out all 12.7 billion groups of four. It needs 3 GB of memory and takes about seven minutes on four cores. The other two take seconds. The 2 asks for the whole 710-point check to be repeated from two other sets of three points.

### Check the proofs in Lean

Needs Lean 4.36.0, which `elan` installs by itself from the `lean-toolchain` file. Without `elan`, unpack the 4.36.0 release from releases.lean-lang.org and put its `bin` folder on your path. There is nothing else to download.

    cd lean/744 && lake build
    cd lean/888 && lake build
    cd lean/710 && lake build

The first two take about four minutes each on four cores, the third under a minute. On four cores the 888 build reached about 13 GB of memory and the 744 build about 7 GB, so use a computer with at least 16 GB. The last lines print the theorem and what it rests on: `propext`, `Classical.choice` and `Quot.sound`, Lean's own standard axioms. `Challenge.lean` has the statement alone, with `sorry` in place of a proof, for tools that compare the two. It is not part of the build.

### Run the searches again

Each search has a config. Needs Linux and gcc or clang on a 64-bit Intel or AMD processor:

    cd search
    sh replay.sh 744
    sh replay.sh 888
    sh replay.sh 710

Each replays the run from its config and compares the result with the answer file. Each ends with `SAME ANSWER`, the first after about half an hour and the other two after about one to three minutes on a recent processor. The 888 needs a processor with AVX-512 VBMI2 (Intel Ice Lake or newer, AMD Zen 4 or newer). `search/README.md` explains the configs, the dials, and how to hunt at other sizes.

## What is here

| File | What it is |
| --- | --- |
| `answer_744.txt` | The coloring for R(6,6;4) ≥ 745. Lines with `c`: a cross-ratio, its half and the color. Lines with `f`: a group of four whose piece takes the other color |
| `answer_888.txt` | The coloring for R(5,7;4) ≥ 889: one line per cross-ratio, with its color |
| `answer_710.txt` | A simpler coloring, for R(6,6;4) ≥ 711, in the same form |
| `verify_744.py`, `check_744.c` | Two separate checkers for the 744 points |
| `verify_888.py`, `check_888.c` | Two separate checkers for the 888 points |
| `verify_710.py`, `check_710.c` | Two separate checkers for the 710 points |
| `lean/744/`, `lean/888/`, `lean/710/` | The Lean 4 proofs |
| `search/` | The morphoscope: the programs, with one config for each result |
| `SHA256SUMS` | Check with `sha256sum -c SHA256SUMS` |
| `LICENSES.md` | Which license covers which files |
| `docs/` | The interactive page, with its own notes on what comes from other authors |
| `pictures/` | The pictures and animations on this page |

## Words here and in the write-up

This page and the interactive page use everyday words. The write-up uses the names on the right.

| Here | In the write-up |
| --- | --- |
| Clash | Forbidden set, or broken rule |
| Block | Part |
| Tile | Piece |
| Change | Flip |
| Settings of a run | Coordinate |
| A block that just changed is harder to change back | Cooldown |
| A clash counts for more the longer it lasts | Stress |
| Step 1: change whole blocks | Symmetry breaking |
| Step 2: break some blocks into tiles | Partial melting |
| Step 3: change single tiles | Relaxation |

The animations count every single clash in the whole coloring. The write-up counts kinds of clash. It also counts 31 of the 124 blocks as two halves each, so its 62 freed parts of 155 are the 51 broken blocks of 124 here.

## How to cite

stone, setz, *Two hypergraph Ramsey bounds found with a morphoscope: R(6,6;4) ≥ 745 and R(5,7;4) ≥ 889*, Zenodo, version 1.0.0, January 1, 2027. [doi:10.5281/zenodo.25886965](https://doi.org/10.5281/zenodo.25886965)

The Zenodo record holds the write-up and a copy of this repository as it stood at version 1.0.0.

## Credit

A joint effort between setz and Claude, an AI model made by Anthropic. The morphoscope is setz's idea. Claude wrote these programs following setz's method, ran the searches and wrote the Lean proofs, using Matt Van Horn's proof of R(6,6;4) ≥ 685 (doi:10.5281/zenodo.24918814). The write-up says more under "Credit and use of AI".

The pictures and animations were drawn by Claude from the answer files and the recorded runs, with the drawing code of the interactive page.

## Acknowledgements

setz thanks the [r/ScaleSpace](https://www.reddit.com/r/ScaleSpace/) community for financially supporting this effort.

## More links

More of setz's work, and the community around it:

- [r/ScaleSpace](https://www.reddit.com/r/ScaleSpace/), the community
- [Scale Space Early Access](https://setzstone.itch.io/scale-space) on itch.io
- [Scale Space Cymatist](https://setzstone.itch.io/cymatist) on itch.io
- [Scale Space Intunist](https://setzstone.itch.io/intunist) on itch.io
- [The Clelian hourglass discovery](https://www.reddit.com/r/ScaleSpace/s/wg5hoM6QPE), a post on r/ScaleSpace
- [Scale Space Synthesist](https://zenodo.org/records/20436973) on Zenodo
- [How a Morphoscope Works](https://setzstone.github.io/Morphoscope/), setz's introduction to morphoscopes
