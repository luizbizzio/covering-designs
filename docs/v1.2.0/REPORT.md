# Fifteen upper bounds for triple covering numbers: C(38,11,3) ≤ 71, C(41,12,3) ≤ 71, C(45,13,3) ≤ 72, C(48,14,3) ≤ 71, C(50,14,3) ≤ 75, C(60,16,3) ≤ 80, C(65,15,3) ≤ 132, C(65,17,3) ≤ 82, C(71,16,3) ≤ 137, C(75,17,3) ≤ 137, C(77,17,3) ≤ 139, C(84,19,3) ≤ 140, C(86,22,3) ≤ 84, C(95,21,3) ≤ 143, C(96,21,3) ≤ 143

Luiz Bizzio (Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926))

*Version 1.2.0, 2026-12-27. It adds to versions 1.0.0 and 1.1.0, whose reports are [`docs/v1.0.0/REPORT.md`](../v1.0.0/REPORT.md) and [`docs/v1.1.0/REPORT.md`](../v1.1.0/REPORT.md). Their coverings, seeds, verifiers and verifier output are kept unchanged. The programs that repeat their searches are not in this version: they are in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce).*

## Summary

This version gives explicit (v,k,3) covering designs for fifteen parameter sets. Nine have one block fewer than the best covering of other authors that we found in public sources on 2026-12-26 and 2026-12-27. C(65,17,3), C(84,19,3), C(95,21,3) and C(96,21,3) have two blocks fewer, C(65,15,3) and C(71,16,3) five.

The author submitted all of them to the Covering Repository. On 2026-12-27 the author read there that all are listed as records under the author's name, with the same numbers of blocks. The dates of the entries are: (65,17) 2026-12-23; (86,22) 2026-12-24; (38,11), (41,12), (48,14) and (84,19) 2026-12-26; the other nine 2026-12-27.

| Parameters | New upper bound | Previous best, with a public source | Lower bound |
|---|---:|---|---:|
| C(38,11,3) | **71** | 72, numaro-tech and l4rp7 (GitHub) | 63 |
| C(41,12,3) | **71** | 72, H. Farahani, *covering-designs* 1.5.1 | 62 |
| C(45,13,3) | **72** | 73, in the La Jolla data since 2009 | 63 |
| C(48,14,3) | **71** | 72, F. Atzeni, 2025, in the La Jolla data | 62 |
| C(50,14,3) | **75** | 76, read by the author on the Covering Repository on 2026-12-27; 77, F. Atzeni, 2024, in the La Jolla data | 68 |
| C(60,16,3) | **80** | 81, read by the author on the Covering Repository on 2026-12-27; 83 in the La Jolla data | 75 |
| C(65,15,3) | **132** | 137, V. Korol, version 2.0 of their data; 138, numaro-tech (GitHub) | 117 |
| C(65,17,3) | **82** | 83, version 1.1.0; 84 by other authors, in the La Jolla data | 77 |
| C(71,16,3) | **137** | 142, V. Korol, versions 1.0 and 2.0 of their data; 143 on the Covering Repository | 120 |
| C(75,17,3) | **137** | 138, V. Korol, version 2.0 of their data; 145 in the La Jolla data | 120 |
| C(77,17,3) | **139** | 140, V. Korol, version 2.0 of their data | 127 |
| C(84,19,3) | **140** | 142, F. Atzeni, 2025, in the La Jolla data | 120 |
| C(86,22,3) | **84** | 85, in the La Jolla data | 83 |
| C(95,21,3) | **143** | 145, V. Korol, version 2.0 of their data; 146 on the Covering Repository | 127 |
| C(96,21,3) | **143** | 145, V. Korol, version 2.0 of their data; 148 on the Covering Repository | 128 |

The lower bounds of all fifteen are those of the La Jolla data, version 1.2.1, read from its list on 2026-12-27. Those of (60,16), (65,17) and (86,22) are equal to the Schönheim bound. **These are upper bounds only.** None is shown to be optimal. The gaps are 8, 9, 9, 9, 7, 5, 15, 5, 17, 17, 12, 20, 1, 16 and 15 blocks, in the order of the table. **C(86,22,3) is 83 or 84, and which one is open.**

**This version also corrects the status of older entries.** All five bounds of version 1.1.0 are now beaten. C(57,13,3) ≤ 136, C(58,13,3) ≤ 142 and C(76,17,3) ≤ 143 are beaten by other people. C(65,17,3) ≤ 83 is beaten by the author's 82. C(75,17,3) ≤ 141 is beaten by V. Korol's 138 and by the author's 137 of this version. For (76,17) the covering of (77,17) of this version gives 139 by taking away one point. That is no new bound: V. Korol also has 139. See [`docs/HISTORY.md`](../HISTORY.md) and [`docs/v1.2.0/NOVELTY_AUDIT.md`](NOVELTY_AUDIT.md), section 3.

## Construction by search

This is the way to ten of the fifteen coverings. The other five have their own sections below: (86,22) was built by hand, (45,13), (50,14) and (77,17) from planes alone, and (95,21) follows from (96,21).

**Step 1: starting covering.** This is the construction of the earlier versions.

1. Give each point of PG(3,q) a weight 0, 1 or 2, with total v, so that every plane has weight at most k.
2. Replace each point by as many labels as its weight.
3. Each plane becomes a block. Free places are filled at random.

Three points of the space always lie in a common plane, so every triple is covered. The new part is the choice of the weights: the generator fixes the number of points of weight 2 before it repairs the planes that are too heavy. It uses simulated annealing and a tabu repair.

**Step 2: weighted local search.** The program removes blocks one at a time and covers every triple again after each removal. It ran with 12 threads. In (38,11), (41,12) and (48,14) half of the threads used one rule for the weights of the triples (cap 8), half the other (no cap in practice). In all other searches every thread used the second rule.

| Covering | Space | Points of weight 2 | Blocks at the start | Start | Time to the covering |
|---|---|---:|---:|---|---:|
| C(38,11,3) ≤ 71 | PG(3,4) | 0 | 85 | `seeds/v1.2/38_11_m0_02.txt` | 9 s |
| C(41,12,3) ≤ 71 | PG(3,4) | 4 | 85 | `seeds/v1.2/41_12_m4_02.txt` | 185 s |
| C(48,14,3) ≤ 71 | PG(3,4) | 4 | 85 | `seeds/v1.2/48_14_m4_03.txt` | 76 s |
| C(60,16,3) ≤ 80 | PG(3,4) | 8 | 85 | `seeds/v1.2/60_16_m8_81_01.txt` | less than 1 s |
| C(65,15,3) ≤ 132 | PG(3,5) | 20 | 156 | `seeds/v1.2/65_15_m20_136_21.txt` | 182 s |
| C(65,17,3) ≤ 82 | PG(3,4) | see below | 85 | `seeds/v1.1/seed_65_17.txt` | see below |
| C(71,16,3) ≤ 137 | PG(3,5) | 16 | 156 | `seeds/v1.2/71_16_m16_139_G_394.txt` | 57 s |
| C(75,17,3) ≤ 137 | PG(3,5) | see below | 155 | `seeds/v1.2/75_17_minus_22_42.txt` | 6 s |
| C(84,19,3) ≤ 140 | PG(3,5) | 6 | 156 | `seeds/v1.2/84_19_m6_01.txt` | 300 s |
| C(96,21,3) ≤ 143 | PG(3,5) | 26 | 156 | `seeds/v1.2/96_21_m26_145_G_1230.txt` | 5 s |

- **The start for (75,17):** take the weighting of the (77,17) covering of this version, with 17 points of weight 2. Lower the weight of two points by one. This leaves 75 labels. Every plane with three or more labels is a block. These are 155 blocks. The weights are in [`docs/v1.2.0/PROVENANCE.json`](PROVENANCE.json).
- **C(65,17,3) ≤ 82** was found on 2026-12-23 from the start of the 83 of version 1.1.0, with an earlier build of the program. A run with a fixed number of steps, 521,993, gave the same bytes with three builds of that program. This was not tested with the source of version 1.1.0.
- **The times** are those of one laptop. For the searches of 2026-12-27 they come from the times of the written files.

## C(95,21,3) ≤ 143 follows from C(96,21,3) ≤ 143

Delete the point 96 from every block of the covering for (96,21). The other 95 points keep their triples covered. The blocks that had the point 96 get another point in its place. This is a known simple rule, and the 143 blocks of (95,21) are no separate search result.

**C(94,21,3) ≤ 143** follows in the same way with two points. It is only a tie: V. Korol also has 143. It is not claimed here, and the package has no file for it.

## C(86,22,3) ≤ 84, built by hand

**Weights.** Take PG(3,4), its subgeometry G = PG(3,2) and a point p of G. The seven lines of G through p contain 14 points outside of G.

| Points | Weight | Number |
|---|---:|---:|
| p and these 14 points | 2 | 15 |
| The other points of G | 0 | 14 |
| All remaining points | 1 | 56 |

Replace each point by as many symbols as its weight. This makes 30 + 56 = 86 symbols.

**Planes.** The eight planes of G that do not contain p have 14 symbols, all of them from points of weight 1. The other 77 planes have 22 symbols.

**Blocks.**

- The 77 planes with 22 symbols are blocks.
- One of the eight light planes, π, gets no block.
- Each of the other seven light planes meets π in two symbols and has 8 free places. They are filled with 8 of the other 12 symbols of π. This is done so that each of the 14 symbols of π is missing in exactly two of these seven blocks.

**Why every triple is covered.**

- The points of a triple lie in a plane. If they do not span π, they lie in a plane other than π, and its block contains the triple.
- If they span π, all three symbols are among the 14 symbols of π. Each of them is missing in two of the seven blocks, so at most 3 · 2 = 6 blocks miss one of them. At least one of the seven contains the triple. ∎

These are 77 + 7 = 84 blocks. The lower bound 83 is the Schönheim bound. **Nothing here says whether 83 blocks are possible.**

## C(45,13,3) ≤ 72, C(50,14,3) ≤ 75 and C(77,17,3) ≤ 139, built from planes alone

**Construction.** Steps 1 and 2 are those of "Construction by search". Then:

1. A plane with one or two labels needs no block.
2. Two light planes share one block if together they have at most k labels.
3. Free places are filled with any missing labels.

Three points of the space always lie in a common plane, and every plane with three or more labels is inside a block. So every triple is covered.

| | (45,13) | (50,14) | (77,17) |
|---|---|---|---|
| Space | PG(3,4), 85 planes | PG(3,4), 85 planes | PG(3,5), 156 planes |
| Points of weight 2 | 13 | 12 | 17 |
| Planes of each weight | 58 of 13, 14 of 9, 13 of 5 | 61 of 14, 14 of 10, 9 of 6, 1 of 2 | 121 of 17, 18 of 12, 16 of 7, 1 of 2 |
| Planes without a block | 0 | 1 | 1 |
| Pairs of planes in one block | 13 | 9 | 16 |
| **Blocks** | 85 − 13 = **72** | 85 − 1 − 9 = **75** | 156 − 1 − 16 = **139** |

The weights are in [`docs/v1.2.0/PROVENANCE.json`](PROVENANCE.json).

## Credits

**Credit for the search.** The local search follows the weighted local search of *wls2* by **W. van Staden** ([covering-design-records](https://github.com/WynandVStaden/covering-design-records), MIT licence): focus on the heaviest of four sampled uncovered sets with noise, a tabu tenure of 7 to 10 steps on the removed point, and unit weight increments on uncovered sets. Our implementation differs in how it chooses the block to remove, in the cap for the weights, and in an optional rule that raises weights only at local minima. No code of wls2 is used. This credit also applies to the search program of versions 1.0.0 and 1.1.0.

**No new algorithm is claimed.** Plane constructions, weights in local search and tabu moves are known methods. The references of [`docs/v1.0.0/REPORT.md`](../v1.0.0/REPORT.md) apply.

**Many points of weight 2.** That they give much better starting coverings is an idea that we took from **V. Korol**, version 2.0 of their data, [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452). It is used for (45,13), (50,14), (60,16), (65,15), (71,16), (75,17), (77,17), (96,21) and so also (95,21). V. Korol also had the best earlier values for (65,15), (71,16), (75,17), (77,17), (95,21) and (96,21). We used none of V. Korol's weightings or coverings. A set of weights of this kind is the same as a linear code of dimension 4, which is well known. No new method is claimed.

## What can be checked, and what cannot be repeated

- **Every covering can be checked** with the two programs in `verification/`. They share no code. Each tests every triple.
- **The starting coverings are included** and can be checked in the same way.
- **The searches of this version cannot be repeated from this package.** The coverings were found with CovSearch 0.1.0, a later version of the program of versions 1.0.0 and 1.1.0, and (65,17) with an earlier build. The program stays private, by decision of the author. With several threads that end each other, a second run need not give the same covering, and we did not test it. The programs that rebuild the coverings of versions 1.0.0 and 1.1.0, not these, are in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce) and on Zenodo.
- **The coverings for (86,22), (45,13), (50,14) and (77,17) need no search.** They can be built again from the sections above. The one for (95,21) can be made from the file for (96,21).

The coverings do not depend on trust in the program that found them.
