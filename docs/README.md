# Ramsey colorings found with a morphoscope: the page

One long page of static files. Open `index.html`, from a web server or straight from this folder. Nothing is downloaded from anywhere else and there is no build step. The tabs stay on screen and jump to the sections.

| Section | What it shows | Drawn from |
| --- | --- | --- |
| Records | Old and new record for both puzzles | `data/facts.js` |
| Puzzle | The rules: a small game with 5 or 6 points, then groups of four, clashes and the names of the numbers | `js/try.js` |
| Method | What a morphoscope is, blocks, what a run does, how to read the ring pictures | none |
| 744 points | The solve in three steps (symmetry breaking, partial melting, relaxation), then the result beside earlier colorings | `data/runs.js`, `data/lines.js` |
| 888 points | The solve in one step, then the result beside earlier colorings | `data/runs.js`, `data/lines.js` |
| Details | Names, dials, other limits, notes, sources, and the 710-point replay | `data/facts.js`, `data/runs.js` |

## Files

| File | What it is |
| --- | --- |
| `index.html`, `css/site.css`, `js/try.js`, `js/chart.js`, `js/run.js`, `js/app.js` | The page |
| `data/facts.js` | Sizes, bounds, dates, dials, sources, and the names and descriptions of the steps. The one file to change by hand when a number changes |
| `data/lines.js` | The color of every line of every chart beside the earlier colorings |
| `data/runs.js` | The recorded runs: steps 1 and 3 at 744 points, 888 points and 710 points. The keys `bloom` and `rush` are the names of these steps in the program |
| `fonts/` | The two fonts of "How a Morphoscope Works" |
| `THIRD-PARTY.md`, `licenses/` | What comes from other authors, and their licenses |

The game starts with every line red. The colorings of 5 and 6 points are kept apart, so switching between them loses nothing.

Only what can be pressed has an outline and a fill (`.btn`, `.seg`). Lists, readings and pictures are flat.

## How a run is drawn

A block is a set of groups of four that share a color because of the symmetry the search keeps. A tile is a smaller such set. Each is drawn bright from the change that gave it its final color, and dim before that, so the picture is put together in the order in which the run settled. Pressing Play at the end takes the finished picture apart first and then builds it.

The timeline has the whole run to scale on top. Below it are the three stretches that are shown: the first flips one by one, samples of the long middle, and the last flips one by one.

Forbidden sets are counted in full in both steps: every set of points whose groups all have one color. The search programs count kinds of such sets, called broken rules in step 1 and broken sets in step 3. On the page a forbidden set is called a clash.

The 744-point coloring is its own mirror image (x -> -x keeps every color), and the search kept it that way in step 3. A tile there is every group that the maps x -> sx + t, s any nonzero number, make from one group. The write-up calls a block a part and a tile a piece. It counts the halves of 31 blocks one by one: 155 parts, of which step 2 frees 62. Those are the 51 blocks on the page.

Not shown: the flips of the tries with halves in step 1, the calculation of step 2, and the flips between the samples.

## How a chart beside the earlier colorings is drawn

The points stand on a circle in an order in which turning the circle by one point is one of the coloring's own symmetries (for the colorings that have that symmetry). A line and the line straight across the circle from it are two sides of a rectangle. The rectangle's four corners are a group of four points, and its sides are drawn in that group's color. Past 300 points each line is a short mark at the place where it passes closest to the center. The rings in the run sections are the same picture.
