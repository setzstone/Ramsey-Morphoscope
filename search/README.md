# Morphoscope: one config for each result

Built on setz's morphoscope method. A medium of two-color parts with conflicting pulls is moved by a single loop and steered with dials until no rule is broken. The 888 and 710 points come from one program, `morphoscope`, and were found with earlier versions of it. The 744 points took three more steps after the same loop, in `bloom-rush/`. Each config replays to the same coloring in the same number of flips.

| Config | Result | Rules | Start | Flips to the answer |
| --- | --- | --- | --- | --- |
| `configs/744-points.txt` | R(6,6;4) ≥ 745 | no six points all one color | 1032531 | 301,430, then 18,176,214 flips of relaxation |
| `configs/710-points.txt` | R(6,6;4) ≥ 711 | no six points all one color | 70014 | 5,160,270 |
| `configs/888-points.txt` | R(5,7;4) ≥ 889 | no five points all A, no seven points all B | 68037 | 2,745,014 |

## Names in the code

The write-up and these notes use names closer to physics. The programs, files and configs keep the names from the time of the search, so that every replay still works.

| In the code | Name here | What it does |
| --- | --- | --- |
| `bloom` | Symmetry breaking | Gives up half of the symmetry, so some parts come apart into two halves |
| `split` | Partial melting | Picks the parts that come apart into small pieces and keeps the rest whole. The name is an analogy |
| `rush` | Relaxation | Flips the pieces one at a time until no rule is broken |
| `tire`, and `rest` in `rush.c` | Cooldown | Makes a part or piece that just flipped harder to flip for a while |
| `pressure` | Stress | Adds weight to a rule while it is broken |

In a race, the settings `no-tire`, `no-pressure` and `pressure-never-fades` leave out the cooldown, leave out the stress, and keep the stress from fading.

## Replay the results

    sh replay.sh 744
    sh replay.sh 888
    sh replay.sh 710

Each compiles the programs if needed, replays the run from its config and compares the coloring with the answer file one folder up. Each ends with `SAME ANSWER`. The first takes about half an hour and the other two one to three minutes on a recent processor. Needs Linux and gcc or clang on a 64-bit Intel or AMD processor. The 888 needs AVX-512 VBMI2, described under "Two mediums, one loop".

## Use it

    sh build.sh

    ./morphoscope replay configs/710-points.txt
    ./morphoscope hunt   configs/710-points.txt 40
    ./morphoscope race   configs/comparison-642-points.txt 4 32

- **replay** runs the config's first setting from its start. If no rule is left broken, the coloring is written to `answer_<rules>_<points>.txt`. The same config always replays to the same end.
- **hunt** runs the same setting on one new start after another, on every core, for the given number of minutes or until one start lands. Two more numbers set the cores and the seconds given to each start (120 unless set). Each hunt adds a line to `hunts.csv`.
- **race** runs every setting in the config on the same starts with the same number of flips, here 4 million flips a start on 32 starts, and lists them best first. Solves count first, then how often a setting comes within one or two broken rules. Every run gets a line in `race.csv`. The limit is in flips and not in seconds, so the counts do not depend on the speed of the computer. The comparison in the write-up takes about half an hour on 4 cores.

## A config

A config is a coordinate written out. Lines that begin with `#` are notes.

    rules 6 6
    puzzle 709
    start 70014
    strongest recoil 1.25 12 .04 .04 10000 0 1 0

- `rules` sets the puzzle: `6 6` or `5 7`.
- `puzzle` is a prime. The puzzle has one more point than that.
- `start` is the numbered start. A hunt or a race counts up from it.
- Every other line is a setting: a name, a kind and its dials. A race runs all the settings in the file. A replay or a hunt runs the first.

## The morphoscope and its dials

The loop is one morphoscope, `recoil`. The part with the most pull on it flips and is then harder to flip for a while. A part that flips against its pull stays harder to flip for longer. Every rule that is broken gets heavier, and that weight fades. No random numbers are used while it runs.

| # | Dial | 710 points | 888 points |
| --- | --- | --- | --- |
| 1 | cooldown | 1.25 | 0.8 |
| 2 | cooldown half-life, in flips | 12 | 6 |
| 3 | stress on A rules | 0.04 | 0.015 |
| 4 | stress on B rules | 0.04 | 0.013 |
| 5 | stress half-life, in flips (0 = never fades) | 10000 | 30000 |
| 6 | recoil: share of the opposing pull added to the cooldown | 0 | 1 |
| 7 | weight of a B rule (an A rule weighs 1) | 1 | 0.75 |
| 8 | extra cooldown for a part that turns A | 0 | 0 |

The 710-point answer was found by the kind then called `strongest`. It is this same loop with the recoil dial at 0, so it is now a setting and not a kind of its own.

`anneal` and `probsat` are not morphoscopes. They are two standard random searches, kept for comparison in a race.

- `anneal`: simulated annealing. Dials: starting temperature, final temperature, sweeps from one to the other, weight of a B rule.
- `probsat`: takes one broken rule at random, then flips one of its parts at random, with odds that fall with the number of rules that flip would break. Dials: a number added to that count, and the power the odds fall by. It runs with `rules 6 6` only, where every rule is listed.

## Two mediums, one loop

`recoil.h` has the loop, written once. Each medium file includes it.

- `medium_6_6.c`: every set of six points is one rule, listed at the start (about 16 seconds near 700 points). A rule that contains a shorter rule of 9 parts or fewer is dropped. `bloom-rush/build.c` does the same with 8 parts or fewer. Some covered rules stay in the lists, and a replay needs them there. Both colors share the rules, so dials 3 and 4 have to be equal and dial 7 has to be 1.
- `medium_5_7.c`: the rules of five are listed, and one that contains a shorter rule of 3 parts or fewer is dropped, which leaves no covered rule at 888 points. The rules of seven, about 121 million before repeats are merged, are found as the run goes. A part that is alone in a rule of five is set to B at the start and stays B. It needs a processor with AVX-512 VBMI2 (Intel Ice Lake or newer, AMD Zen 4 or newer). On another processor the program builds without this medium, and everything with `rules 6 6` still runs.

The two mediums keep their sums in different precision, single for 6 6 and double for 5 7, as the two earlier versions did. With both kept, each result replays to the flip.

## The 744 points: symmetry breaking, partial melting, relaxation

`configs/744-points.txt` is read by `replay.sh`, not by `morphoscope`. The programs are in `bloom-rush/`. None of them uses random numbers while it runs.

- **Symmetry breaking** (`bloom`) runs `recoil` with dials .8, 12, .04, 10000 and 1 on the puzzle with full symmetry. In `bloom 5 40 3`, the 5 says to carry the coloring over whenever 5 rules or fewer are broken, and the 40 says to run the loop for up to 40 flips on the puzzle with less symmetry. Colorings that come down to 3 broken rules or fewer are written to `near-misses.txt`.
- **Partial melting** (`split`) picks the parts of one of those that are worth taking apart. In `split 301430 .002`, the first number is the flip at which the near miss was met. A part is set free when its share of each color settles above .002. The other parts keep one color.
- **Relaxation** (`rush`) takes the free parts apart and flips the pieces. The numbers after `rush` are, in order:

| Number | Meaning |
| --- | --- |
| 1.2 | Cooldown: added to the cost of a piece each time it flips |
| 4 and 40 | The half-life of that cooldown: 4 times the number of broken sets, plus 40 flips |
| 60 | How many broken sets are looked at for each flip, at most |
| .0005 | Stress: how much heavier one broken set gets at each flip, taken in turn |
| 2000000 | The half-life of that added weight, in flips |
| 4000000 1.3 .6 | The cycle: the cooldown is multiplied by a factor that falls from 1.3 to .6 over 4 million flips and then starts over |
| 6 | Hold: a cycle does not start over while the running average of broken sets is below 6 |

To hunt at 744 points or another prime plus one, where the prime is 3 mod 4 for `rush`:

    cd bloom-rush && sh build.sh
    ./build 743 pgl && ./build 743
    ./bloom 743 2400 1 1000000 5 40 4 100000 4
    ./split 743 near-misses.txt <start> <flip> .002 parts.txt
    ./rush 743 near-misses.txt <start> <flip> parts.txt 40000000 1.2 4 40 60 .0005 2000000 4000000 1.3 .6 6

`<start>` and `<flip>` are the second and third numbers of a line in `near-misses.txt`. Most near misses are not solved. A good sign is an average of 10 to 20 broken sets near the end of a cycle.

## Files

| File | What it is |
| --- | --- |
| `morphoscope.c` | Reads a config and runs a replay, a hunt or a race |
| `recoil.h` | The morphoscope: one loop. Also the two standard random searches |
| `medium.h` | What every medium shares |
| `medium_6_6.c`, `medium_5_7.c` | The two mediums |
| `configs/744-points.txt`, `configs/888-points.txt`, `configs/710-points.txt` | The three results |
| `bloom-rush/` | The programs for the 744 points: `build.c` lists the rules, and `bloom.c`, `split.c` and `rush.c` are the three steps |
| `configs/comparison-642-points.txt` | A race: the morphoscope whole, with one force taken away at a time, and the standard random searches |
| `comparison-642-points.csv` | The outcome of that race: every run with its start, its flips and whether it solved |
| `build.sh` | Compiles the program |
| `replay.sh` | Replays one result and compares it with its answer file |
