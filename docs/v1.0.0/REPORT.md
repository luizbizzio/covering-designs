# Improved upper bounds for four triple covering numbers: C(56,13,3) ≤ 133, C(57,13,3) ≤ 137, C(69,15,3) ≤ 146, C(75,17,3) ≤ 142

Luiz Bizzio (Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926))

*This is the report of version 1.0.0, unchanged. Version 1.1.0 improves C(57,13,3) and C(75,17,3) further and adds three
further bounds; see `docs/v1.1.0/REPORT.md`.*

*Version 1.0.0, 2026-12-23. The four coverings are published on the Covering Repository under the author's name:
C(56,13,3) [https://coveringrepository.com/history.aspx?id=111597](https://coveringrepository.com/history.aspx?id=111597), C(57,13,3) [https://coveringrepository.com/history.aspx?id=111598](https://coveringrepository.com/history.aspx?id=111598), C(69,15,3) [https://coveringrepository.com/history.aspx?id=111779](https://coveringrepository.com/history.aspx?id=111779), C(75,17,3) [https://coveringrepository.com/history.aspx?id=111950](https://coveringrepository.com/history.aspx?id=111950).*

## Summary

A (v,k,t) covering design is a family of k-element subsets (blocks) of a v-set such that every
t-element subset lies in at least one block; C(v,k,t) is the least number of blocks. This report gives
explicit coverings for four triple covering problems (t = 3). Each covering has fewer blocks than the
best covering found in public sources on 2026-12-23.

| Parameters | New upper bound | Previous best (source) | Best lower bound known to us | Schönheim bound |
|---|---:|---:|---:|---:|
| C(56,13,3) | **133** | 136 (coveringrepository.com; F. Atzeni, 2025, local search) | 117 (LJCR) | 100 |
| C(57,13,3) | **137** | 142 (coveringrepository.com; F. Atzeni, 2025, local search) | 119 (LJCR) | 106 |
| C(69,15,3) | **146** | 148, implied by C(70,15,3) ≤ 148 (Korol, 2026-12-22); 149 listed directly on coveringrepository.com | 138 (Schönheim) | 138 |
| C(75,17,3) | **142** | 143 (coveringrepository.com) | 120 (LJCR) | 106 |

These are **upper bounds only**. None of them is shown to be optimal. The gaps to the best lower
bounds are 16, 18, 8 and 22 blocks. The lower bounds come from the La Jolla Covering Repository
(LJCR) v1.2.1 data and the Schönheim bound. The live repository may list stronger lower bounds that
we could not read.

## Constructions

Each covering is obtained in two steps.

**1. A seed from PG(3,5).** PG(3,5) has 156 points and 156 planes, and any three points lie in a
common plane. Give each point p a weight w(p) ∈ {0,1,2} with Σ w(p) = v. Then:

- replace each point by w(p) labels, so the labels are 1..v;
- turn every plane whose total weight is between 3 and k into a block: the labels on it, padded with
  arbitrary further labels up to k.

Every triple of labels lies on points spanning at most a plane, so the blocks form a (v,k,3) covering
with at most 156 blocks. The condition is that every plane has weight at most k.

The weights are chosen by simulated annealing (`reproduce/tools/pg_seeds.py`). It penalises planes of
weight above k and, optionally, rewards points of weight 2. Three seeds use 0/1 weights only, that is,
a v-point subset of PG(3,5) meeting every plane in at most k points. The C(75,17,3) seed has five
points of weight 2. All four seeds have 156 blocks and are included in `seeds/`.

| Seed | Points of weight 2 | Plane sizes (size: number of planes) |
|---|---:|---|
| (56,13) | 0 | 3:2, 7:12, 8:30, 11:6, 12:38, 13:68 |
| (57,13) | 0 | 3:2, 7:6, 8:36, 12:25, 13:87 |
| (69,15) | 0 | 5:6, 9:4, 10:18, 14:27, 15:101 |
| (75,17) | 5 | 5:1, 6:2, 7:4, 10:1, 11:6, 12:32, 15:4, 16:42, 17:64 |

**2. Weighted local search.** Starting from the seed, the program `covsearch` (`reproduce/src`)
repeats the same cycle:

- remove the block whose loss uncovers the fewest triples;
- move single points in and out of blocks until every triple is covered again.

This is weighted local search with tabu moves, in the style of W. van Staden's wls2. At each local minimum the
uncovered triples gain weight; all weights are halved when the largest reaches 8. Tabu tenure is 7. The search ran on one thread, with engine seed 1 and a
five-second limit. It reached the final size after 0.68 s, 0.41 s, 0.11 s and 0.24 s (56,061, 54,675,
1,646 and 7,805 moves). It removed 23, 19, 10 and 14 blocks from the seeds.

The final coverings still carry the trace of the geometry. Triples on a line of PG(3,5) lie in the six
planes through that line, so each covering has several hundred triples covered exactly six times
(622, 653, 1164 and 1758).

| Covering | Triples | Incidences | Point degrees | Triples by multiplicity (1, 2, 3, …) |
|---|---:|---:|---|---|
| C(56,13,3) ≤ 133 | 27,720 | 38,038 | 29–42 | 20772, 5560, 676, 64, 26, 622 |
| C(57,13,3) ≤ 137 | 29,260 | 39,182 | 29–44 | 22542, 5619, 384, 12, 33, 653, 17 |
| C(69,15,3) ≤ 146 | 52,394 | 66,430 | 30–35 | 43707, 6936, 544, 17, 8, 1164, 17, 1 |
| C(75,17,3) ≤ 142 | 67,525 | 96,560 | 30–43 | 49102, 14034, 2176, 254, 66, 1758, 116, 16, 2, 1 |

## What is and is not claimed

- **Claimed:** the four explicit coverings exist. With the novelty audit in `docs/v1.1.0/NOVELTY_AUDIT.md`, they
  improve the best publicly known upper bounds we could find on 2026-12-23.
- **Not claimed:** optimality of any of the four values.
- **Not claimed:** a new algorithm. Both ingredients are established:
  - the plane (hyperplane-section) construction in projective space;
  - weighted local search.

  Our contribution is applying them to these parameters. Choosing the point weights by annealing,
  with a reward for weight-2 points, is an adaptation we made, not a new method. V. Korol's dataset of
  2026-12-22 describes the same family of methods ("hyperplane sections of a point set in PG(d,q) …
  then local search"), developed independently.
- **Independent agreement:** the same pipeline also found C(70,15,3) ≤ 148, the value in Korol's
  dataset, and C(68,15,3) ≤ 145, one block more than Korol's 144. Neither is a new result and neither
  is included here.

## Verification

Each covering was checked by two programs that share no code:

- `verification/verify.py` does two exhaustive checks:
  - it enumerates the C(k,3) triples of each block and marks them in a table of all C(v,3) triples;
  - for each point it intersects block sets to confirm that every pair-with-point is covered.
- `verification/check_pairs.py` is written separately. For each pair {a,b} it takes the union, as
  integer bit masks, of the blocks that contain both points. The file is a covering exactly when every
  union is the full point set.

Both programs use exact integer arithmetic and only the Python standard library. Both reject a file
with one block removed and a file with an out-of-range point. The author reports that GPT-6.2 Sol
(OpenAI, through ChatGPT) verified all 15 original candidates, these four included, with two
exhaustive methods and without using the project's software. That check is not part of this package.
AI contributions are listed in `AI_DISCLOSURE.md`.

## Reproducibility

- `reproduce/reproduce.ps1` rebuilds everything from source:
  - the seed generator, with Python 3.13.17, numpy 2.4.2 and numba 0.64.0;
  - the search program, with MSVC 19.44 and CMake on Windows 11.

  It reruns both steps and compares the results with the published files byte for byte. On the
  original machine (Intel Core Ultra 9 285H, 32 GB RAM) all four seeds and all four coverings were
  reproduced exactly, in under a minute each.
- `reproduce/reproduce.sh` does the same with other compilers. Bit-identical results there are not
  guaranteed and have not been tested.

The coverings do not depend on reproduction: anyone can check them directly.

## References

1. D. M. Gordon, La Jolla Covering Repository, data v1.2.1 (2026), doi:10.5281/zenodo.24119701 (CC BY 4.0).
2. Covering Repository, https://coveringrepository.com (values before these results: consulted on 2026-12-23; see `docs/v1.1.0/NOVELTY_AUDIT.md`).
3. V. Korol, *New upper bounds for covering designs C(v,k,t) with t ≤ 8, and exact values for small cases*, Zenodo (2026-12-22), doi:10.5281/zenodo.25539694.
4. D. M. Gordon, G. Kuperberg, O. Patashnik, *New constructions for covering designs*, J. Combin. Des. 3 (1995) 269–284, arXiv:math/9502238.
5. J. Schönheim, *On coverings*, Pacific J. Math. 14 (1964) 1405–1411.
6. W. van Staden, wls2 weighted local search, https://github.com/WynandVStaden/covering-design-records.
7. D. Blackman, S. Vigna, *Scrambled linear pseudorandom number generators*, ACM Trans. Math. Softw. 47(4) (2021), article 36 (xoshiro256**).
