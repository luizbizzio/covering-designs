# Five further upper bounds for triple covering numbers: C(57,13,3) ≤ 136, C(58,13,3) ≤ 142, C(65,17,3) ≤ 83, C(75,17,3) ≤ 141, C(76,17,3) ≤ 143

Luiz Bizzio (Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926))

*Version 1.1.0, 2026-12-23. It adds to version 1.0.0, whose report is
[`docs/v1.0.0/REPORT.md`](../v1.0.0/REPORT.md). The coverings, seeds, verifier output and code of version 1.0.0 are kept unchanged. The five coverings were published on the
Covering Repository on 2026-12-23 (entries in `submission/covering_repository/SUBMISSION.md`).*

## Summary

This version gives explicit (v,k,3) covering designs for five parameter sets. Each has one block fewer than
the best covering we found in public sources on 2026-12-23. Two of them improve our own bounds of
version 1.0.0.

| Parameters | New upper bound | Previous best (source) | Covering Repository, upper / lower (2026-12-23) |
|---|---:|---|---:|
| C(57,13,3) | **136** | 137 (this package, v1.0.0) | 137 / 119 |
| C(58,13,3) | **142** | 143 (V. Korol, Zenodo, 2026-12-22) | 146 / 130 |
| C(65,17,3) | **83** | 84 (LJCR, per the Covering Repository history) | 84 / 77 |
| C(75,17,3) | **141** | 142 (this package, v1.0.0) | 142 / 120 |
| C(76,17,3) | **143** | 144 (Covering Repository; F. Atzeni) | 144 / 126 |

- **Upper bounds only.** None of the five is shown to be optimal. The gaps to the listed lower bounds are
  17, 12, 6, 21 and 17 blocks.
- **Where the values come from:**
  - the Covering Repository values were read on the live site by the author on 2026-12-23;
  - every other source is listed in [`docs/v1.1.0/NOVELTY_AUDIT.md`](NOVELTY_AUDIT.md).
- **C(58,13,3):** Korol's 143 is taken from the `records.csv` of his record. His file was not verified here.

## Constructions

Every step is deterministic. Each search is stopped by a step count, and every random choice comes from a
fixed integer key. The commands, keys and hashes of each step are in [`docs/v1.1.0/PROVENANCE.json`](PROVENANCE.json).

### Weighted plane seeds: C(57,13,3), C(58,13,3), C(65,17,3)

The seed is the same construction as in version 1.0.0 (`docs/v1.0.0/REPORT.md`, step 1):

1. Give each point p of PG(3,q) a weight w(p) ∈ {0,1,2} with Σ w(p) = v, so that every plane has weight at
   most k.
2. Replace each point by w(p) labels.
3. Every plane of weight at least 3 becomes a block, padded with random labels up to k.

This version changes two things:

- **Weight search.** The weights come from the same annealer (`reproduce/tools/pg_seeds.py`). If a plane is
  still too heavy after annealing, a tabu search moves single weight units between points until no plane
  exceeds k.
- **Projective space.** C(65,17,3) is built in PG(3,4), which has 85 points and 85 planes, instead of
  PG(3,5).

| Seed | Space | Points of weight 2 | Plane weights (weight: number of planes) | Blocks |
|---|---|---:|---|---:|
| (57,13) | PG(3,5) | 2 | 2:1, 3:3, 7:4, 8:34, 12:26, 13:88 | 155 |
| (58,13) | PG(3,5) | 1 | 3:3, 8:40, 13:113 | 156 |
| (65,17) | PG(3,4) | 2 | 9:2, 13:16, 17:67 | 85 |

### Point deletion: C(76,17,3) and C(75,17,3)

Take a (v,k,3) covering and delete a point x. In each block through x, put a point not already in that
block in place of x. Then relabel the points 1..v−1. The result is a (v−1,k,3) covering with the same
number of blocks. This is a standard step, used for example in Korol's dataset. Local search then shortens
the result.

Both coverings start from C(77,17,3) ≤ 145. That covering is the PG(3,5) seed `pg_77_17_7717_000`, made by
`pg_seeds.py` as in version 1.0.0, then searched. It is an intermediate result only and is not claimed. The
author's check of the live site on 2026-12-23 found that it does not improve the listed value.

| Result | Chain |
|---|---|
| C(76,17,3) ≤ 143 | (77,17) ≤ 145 → delete the point of smallest degree → search |
| C(75,17,3) ≤ 141 | (77,17) ≤ 145 → delete the point of largest degree → search → (76,17) ≤ 144 → delete a random point → search |

The intermediate C(76,17,3) ≤ 144 ties F. Atzeni's value and is not claimed. The replacement points are
random. In the second campaign, the choice of deleted point changed the final size for 5 of 17 source
coverings, by at most 2 blocks.

### Weighted local search

The search program is the v1.0.0 program, unchanged (`reproduce/src`). It runs on one thread with engine
seed 1.

- **C(57,13,3) and the two intermediates:** the v1.0.0 settings. Triple weights rise only at local minima
  and are halved when the largest reaches 8.
- **The four other results:** `--wcap 1048576 --local-min 0`. Weights rise after every move and are never
  halved in practice.

Both settings are options of the v1.0.0 program, so no new algorithm is involved.

| Covering | Steps allowed | Found at step | Time on the original machine |
|---|---:|---:|---:|
| C(57,13,3) ≤ 136 | 449,536 | 420,938 | 3.65 s |
| C(58,13,3) ≤ 142 | 546,000 | 35,586 | 0.29 s |
| C(65,17,3) ≤ 83 | 244,000 | 20,493 | 0.18 s |
| C(76,17,3) ≤ 143 | 1,380,000 | 1,172,467 | 10.94 s |
| C(75,17,3) ≤ 141 | 1,221,000 | 622,115 | 5.43 s |

### Statistics

| Covering | Triples | Incidences | Point degrees | Triples by multiplicity (1, 2, 3, …) |
|---|---:|---:|---|---|
| C(57,13,3) ≤ 136 | 29,260 | 38,896 | 29–41 | 23154, 4876, 445, 27, 30, 701, 26, 0, 1 |
| C(58,13,3) ≤ 142 | 30,856 | 40,612 | 30–35 | 24604, 5006, 486, 19, 15, 695, 31 |
| C(65,17,3) ≤ 83 | 43,680 | 56,440 | 21–27 | 36446, 5047, 515, 30, 1620, 19, 3 |
| C(75,17,3) ≤ 141 | 67,525 | 95,880 | 29–51 | 50860, 11665, 2323, 609, 259, 1716, 73, 10, 4, 1, 3, 2 |
| C(76,17,3) ≤ 143 | 70,300 | 97,240 | 30–42 | 52866, 13530, 1880, 220, 63, 1714, 22, 4, 1 |

The geometry is still visible in the final coverings:

- In PG(3,5) six planes pass through each line, so each PG(3,5) covering has hundreds of triples covered
  exactly six times.
- In PG(3,4) five planes pass through each line. Accordingly, 1620 triples of C(65,17,3) ≤ 83 are covered
  exactly five times.

## How the five were found

The five come from two short computational campaigns run on 2026-12-23: 21 and 34 minutes, with 12 worker
processes, on the machine below. C(57,13,3) ≤ 136 comes from the first campaign; the other four come from the
second.

- **What the campaigns tested:**
  - variants of the seed and of the search settings;
  - point deletion from earlier coverings;
  - a feasibility filter for weightings.
- **Results kept:** the second campaign alone produced 421 distinct verified coverings. Five coverings in all
  improve the best public value.
- **The rest are not claimed:** ties and coverings worse than the best known value are listed in the
  novelty audit and are not included in this package.
- **What was not tested:** the campaigns were not controlled experiments for comparing methods. No claim is
  made about which variant is better in general.

## What is and is not claimed

- **Claimed:** the five explicit coverings exist. With the audit in `docs/v1.1.0/NOVELTY_AUDIT.md`, each improves the
  best publicly known upper bound we could find on 2026-12-23, by one block.
- **Not claimed:**
  - optimality of any of the five values;
  - a new method: plane constructions in projective spaces, point deletion and weighted local search are
    all established;
  - C(67,15,3) ≤ 142, also found in these campaigns. It would improve the Covering Repository's 143, but the
    same value was published two days earlier in numaro-tech/numaro-results (see `docs/v1.1.0/NOVELTY_AUDIT.md`).

## Verification

Each covering, in both its plain form (`coverings/`) and its Covering Repository form
(`submission/covering_repository/`), was accepted by the two v1.0.0 checkers:

- **`verification/verify.py`:** two exhaustive methods, exact integer arithmetic. Its output is in
  `verification/results/`.
- **`verification/check_pairs.py`:** a separately written pair-union check.

Both use only the Python standard library and share no code.

## Reproducibility

`python reproduce/reproduce_v1_1.py COVSEARCH WORKDIR` rebuilds the chains from nothing:

- every weighting and seed;
- the two intermediate coverings;
- every point deletion;
- every search.

It compares each of the 15 files with the copy in this package, byte for byte.

On 2026-12-23, on the original machine, all 15 files were identical with each of three engines:

- the archived v1.0.0 binary;
- the phase-2 build that found four of them;
- a fresh build of `reproduce/src` with MSVC 19.44.

The total time was a few minutes. `reproduce/reproduce.ps1` runs this script after the v1.0.0 cases.

Because every search stops at a fixed step count, the result does not depend on machine speed. Another
compiler or platform may still take a different search path; that is untested.

**Machine and software:**

- Intel Core Ultra 9 285H, 32 GB RAM, Windows 11;
- Python 3.13.17, numpy 2.4.2, numba 0.64.0;
- MSVC 19.44, CMake 4.4.4.

## References

The references of `docs/v1.0.0/REPORT.md`, and:

8. numaro-tech, *numaro-results*, `covering-designs-la-jolla/dec2026`, commit f520c88 (2026-12-21),
   https://github.com/numaro-tech/numaro-results (no licence stated; cited, not redistributed).
