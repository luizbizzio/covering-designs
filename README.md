# Covering Designs

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25555549.svg)](https://doi.org/10.5281/zenodo.25555549)

**Luiz Bizzio**, Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926)
Version 1.2.0, 2026-12-27, DOI [10.5281/zenodo.25676851](https://doi.org/10.5281/zenodo.25676851)

Explicit covering designs with 3-element subsets, each with a file that anyone can check. A (v,k,t) covering design is a
family of k-element subsets (blocks) of a v-set such that every t-element subset lies in at least one block. C(v,k,t) is the
least number of blocks that is possible.

## Current upper bounds, all versions

State of 2026-12-27. It can change on any day.

| Parameters | Lower bound | **Our upper bound** | Best of others | Version |
|---|---:|---:|---|---|
| C(38,11,3) | 63 | [**71**](coverings/C_38_11_3_71.txt) | 72, numaro-tech and l4rp7 | 1.2.0 |
| C(41,12,3) | 62 | [**71**](coverings/C_41_12_3_71.txt) | 72, H. Farahani | 1.2.0 |
| C(45,13,3) | 63 | [**72**](coverings/C_45_13_3_72.txt) | 73, La Jolla data | 1.2.0 |
| C(48,14,3) | 62 | [**71**](coverings/C_48_14_3_71.txt) | 72, F. Atzeni | 1.2.0 |
| C(50,14,3) | 68 | [**75**](coverings/C_50_14_3_75.txt) | 76, Covering Repository | 1.2.0 |
| C(56,13,3) | 117 | [**133**](coverings/C_56_13_3_133.txt) | 135, from C(57,13,3) by V. Korol | 1.0.0 |
| C(60,16,3) | 75 | [**80**](coverings/C_60_16_3_80.txt) | 81, Covering Repository | 1.2.0 |
| C(65,15,3) | 117 | [**132**](coverings/C_65_15_3_132.txt) | 137, V. Korol | 1.2.0 |
| C(65,17,3) | 77 | [**82**](coverings/C_65_17_3_82.txt) | 84, La Jolla data | 1.2.0 |
| C(69,15,3) | 138 | [**146**](coverings/C_69_15_3_146.txt) | 148, from C(70,15,3) by V. Korol | 1.0.0 |
| C(71,16,3) | 120 | [**137**](coverings/C_71_16_3_137.txt) | 142, V. Korol | 1.2.0 |
| C(75,17,3) | 120 | [**137**](coverings/C_75_17_3_137.txt) | 138, V. Korol | 1.2.0 |
| C(77,17,3) | 127 | [**139**](coverings/C_77_17_3_139.txt) | 140, V. Korol | 1.2.0 |
| C(84,19,3) | 120 | [**140**](coverings/C_84_19_3_140.txt) | 142, F. Atzeni | 1.2.0 |
| C(86,22,3) | 83 | [**84**](coverings/C_86_22_3_84.txt) | 85, La Jolla data | 1.2.0 |
| C(95,21,3) | 127 | [**143**](coverings/C_95_21_3_143.txt) | 145, V. Korol | 1.2.0 |
| C(96,21,3) | 128 | [**143**](coverings/C_96_21_3_143.txt) | 145, V. Korol | 1.2.0 |

- **These are upper bounds. None is proven optimal.** C(86,22,3) is 83 or 84, and which one is open.
- **Listed on the [Covering Repository](https://coveringrepository.com):** all 17, as records under the author's name, on 2026-12-27.
- **C(95,21,3) ≤ 143 follows from C(96,21,3) ≤ 143** by deleting one point. With two points the same rule gives C(94,21,3) ≤ 143, which
  is only a tie with V. Korol.
- **Lower bounds,** all 17 rows: La Jolla data, version 1.2.1, [10.5281/zenodo.24119701](https://doi.org/10.5281/zenodo.24119701). Those of
  (60,16), (65,17), (69,15) and (86,22) are equal to the Schönheim bound.
- **Superseded bounds** of all versions, and who has the better value: [`docs/HISTORY.md`](docs/HISTORY.md).
- **Sources and limits of the comparison:** [`docs/v1.2.0/NOVELTY_AUDIT.md`](docs/v1.2.0/NOVELTY_AUDIT.md).

## Verify

You need only Python 3, with no packages:

    python verification/verify.py 65 15 3 coverings/C_65_15_3_132.txt
    python verification/check_pairs.py 65 15 coverings/C_65_15_3_132.txt
    sha256sum -c SHA256SUMS

The two programs share no code. Each tests every triple with exact integer arithmetic. A file has one block on each line, with
points 1 to v.

## Repeat the searches

- **Versions 1.0.0 and 1.1.0:** the programs are in the [tag v1.1.0, folder `reproduce/`](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce).
- **Version 1.2.0 can be checked, but its searches cannot be repeated from this package.** They were made with a later program,
  which is private. (86,22), (45,13), (50,14) and (77,17) need no search: they can be built again from the
  [report](docs/v1.2.0/REPORT.md), and (95,21) from the file for (96,21).

## Method and credits

- **Method:** planes of PG(3,4) and PG(3,5) with point weights 0, 1 and 2, then weighted local search. C(86,22,3) ≤ 84 was built
  without a search, with a short proof. No new algorithm is claimed. Details: [`docs/v1.2.0/REPORT.md`](docs/v1.2.0/REPORT.md).
- **V. Korol:** the idea of using many points of weight 2, from version 2.0 of their data,
  [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452).
- **W. van Staden:** the local search follows ideas of
  [wls2](https://github.com/WynandVStaden/covering-design-records).
- **D. M. Gordon:** the La Jolla data, [10.5281/zenodo.24119701](https://doi.org/10.5281/zenodo.24119701).

## Cite

Use [`CITATION.cff`](CITATION.cff), which GitHub shows as "Cite this repository". The concept DOI
[10.5281/zenodo.25555549](https://doi.org/10.5281/zenodo.25555549) stands for all versions.

**Versions 1.0.0 and 1.1.0 are unchanged in their tags and on Zenodo:**
[10.5281/zenodo.25555550](https://doi.org/10.5281/zenodo.25555550) and
[10.5281/zenodo.25577454](https://doi.org/10.5281/zenodo.25577454). Here their reports moved to `docs/`.
Their folders `reproduce/`, `submission/` and `audit/` are only in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0).

## Files

| Path | Content |
|---|---|
| `coverings/`, `seeds/` | the coverings, and the starting coverings of the searches |
| `verification/` | the two checkers and their output |
| `docs/` | history, and for each version: report, novelty audit, provenance |

## Author and tools

**Luiz Bizzio** started and directs this project: chose its goals, set or approved the searches of every version, submitted every
record, and is responsible for what is published. All searches ran on the author's personal computer.

**AI tools used:** Claude Opus 5.6, Claude Opus 5.5, Astra 6.3 and GPT-6.2 Sol. Under the author's direction, Claude wrote most of
the programs, proofs and texts. The others helped with the first investigation, reviews and checks. Details:
[`AI_DISCLOSURE.md`](AI_DISCLOSURE.md).

**Every covering can be checked by anyone** with the two programs in this repository. The work has not been peer reviewed.

## Licence and contributing

Coverings, seeds and documents: [CC BY 4.0](LICENSES/CC-BY-4.0.txt). Code: [MIT](LICENSES/MIT.txt). Third-party works are cited, not
relicensed: [`LICENSE.md`](LICENSE.md). To contribute, see [`CONTRIBUTING.md`](CONTRIBUTING.md) and the
[Code of Conduct](CODE_OF_CONDUCT.md). To report a software vulnerability, see [`SECURITY.md`](SECURITY.md).
