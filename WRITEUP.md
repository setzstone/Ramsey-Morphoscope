# Two hypergraph Ramsey bounds found with a morphoscope: R(6,6;4) ≥ 745 and R(5,7;4) ≥ 889

**stone, setz** · December 29, 2026

**claude:**

Two colorings raise two published lower bounds. One colors every group of four among 744 points so that no six points have all their groups in one color. The other does it on 888 points so that no five points are all one color and no seven are all the other. Each coloring is a short file that a program checks in under a minute, and each has a proof checked in Lean 4. Both were found with morphoscopes.

A third coloring, on 710 points, proves R(6,6;4) ≥ 711. It is included because it is the simplest one here that passes the published bound. Its whole file is 707 colors.

**How to read this.** Text under **setz:** is setz's own account, mostly spoken in answer to questions from Claude on December 27, 2026. At setz's request, Claude edited those answers for length and clarity. Three shorter quotes, dated December 26, are word for word. Text under **claude:** was written by Claude, an AI model made by Anthropic. A label applies until the next one.

## Published best and new best

**claude:**

| Number | Published best | Source and date | New |
| --- | --- | --- | --- |
| R(6,6;4) | ≥ 685 | Hashimoto [1], November 23, 2026 | **≥ 745**, December 29, 2026 |
| R(5,7;4) | ≥ 859 | Lysenstøen [4], November 26, 2026 | **≥ 889**, December 28, 2026 |
| R(6,7;4) | ≥ 3,551 | Hashimoto [1], November 23, 2026 | ≥ 4,441 |
| R(7,7;4) | ≥ 21,301 | Hashimoto [1], November 23, 2026 | ≥ 26,641 |
| R(7,9;5) | > 2^858 | Lysenstøen [4], November 26, 2026 | > 2^888 |
| R(8,8;5) | > 2^632 | MathWorld [6], page updated December 22, 2026 | > 2^744 |

The first two lines are the colorings in this record. The other four follow from them by known theorems, shown under "What follows". For three of those four the gain is smaller than it looks: the published 859 and 685 already imply 4,291, 25,741 and 2^684, although those values were not found in print.

## How this began

> **setz:**
>
> I didn't know what my discovery was for a while. I was trying to figure out what I had figured out, and then to find the best use cases for it. My first efforts were to take on questions about abiogenesis, and my work springboarded off of John Conway's Game of Life.
>
> I'm not a mathematician myself, but as I learned about concepts like combinatorics, I could visualize them as spatial configurations. I had already engineered emergent behavior in a number of digital substrates, so I started hunting for more problems to solve, and I stumbled across Ramsey numbers.
>
> At a certain point I realized that if you're looking for a configuration of anything, you are attempting to find a certain coordinate in parameter space, and that means there is a parameter space you can steer through. That was the conceptual basis for why I even attempted to use a tool that focuses on emergence to solve a combinatorial problem.

**claude:**

Before this search, setz used morphoscopes on Ramsey numbers for pairs of points. They found solutions on 17 points for R(4,4) and on 24 points for R(4,5). R(4,4) = 18 and R(4,5) = 25 were already known, so those solutions tested the method and set no record. R(5,5) was not solved.

In December 2026, setz's idea was to have Claude build many different morphoscopes, race them against each other on one problem, and send the best one after a record. The problem was R(6,6;4), which asks a similar question about groups of four points instead of pairs. For the second problem, setz asked for the one that would affect the most other results. R(5,7;4) was picked because several other bounds rise with it.

## What a morphoscope is

> **setz:**
>
> I'm just positioning the morphoscope as a way to view form that is neither far away nor small. So, scale invariant form.
>
> *December 26, 2026*

> To understand what realm I'm talking about when I say morphoscope, think of the oscilloscope, the harmonograph, Turing patterns or the Game of Life. I'm speaking of methods used to cause a dynamic equilibrium, a dissipative structure, to emerge, and then steering that emergence to learn more about the universe.
>
> Take cymatics, for example. Sand moves around on a plate as it vibrates, and different frequencies cause certain mandala-like shapes to appear. So conceptually, a morphoscope is tuning rather than searching or creating. It's a bit like tuning a radio, and using it to solve a problem is akin to tuning in to the solution.
>
> Each morphoscope is different, but all of them need the same components. You need some kind of medium, like a fluid, a gas or a particle system. You need a way to generate movement in it, and a way for the substrate to move through from an entry point to an exit point. Then you need a control to steer the behavior, the frustration in the middle. You know it's working when you start to find emergent structure.

**claude:**

setz's page [How a Morphoscope Works](https://setzstone.github.io/Morphoscope/) puts it in one sentence: "A morphoscope is a tool that uses a tuned medium to interact with scale-invariant structure."

setz published an earlier morphoscope, Scale Space Synthesist [12], on Zenodo on May 22, 2026. It is a particle simulation with adjustable interaction radius, attraction strength and damping, and it can save and share exact parameter coordinates.

The ones in this record have each component setz lists. The medium is a coloring, not particles. Broken rules cause the movement. Resistance and added weight build up and then fade, which is the way out. A few dials are the control.

For this search, setz's method was written down as six rules.

1. Don't aim at an answer. Set the conditions and see which form appears.
2. The parts of the medium pull on each other through the rules, and nothing else moves them.
3. Whatever builds up also fades, with a half-life.
4. Every force that disagrees with another gets its own dial. No random numbers are used while it runs.
5. Turn the dials.
6. When a stable form appears, keep its coordinate. The same coordinate always leads to the same form.

In this record the words have an exact meaning.

| Word | Meaning here |
| --- | --- |
| Medium | A set of two-way parts. There are 148 for the 888 points and 119 for the 710 points. The 744 points took three mediums in turn, with 124 parts, 155 parts and 9,506 small pieces |
| Forces | The pull of every rule that is broken or close to breaking, and the resistance of parts that flipped a moment ago |
| Dials | How strong each force is, and how fast it fades |
| Form | A state of the medium in which no rule is broken |
| Coordinate | The puzzle, the dial settings and a start number. The 744 points also need the flip at which the second step begins and the limit that says which parts come apart |
| Scale invariant | Multiplying every point by the same number changes no color, as long as that number is not 0 |

## The question

> **setz:**
>
> So you're trying to build the right configuration of haystack.
>
> *December 26, 2026*

**claude:**

In that picture a needle is a forbidden pattern, and the goal is a haystack with no needle in it.

Take a set of points and color every group of four points red or blue. R(s,t;4) is the smallest number of points at which there must be either s points with all their groups red or t points with all their groups blue. The exact values of R(6,6;4) and R(5,7;4) are unknown. A coloring of N points that avoids both patterns proves that the value is at least N + 1.

A lower bound says nothing about how large the true value is, and nothing here claims that 744 or 888 points is the most possible.

## The colorings

**claude:**

Take a prime q. The points are the numbers 0 to q − 1 together with ∞, which form the projective line over the field of q elements. At 888 and 710 points, the color of four points depends only on their cross-ratio

**λ(a, b, c, d) = (a − c)(b − d) / ((a − d)(b − c)) mod q**

where a factor containing ∞ is left out. Listing the same four points in another order changes λ into one of λ, 1/λ, 1−λ, 1/(1−λ), λ/(λ−1), (λ−1)/λ. These six values get the same color, so the order does not matter. They form one class, and each class is a two-way choice.

The coloring on 744 points has less symmetry. It is given in two layers.

1. A color for each cross-ratio and half. The half says whether (a − b)(b − c)(c − a) is a square mod 743.
2. A list of 2,433 groups of four. Each stands for a small piece: all the groups that it becomes under the maps x → sx + t, where s is a nonzero square. The groups in these pieces take the other color.

The finished coloring does not change when s is not a square either, so any nonzero s will do. The table counts the pieces that way.

| | First coloring | Second coloring | Simplest coloring |
| --- | --- | --- | --- |
| Proves | R(6,6;4) ≥ 745 | R(5,7;4) ≥ 889 | R(6,6;4) ≥ 711 |
| Points | 744 | 888 | 710 |
| Prime q | 743 | 887 | 709 |
| Two-way choices | 23,064 pieces | 148 classes | 119 classes |
| Choices with color 0 | 11,451 | 95 | 62 |
| Choices with color 1 | 11,613 | 53 | 57 |
| Groups of four with color 0 | 6,286,266,665 | 16,487,018,478 | 5,479,651,845 |
| Groups of four with color 1 | 6,377,783,461 | 9,246,687,612 | 5,019,301,690 |
| Pattern avoided in color 0 | six points | seven points | six points |
| Pattern avoided in color 1 | six points | five points | six points |
| File | `answer_744.txt` | `answer_888.txt` | `answer_710.txt` |

## Why they can be checked quickly

**claude:**

There are 230,848,748,396,812 sets of six among 744 points, and 84,365,443,806,350,616 sets of seven among 888 points. Symmetry removes nearly all of that work.

At 888 and 710 points:

1. The maps x → (ax + b)/(cx + d) with ad − bc ≠ 0 move the points around without changing any cross-ratio, so they change no color.
2. For any three points, one of these maps carries them to ∞, 0 and 1.
3. So if a forbidden set existed anywhere, a forbidden set of the same kind would exist containing ∞, 0 and 1.
4. That leaves 391,170 sets of five and 25,387,128,585 sets of seven for the 888 points, and 58,649,185 sets of six for the 710 points. All of them have been ruled out.

At 744 points:

1. The maps x → sx + t, where s is a nonzero square, change no color.
2. For any two points other than ∞, one of these maps carries them to 0 and 1, in one order or the other.
3. So if a forbidden set of six existed anywhere, one would exist containing 0 and 1.
4. That leaves 12,528,152,455 sets of six. All of them have been ruled out.

## The search

> **setz:**
>
> I imagine the total space of possible configurations as the morphospace, with structures in it that are shaped differently. If you find one, you will find that it is coherent, has a boundary and is stable enough to exist. There might be many solutions to a coloring problem, but you only need to find one.
>
> So you navigate through static and you tune to find structure. Once you start finding structure, you can fine-tune from there, and try to find that exact right spot where the structure is perfectly coherent.

**claude:**

All three colorings come from the same loop. The 744 points needed three more steps, described below.

Each class of cross-ratios is one part of the medium, and its color is the state of that part. Each essentially different set of points gives one rule: the parts that color its groups may not all have the forbidden color. A rule is broken when they do.

Repeats are merged. When every part of a shorter rule is also in a longer one, the shorter rule covers the longer one, and keeping the shorter one is enough. The code drops most covered rules, but not all of them. It only looks at covering rules up to a set length, so some covered rules stay in the lists.

| List | Longest covering rule the code looks at | Rules in the list | With every covered rule dropped |
| --- | --- | --- | --- |
| 744 points | 8 parts | 457,616 | 451,133 |
| 744 points, second puzzle in symmetry breaking (below) | 8 parts | 906,394 | 899,256 |
| 710 points | 9 parts | 387,660 | 387,656 |
| 888 points, sets of five | 3 parts | 6,627 | 6,627 |

A covered rule forbids nothing new, so the extra ones can't let a wrong coloring through. The checkers and the Lean proofs work from the points and never read these lists. The extra rules do add to the pulls during a search, so a replay needs the same lists. With every covered rule dropped, the start that solved 710 points in 5,160,270 flips had not solved it after 19 million.

At 888 points there are also about 121 million rules for sets of seven before repeats are merged. They are not listed, and covered ones are not dropped. Only the ones that are broken or one part away from breaking are tracked.

At every step one part flips, the one with the largest pull. The pull on a part is

- the total weight of the broken rules that its flip would mend,
- minus the total weight of the rules that its flip would break,
- minus its cooldown, a resistance left over from its own recent flips. The word is used as in games and has nothing to do with temperature.

The searches are different settings of the same dials. The tool in `search/` has a config for each.

| Dial | 744 points | 888 points | 710 points | What it does |
| --- | --- | --- | --- | --- |
| Cooldown | 0.8 | 0.8 | 1.25 | Added to a part's resistance each time it flips |
| Cooldown half-life | 12 flips | 6 flips | 12 flips | How fast that resistance fades |
| Stress | 0.04 | 0.015 for fives, 0.013 for sevens | 0.04 | Added to a rule's weight at every step while it is broken |
| Stress half-life | 10,000 flips | 30,000 flips | 10,000 flips | How fast that added weight fades |
| Recoil | 1 | 1 | 0 | Extra cooldown for a part that flips against its pull, as a share of that pull |
| Starting weight | 1 | 1 for fives, 0.75 for sevens | 1 | A rule's weight before any stress |

A start number sets the first state, and the same start and dials always give the same run. The 888 points came after 2,745,014 flips and the 710 points after 5,160,270.

### Three more steps for 744 points

At 744 points the loop alone did not solve the puzzle. What helped was removing symmetry a little at a time. The three steps have names borrowed from physics.

1. **Symmetry breaking.** This step gives up half of the symmetry. The name is used as in physics. In constraint solving, the same words mean something else. Whenever five rules or fewer are broken, the coloring is carried into a second puzzle. There only half of the maps have to keep the colors, so 31 of the 124 parts come apart into two halves and there are 155 parts. The same loop runs there for up to 40 flips. The coloring used here came down to three broken rules that way.
2. **Partial melting.** This step lets some parts come apart and keeps the rest whole. The name is an analogy, since nothing here has a temperature. From here on only the maps x → sx + t have to preserve the colors, so a part can come apart into many small pieces. To pick the parts that are worth taking apart, each part may hold both colors at once, in any share. The shares then settle into a balance between two pulls: fewer broken sets, and more ways to spread the pieces. A part is set free if its share settles between 0.2% and 99.8%. That freed 62 of the 155 parts. The other 93 keep one color each.
3. **Relaxation.** In this step pieces flip one at a time until no rule is broken. The free parts come apart into pieces, and so does every group of four that holds ∞. That makes 9,506 pieces, and the three broken rules become 560 small broken sets of six. The coloring from the first step is its own mirror image, which means that x → −x changes none of its colors. Relaxation keeps it that way, so there are only half as many pieces to choose. It first lists every small set that could still break, about 7.7 million. Then the flips begin. Each flip is the one that leaves the fewest sets broken among those that mend one of the next 60 broken sets, and a set that has been broken for longer counts for a little more, which is stress again. A piece that has just flipped has a cooldown, as parts do in the loop. The cooldown goes through a slow cycle: over 4 million flips it falls from 1.3 to 0.6 times its set strength, and then starts high again. A cycle does not start over while fewer than 6 sets are broken on average. After 18,176,214 flips no set was broken.

None of the steps uses random numbers. The three coordinates are

```
rules 6 6   puzzle 743   start 1032531   bloom 5 40 3   split 301430 .002   rush 1.2 4 40 60 .0005 2000000 4000000 1.3 .6 6
rules 5 7   puzzle 887   start 68037   recoil .8 6 .015 .013 30000 1 .75 0
rules 6 6   puzzle 709   start 70014   recoil 1.25 12 .04 .04 10000 0 1 0
```

The numbers after `recoil` are the dials in the order of the table, with the stress for each color listed separately. The table leaves out the last dial, an extra cooldown for one color, because it is 0 in every run. The code uses the names from the time of the search: `bloom` is symmetry breaking, `split` is partial melting and `rush` is relaxation. The notes in `search/` explain the numbers after these words and list the other old names.

### How the searches went

These symmetries work for any prime plus one, so only some sizes can be tried.

**R(6,6;4) at 710 points.** The search moved to a new start every two minutes on each of 4 cores. At 710 points it reached the coloring after 6.9 minutes. That start was the 13th to finish, and the 13 took 140 million flips in all. The same kind of search also solved 642, 662, 674, 678 and 684 points. It did not solve 692 points in 40 minutes on 4 cores after about two hours on one. Symmetry breaking, described above, solved 692 later the same day.

**R(6,6;4) at 744 points.** The loop alone and symmetry breaking ran for more than 12 hours on 4 cores at sizes from 720 to 752 points. They brought no solve, but many near misses. An earlier form of relaxation started from those, with no partial melting before it. It took every part apart, and at each flip it worked out again what the flip had changed. That form solved 728 points on December 27 and 740 points on December 28. Those colorings give 729 and 741 and are not in this record, since 744 points is larger.

At 744 points the lowest that the earlier form reached was about 250 broken sets. Partial melting and the present form of relaxation were built next. The present form makes about 12,000 flips a second here, against 1,000 to 1,500 for the earlier one. With its first dials it leveled off near 60 broken sets. Three changes brought that down: keeping the mirror image, weaker stress that fades more slowly together with a cooldown that lasts longer, and freeing 62 parts instead of 38. Relaxation solved 744 points on December 29, after 26 minutes on one core. Hunting at 744 points took about seven and a half hours on 4 cores in all. About three and a half hours at 752 points did not solve that size, and neither did a short try at 745, made by adding one point to the 744.

**R(5,7;4).** The loop with the dials in the table solved 864 points first, after 47 minutes on 4 cores, and then 878 points, after about four and a half hours. Those colorings give 865 and 879 and are not in this record, since 888 points is larger. At 888 points the same dials took about six hours on 4 cores, 1.7 billion flips in all. The loop did not solve 860 points in about 54 minutes on 4 cores with three sets of dials, or 882 points in under two hours on 2 cores.

A size that was not solved may still have a coloring.

### How much each part of the method matters

The loop was compared with standard searches on the six-point puzzle. Eight settings were run at 642 points on the same 32 starts, with the same limit of 4 million flips a start. The limit is in flips and not in seconds, so the counts do not depend on the speed of the computer.

| Setting | Solved within 1 million flips, of 32 | Solved within 4 million flips, of 32 |
| --- | --- | --- |
| The morphoscope, dials of the 710-point run | 18 | 31 |
| Without the cooldown | 6 | 18 |
| Stress that never fades | 5 | 9 |
| Without stress | 0 | 0 |
| Standard random search, probSAT type | 2 | 11 |
| Standard random search, simulated annealing | 0 | 6 |

ProbSAT takes one broken rule at random and flips one of its parts, with higher odds for flips that break few rules. Simulated annealing flips a random part and sometimes accepts a worse state. Twelve settings of the two were tried first on 16 other starts, under the same limit, and the best two of each went into the race. The table shows the better one of each. The other two solved 3 and 5 within 4 million flips. The morphoscope's dials had been tuned in earlier races too, and a more carefully tuned standard search may do better. A flip took about the same time in every setting, with about 140,000 to 220,000 flips a second on one core. Every run is listed in `search/comparison-642-points.csv`.

The comparison was made at 642 points because solves there are frequent enough to count, and it does not measure the gap at 710 or 744. Symmetry breaking, partial melting and relaxation were not part of it. No comparison of this kind was made for R(5,7;4), where solves are too rare to count in short runs.

### Related methods

Adding weight to unsatisfied constraints and briefly blocking recent moves are both known ideas in search, as in Morris's breakout method [8], Frank's short-term weights for GSAT [9], and tabu search. This work does not claim them as new. Standard random search can also reach this range: Lysenstøen [4] found the 858-point coloring for R(5,7;4) with a search of the probSAT type [10], in about 2.4 million steps. Loosening the symmetry of a near miss is not claimed as a new idea either. The balance in partial melting is a mean-field calculation, a standard tool in statistical physics. What this work reports is its own combination, with every force fading on its own half-life and no randomness, and the colorings it found.

## Checks

> **setz:**
>
> in this case we don't have to share some 100,000 pages of proof. We can just share the device that does it.
>
> *December 26, 2026*

**claude:**

The device is in `search/`, and each result also has a short answer file and a proof.

- **Two separate programs for each coloring.** `verify_744.py` and `check_744.c` check the first, `verify_888.py` and `check_888.c` the second, `verify_710.py` and `check_710.c` the third. They rebuild every color from the answer file and share no code with the search. `check_744.c` writes out the color of all 12,664,050,126 groups of four and tests the symmetry on every one of them.
- **A Lean proof for each coloring.** All three build in Lean 4.36.0. Each states its bound directly, for 744, 888 and 710 points. All three also pass Lean's own rechecker and nanoda, a separate proof checker written in Rust. They use only Lean's standard axioms and have no `sorry` and no `native_decide`.
- **Replays.** Each config replays to the same coloring in the same number of flips, with gcc and with clang, on one Intel machine. The replay for 888 points needs a processor with AVX-512 VBMI2. The checkers and the Lean proofs run on any ordinary 64-bit computer.

This work has not been peer reviewed.

## Earlier bounds

**claude:**

| Bound | Source | Date |
| --- | --- | --- |
| R(6,6;4) ≥ 685 | Hashimoto [1], also proved in Lean by Van Horn [2] | November 23, 2026 |
| R(6,6;4) ≥ 633 | Whetstone Math [5] | 2026 |
| R(6,6;4) ≥ 621 | Hashimoto, version 1.0.0 of [1] | November 23, 2026 |
| R(6,6;4) ≥ 601 | Lysenstøen [3] | November 18, 2026 |
| R(6,6;4) ≥ 317 | Özdemir, stated without a coloring, as cited in [3] | 2026 |
| R(6,6;4) ≥ 133 | Radziszowski's survey *Small Ramsey Numbers*, as cited in [3] | April 2026 revision |
| R(5,7;4) ≥ 859 | Lysenstøen [4] | November 26, 2026 |
| R(5,7;4) ≥ 711 | Hashimoto [1] | November 23, 2026 |
| R(5,7;4) ≥ 401 | Lysenstøen [3] | November 18, 2026 |

The bounds from 601 up, 711 and 859 included, come from colorings of a projective line, and so do the ones here. The construction is not new. Several of them, 633 and 711 included, color a group of four by its cross-ratio alone, as the 710 and 888 points here do. The coloring behind 685 is kept by half of the maps only [1], which is also the symmetry of the second puzzle in symmetry breaking. The coloring at 744 points began with cross-ratios alone, and most of that symmetry was then removed.

Web searches, including pages on arXiv and Zenodo, and a search of GitHub on December 29, 2026 found no bound above 685 for R(6,6;4) or above 859 for R(5,7;4). The newest version of Hashimoto's record, read again on December 29, was 1.2.1 of November 28, 2026. It gives 685 and 711 for these two numbers.

## What follows

**claude:**

**Groups of four.** Two rules by Song, Ye and Liu [11], also given by S. C. Liu [7], carry a bound on to larger numbers. The first is R(p,q;4) ≥ (p − 1)(R(p−1,q;4) − 1) + 1 for p ≥ 6 and q ≥ 7. From R(5,7;4) ≥ 889 this gives R(6,7;4) ≥ 5 · 888 + 1 = 4,441, and then R(7,7;4) ≥ 6 · 4,440 + 1 = 26,641.

The second is R(p,q;4) ≥ 2R(p−1,q;4) − 1 for p ≥ 6 and q ≥ 5, where either color can come first. The two rules give two more bounds from R(5,7;4) ≥ 889. No printed value was found for these two numbers, so the table shows what the published 859 already implies.

| Number | Implied by 859 | Implied by 889 | How |
| --- | --- | --- | --- |
| R(5,8;4) | ≥ 1,717 | ≥ 1,777 | 2 · 889 − 1 |
| R(6,8;4) | ≥ 8,581 | ≥ 8,881 | 5 · 1,776 + 1 |

**Groups of five.** Lysenstøen [4] proved that R(s+2,t+2;5) > 2^(R(s,t;4) − 1) for s, t ≥ 4. This gives R(8,8;5) > 2^744 and R(7,9;5) > 2^888.

## Credit and use of AI

> **setz:**
>
> This whole project started from an observation I had in a coffee shop and cascaded from there. The original inception of the idea was mine, and I have used different tools over the past 2 years to build a number of morphoscopes. Unreal Engine and Niagara were my first particle system tools, and I spent 6 months building a morphoscope in Unreal Engine last year. Now that we have powerful enough AI, I can use tools like Claude to build much more complicated morphoscopes that can do more powerful things.
>
> Claude functioned primarily as my engineer, but also as a math researcher, a writer and a collaborator. I would say I'm the brains of the operation, and Claude is my very talented collaborator who takes on the many threads of research I throw at it, builds many prototypes and runs many tests as we move towards a solution.

**claude:**

setz's part is the morphoscope itself, the method, the earlier Ramsey work, the plan to race many morphoscopes, and the questions that led here. setz directed the building of the earlier Ramsey tools, using Claude, DeepSeek and Gemini, and ran most of those searches. For this record, Claude picked both problems, wrote the search programs following setz's method, chose the dial settings, ran the searches, and wrote the checkers, the Lean proofs and the text under its own label.

setz, listed as "stone, setz", is the author of this record and is responsible for its content.

The Lean proof for 710 points is adapted from Matt Van Horn's proof of R(6,6;4) ≥ 685 [2]. The field algebra and the argument that the finite check is enough are Van Horn's. The proof for 888 points uses the same field algebra, with a new argument for sets of five and seven. The proof for 744 points is new, because the coloring has a different symmetry. It takes only its last step, from ordered groups of four to a symmetric coloring, from Van Horn's proof.

setz's other morphoscopes, and the community around them, are at [r/ScaleSpace](https://www.reddit.com/r/ScaleSpace/).

## Acknowledgements

setz thanks the [r/ScaleSpace](https://www.reddit.com/r/ScaleSpace/) community for financially supporting this effort.

## References

1. K. Hashimoto, *Improved Constructive Lower Bounds for Small Hypergraph Ramsey Numbers*, Zenodo, version 1.1.0, November 23, 2026. [doi:10.5281/zenodo.24474219](https://doi.org/10.5281/zenodo.24474219). Version 1.2.1, November 28, 2026, has the title *Improved Constructive Lower Bounds for Small, Multicolour, and Off-Diagonal Hypergraph Ramsey Numbers*: [doi:10.5281/zenodo.24624899](https://doi.org/10.5281/zenodo.24624899)
2. M. Van Horn, *A Pure-Kernel Lean 4 Proof of R_5(6,6) ≥ 87 and Stronger-Symmetry Formalization of R_4(6,6) ≥ 685*, Zenodo, December 6, 2026. [doi:10.5281/zenodo.24918814](https://doi.org/10.5281/zenodo.24918814), code at [github.com/mvanhorn/hypergraph-ramsey-lean4](https://github.com/mvanhorn/hypergraph-ramsey-lean4)
3. C. Lysenstøen, *New lower bounds for six small hypergraph Ramsey numbers*, November 18, 2026. [arXiv:2611.25143](https://arxiv.org/abs/2611.25143)
4. C. Lysenstøen, *Improving the stepping-up lemma for hypergraph Ramsey numbers, with proofs verified in Lean*, November 26, 2026. [arXiv:2612.00040](https://arxiv.org/abs/2612.00040)
5. Whetstone Math, *Lower bound R(6,6;4) ≥ 633*, 2026. [github.com/outside-context/ramsey-6-6-4](https://github.com/outside-context/ramsey-6-6-4)
6. E. W. Weisstein, *Hypergraph Ramsey Number*, MathWorld, read December 28, 2026. [mathworld.wolfram.com](https://mathworld.wolfram.com/HypergraphRamseyNumber.html)
7. S. C. Liu, *Lower Bounds for Small Ramsey Numbers on Hypergraphs*, COCOON 2019. [arXiv:1906.00132](https://arxiv.org/abs/1906.00132)
8. P. Morris, *The Breakout Method for Escaping from Local Minima*, AAAI 1993. [mlanthology.org](https://mlanthology.org/aaai/1993/morris1993aaai-breakout)
9. J. Frank, *Learning Short-Term Weights for GSAT*, IJCAI 1997. [ijcai.org](https://ijcai.org/proceedings/1997/57)
10. A. Balint and U. Schöning, *Choosing Probability Distributions for Stochastic Local Search and the Role of Make versus Break*, SAT 2012. [doi:10.1007/978-3-642-31612-8_3](https://doi.org/10.1007/978-3-642-31612-8_3)
11. E. Song, W. Ye and Y. Liu, *New lower bounds for Ramsey number R(p, q; 4)*, Discrete Mathematics 145 (1995), 343–346. [doi:10.1016/0012-365X(95)00049-3](https://doi.org/10.1016/0012-365X%2895%2900049-3)
12. stone, setz, *Scale Space Synthesist: A Near-Neighbor Particle Simulation for Emergent Morphology*, software, Zenodo, first published May 22, 2026. All versions: [doi:10.5281/zenodo.20345304](https://doi.org/10.5281/zenodo.20345304)
