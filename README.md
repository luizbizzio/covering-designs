# Covering Designs

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25555549.svg)](https://doi.org/10.5281/zenodo.25555549)

**Luiz Bizzio**, Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926)
Version 1.1.0, 2026-12-23, DOI [10.5281/zenodo.25577454](https://doi.org/10.5281/zenodo.25577454)

This repository holds explicit covering designs, with verification and reproduction material. A
(v,k,t) covering design is a family of k-element subsets (blocks) of a v-set such that every
t-element subset lies in at least one block. C(v,k,t) is the least number of blocks such a design can
have.

## Version 1.1.0: five further upper bounds

| Parameters | Lower Bound | Previous Best | New Upper Bound | Improvement | Construction | Official Record |
|---|---:|---:|---:|---:|:---:|:---:|
| C(57,13,3) | 119 | 137² | **136** | −1 | [Download](coverings/C_57_13_3_136.txt) | [View record](https://coveringrepository.com/history.aspx?id=111598) |
| C(58,13,3) | 130 | 143³ | **142** | −1 | [Download](coverings/C_58_13_3_142.txt) | [View record](https://coveringrepository.com/history.aspx?id=111599) |
| C(65,17,3) | 77 | 84 | **83** | −1 | [Download](coverings/C_65_17_3_83.txt) | [View record](https://coveringrepository.com/history.aspx?id=111940) |
| C(75,17,3) | 120 | 142² | **141** | −1 | [Download](coverings/C_75_17_3_141.txt) | [View record](https://coveringrepository.com/history.aspx?id=111950) |
| C(76,17,3) | 126 | 144 | **143** | −1 | [Download](coverings/C_76_17_3_143.txt) | [View record](https://coveringrepository.com/history.aspx?id=111951) |

² Our own bound from version 1.0.0. That version's files are kept unchanged.
³ V. Korol, Zenodo [10.5281/zenodo.25539694](https://doi.org/10.5281/zenodo.25539694) (2026-12-22). The
Covering Repository lists 146.

The lower bounds and the Covering Repository values were read on the live site by the author on 2026-12-23.
These are upper bounds, not proven optimal values.

**On the Covering Repository:** the author submitted the five coverings on 2026-12-23. All five were accepted
as records and are free for all. The author now has 7 current records there and 9 improvements in all; the
two v1.0.0 entries for C(57,13,3) and C(75,17,3) remain in the history of their cells.

- **Method:**
  - PG(3,5) and PG(3,4) plane seeds with point weights 0/1/2;
  - point deletion from a C(77,17,3) ≤ 145 covering;
  - weighted local search, with the version 1.0.0 program.

  The details are in [`REPORT_v1.1.0.md`](REPORT_v1.1.0.md).
- **Not included:** C(67,15,3) ≤ 142 from the same work. It ties an earlier result by numaro-tech; see
  [`NOVELTY_AUDIT.md`](NOVELTY_AUDIT.md).

## Version 1.0.0: four improved upper bounds for triple covering numbers

| Parameters | Lower Bound | Previous Best | New Upper Bound | Improvement | Construction | Official Record |
|---|---:|---:|---:|---:|:---:|:---:|
| C(56,13,3) | 117 | 136 | **133** | −3 | [Download](coverings/C_56_13_3_133.txt) | [View record](https://coveringrepository.com/history.aspx?id=111597) |
| C(57,13,3) | 119 | 142 | **137** | −5 | [Download](coverings/C_57_13_3_137.txt) | [View record](https://coveringrepository.com/history.aspx?id=111598) |
| C(69,15,3) | 138 | 148¹ | **146** | −2 | [Download](coverings/C_69_15_3_146.txt) | [View record](https://coveringrepository.com/history.aspx?id=111779) |
| C(75,17,3) | 120 | 143 | **142** | −1 | [Download](coverings/C_75_17_3_142.txt) | [View record](https://coveringrepository.com/history.aspx?id=111950) |

- **Superseded:** the bounds for C(57,13,3) and C(75,17,3) are improved in version 1.1.0 above. Their
  version 1.0.0 files stay in the package.
- **Previous Best:** the smallest covering publicly known on 2026-12-23, directly or by monotonicity
  (C(v,k,3) ≤ C(v′,k′,3) for v′ ≥ v, k′ ≤ k).
- **Lower Bound:** as listed on the Covering Repository.
- **Official Record:** each covering is published on the [Covering Repository](https://coveringrepository.com)
  under the author's name.

¹ The Covering Repository listed 149 for C(69,15,3). However, V. Korol's covering C(70,15,3) ≤ 148
(Zenodo, [10.5281/zenodo.25539694](https://doi.org/10.5281/zenodo.25539694), 2026-12-22) implies
C(69,15,3) ≤ 148, so 148 is the previous best.

> **These are improved upper bounds, not proven optimal values.** For each parameter set a gap of 8
> to 22 blocks remains between the lower bound and the new upper bound.

### Method

1. **Seed.** Give each point of the projective space PG(3,5) a weight of 0, 1 or 2, chosen by
   simulated annealing so that every plane has weight at most k. The planes then give a covering
   with 156 blocks.
2. **Search.** Weighted local search with tabu moves removes blocks one at a time, re-covering
   every triple after each removal (five seconds, one thread).

Both techniques are established, and no new algorithm is claimed. The construction, the statistics
of each covering and the references are in [`REPORT.md`](REPORT.md). The sources checked for earlier
results, with their dates and limitations, are in [`NOVELTY_AUDIT.md`](NOVELTY_AUDIT.md).

## Verify

You need only Python 3, with no packages. Any covering in `coverings/` can be checked the same way:

    python verification/verify.py 56 13 3 coverings/C_56_13_3_133.txt
    python verification/check_pairs.py 56 13 coverings/C_56_13_3_133.txt
    sha256sum -c SHA256SUMS

- **Two independent checks:** the two programs share no code. Each tests every triple exhaustively,
  using exact integer arithmetic.
- **File format:** one block per line, with points 1..v separated by spaces.
- **Repository format:** `submission/covering_repository/` holds the same coverings in the Covering
  Repository's format (two-digit labels, CRLF line endings).

## Reproduce

**Version 1.1.0:** [`reproduce/reproduce_v1_1.py`](reproduce/reproduce_v1_1.py) rebuilds the five new
coverings from nothing, through every seed, intermediate covering and point deletion. Each search stops at a
fixed step count. It checks all 15 files byte for byte:

    python reproduce/reproduce_v1_1.py PATH/TO/covsearch WORKDIR

On the original machine it took a few minutes and every file was identical, with the archived binary and
with a fresh build of `reproduce/src`. `reproduce.ps1` runs it after the four cases below.

**Version 1.0.0:**

[`reproduce/reproduce.ps1`](reproduce/reproduce.ps1) rebuilds the seed generator and the search
program from source and runs both steps. It then checks that the seeds and the coverings match the
published files byte for byte.

- **Requirements:** Windows with MSVC 2022 and CMake, and Python 3.13 with
  `reproduce/requirements.txt` (numpy 2.4.2, numba 0.64.0).
- **Time:** about a minute per covering.
- **Other platforms:** [`reproduce/reproduce.sh`](reproduce/reproduce.sh) follows the same procedure.
  Exact agreement there is untested.
- **Provenance:** seeds, commands, timings, hardware and hashes are in
  [`PROVENANCE.json`](PROVENANCE.json).

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md). Contributors follow the
[Code of Conduct](CODE_OF_CONDUCT.md). To report a software vulnerability, see [`SECURITY.md`](SECURITY.md).

## Repository layout

| Path | Content |
|---|---|
| `coverings/` | the coverings |
| `seeds/` | the PG(3,5) starting coverings; `seeds/v1.1/` holds every seed and intermediate covering of version 1.1.0; the intermediates C(77,17,3) ≤ 145 and C(76,17,3) ≤ 144 equal known bounds and are not records |
| `verification/` | two independent checkers and their output |
| `reproduce/` | source of the search program (C++20) and the seed generator (Python), and the reproduction scripts |
| `audit/` | novelty audit: script, output, and the values on the Covering Repository |
| `submission/` | files in Covering Repository format, release instructions, helper scripts |
| `REPORT.md`, `REPORT_v1.1.0.md` | scientific reports of versions 1.0.0 and 1.1.0 |
| `NOVELTY_AUDIT.md` | sources checked, dates and limitations |
| `AI_DISCLOSURE.md` | contributions of the author and of each AI tool |
| `LICENSE.md`, `LICENSES/`, `LICENSE_REVIEW.md` | licences and attribution |
| `PROVENANCE.json`, `SHA256SUMS` | provenance and file hashes |

Future results will be added as new versions, each with its own constructions, verification and
provenance.

## Citation

Use [`CITATION.cff`](CITATION.cff), which GitHub shows as "Cite this repository". Version 1.1.0 is cited as:

> Bizzio, L. (2026). *Improved upper bounds for triple covering numbers, version 1.1.0: C(57,13,3) ≤ 136,
> C(58,13,3) ≤ 142, C(65,17,3) ≤ 83, C(75,17,3) ≤ 141, C(76,17,3) ≤ 143, with C(56,13,3) ≤ 133 and
> C(69,15,3) ≤ 146* (Version 1.1.0) [Data set]. Zenodo. https://doi.org/10.5281/zenodo.25577454

Version 1.0.0 is cited as:

> Bizzio, L. (2026). *Four improved upper bounds for triple covering numbers: C(56,13,3) ≤ 133,
> C(57,13,3) ≤ 137, C(69,15,3) ≤ 146, C(75,17,3) ≤ 142* (Version 1.0.0) [Data set]. Zenodo.
> https://doi.org/10.5281/zenodo.25555550

- **Version 1.1.0:** DOI [10.5281/zenodo.25577454](https://doi.org/10.5281/zenodo.25577454).
- **Version 1.0.0:** DOI [10.5281/zenodo.25555550](https://doi.org/10.5281/zenodo.25555550).
- **All versions:** concept DOI [10.5281/zenodo.25555549](https://doi.org/10.5281/zenodo.25555549).

## Licence

- **Coverings, seeds and documents:** [CC BY 4.0](LICENSES/CC-BY-4.0.txt).
- **Code:** [MIT](LICENSES/MIT.txt).

Third-party works are cited but not relicensed; see [`LICENSE.md`](LICENSE.md).

## AI assistance

The author directed this work and is responsible for it. For version 1.1.0, Claude Opus 5.5 ran the
experiments, verification, reproduction and audit under the author's direction. Four AI tools took part: Astra 6.3, Claude
Opus 5.6 and Claude Opus 5.5 (Anthropic), and GPT-6.2 Sol (OpenAI). Each contribution is described in
[`AI_DISCLOSURE.md`](AI_DISCLOSURE.md).
