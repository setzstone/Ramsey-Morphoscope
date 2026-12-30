# R(6,6;4) ≥ 745 and R(5,7;4) ≥ 889: the colorings, their checks and the tool that found them

stone, setz · December 29, 2026

`WRITEUP.pdf` explains the results. `WRITEUP.md` is the same text. Everything below is for checking them on your own computer.

## Check the colorings in under a minute

Needs Python 3 with numpy:

    python3 verify_744.py answer_744.txt
    python3 verify_888.py answer_888.txt
    python3 verify_710.py answer_710.txt

Each ends with a line that starts with `VALID`. For each coloring a second checker, in C, shares no code with the first:

    gcc -O2 -fopenmp check_744.c -o check_744 && ./check_744 answer_744.txt
    gcc -O2 -fopenmp check_888.c -o check_888 && ./check_888 answer_888.txt
    gcc -O2 check_710.c -o check_710 && ./check_710 answer_710.txt 2

`check_744` writes out all 12.7 billion groups of four. It needs 3 GB of memory and takes about seven minutes on four cores. The other two take seconds. The 2 asks for the whole 710-point check to be repeated from two other sets of three points.

## Check the proofs in Lean

Needs Lean 4.36.0, which `elan` installs by itself from the `lean-toolchain` file. Without `elan`, unpack the 4.36.0 release from releases.lean-lang.org and put its `bin` folder on your path. There is nothing else to download.

    cd lean/744 && lake build
    cd lean/888 && lake build
    cd lean/710 && lake build

The first two take about four minutes each on four cores, the third under a minute. On four cores the 888 build reached about 13 GB of memory and the 744 build about 7 GB, so use a computer with at least 16 GB. The last lines print the theorem and what it rests on: `propext`, `Classical.choice` and `Quot.sound`, Lean's own standard axioms. `Challenge.lean` has the statement alone, with `sorry` in place of a proof, for tools that compare the two. It is not part of the build.

## Run the searches again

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

## Credit

A joint effort between setz and Claude, an AI model made by Anthropic. The morphoscope is setz's idea. Claude wrote these programs following setz's method, ran the searches and wrote the Lean proofs, using Matt Van Horn's proof of R(6,6;4) ≥ 685 (doi:10.5281/zenodo.24918814). The write-up says more under "Credit and use of AI".
