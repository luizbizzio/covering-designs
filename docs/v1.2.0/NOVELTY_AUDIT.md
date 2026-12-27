# Novelty audit, version 1.2.0

It adds to [`docs/v1.1.0/NOVELTY_AUDIT.md`](../v1.1.0/NOVELTY_AUDIT.md), which stays unchanged and describes the state of 2026-12-23.

**Question:** does a public source give a covering at least as good as ours, directly or by a simple rule?

**Rules used:** a covering with more points or smaller blocks also gives a value for our parameters. So does a covering (v−j, k−j, 3), by adding j points to every block.

**No table of the Covering Repository is part of this package.** Its terms do not allow to redistribute it. The author read it for comparison only.

## 1. The fifteen parameter sets

**The Covering Repository:** the author submitted all fifteen coverings. The dates of the entries are 2026-12-23 for (65,17), 2026-12-24 for (86,22), 2026-12-26 for (38,11), (41,12), (48,14) and (84,19), and 2026-12-27 for the other nine. The live values are in section 2.

### Four coverings of 2026-12-26

Sources read on 2026-12-26.

| Source | (38,11) | (41,12) | (48,14) | (84,19) |
|---|---:|---:|---:|---:|
| **This version** | **71** | **71** | **71** | **140** |
| La Jolla data 1.2.1, Zenodo 10.5281/zenodo.24119701 | 74 | 73 | 72 | 142 |
| V. Korol, versions 1.0 and 2.0, Zenodo 10.5281/zenodo.25539694 and 10.5281/zenodo.25654452 | – | – | – | – |
| W. van Staden, *covering-design-records* | 73 | 72 | 72 | 142 |
| H. Farahani, *covering-designs* 1.5.1 | – | 72 | – | – |
| numaro-tech, *numaro-results* | 72 | – | – | – |
| l4rp7, *formal-conjectures-proofs* | 72 | – | – | – |
| codeNinja62, *covering-design-records-repair* | 74 | 73 | 72 | 142 |
| verifyhash, *combinatorial-designs*, commit 8d12acf | – | – | – | – |

A dash means that the source has no covering for these parameters. No covering for neighbouring parameters gives an equal or smaller value, in the La Jolla data and in V. Korol's data. The nearest one is C(83,19,3) ≤ 139 by V. Korol, for one point less.

**Also searched:** 61 GitHub repositories (file names, README and up to 35 tables or texts for most of them), eight searches on Zenodo with 116 records, and the 30 newest arXiv entries for "covering design" (title and abstract).

### C(65,17,3) ≤ 82 and C(86,22,3) ≤ 84

The smallest values of other authors that we found are 84 for (65,17) and 85 for (86,22), both in the La Jolla data. V. Korol, versions 1.0 and 2.0, has no covering for these parameters.

### Seven coverings of 2026-12-27

| Source | (45,13) | (50,14) | (60,16) | (65,15) | (71,16) | (75,17) | (77,17) |
|---|---:|---:|---:|---:|---:|---:|---:|
| **This version** | **72** | **75** | **80** | **132** | **137** | **137** | **139** |
| V. Korol, version 2.0 | – | – | – | 137 | 142 | 138 | 140 |
| La Jolla data 1.2.1 | 73 | 77 | 83 | 141 | 144 | 145 | 152 |
| numaro-tech, *numaro-results* | – | – | – | 138 | – | – | – |
| Covering Repository, read by the author on 2026-12-27 | see below | 76 | 81 | see below | 143 | 139, made from the author's (77,17) | see below |

For (45,13), (65,15) and (77,17) the site's table, exported by the author on 2026-12-26, had no value smaller than the smallest one of other authors shown here. For (75,17) it had the author's 141 of version 1.1.0.

**The other sources for these seven:** codeNinja62 has the sizes of the La Jolla data, among them 145 for (75,17). W. van Staden, H. Farahani, l4rp7 and verifyhash have none of these parameters with t = 3, except that W. van Staden has 139 for (65,15) and 147 for (77,17).

### C(95,21,3) ≤ 143 and C(96,21,3) ≤ 143

| Source | (95,21) | (96,21) |
|---|---:|---:|
| **This version** | **143** | **143** |
| V. Korol, version 2.0 | 145 | 145 |
| La Jolla data 1.2.1 | 149 | 150 |
| codeNinja62, *covering-design-records-repair* | 149 | 150 |
| Covering Repository, before the author's entries, read by the author | 146 | 148 |

- **(95,21) follows from (96,21)** by deleting one point.
- **C(94,21,3) ≤ 143** follows by deleting two points. V. Korol has the same value, so this is only a tie. It is not claimed.
- **Read on 2026-12-27, about 05:05 UTC:** the two Zenodo records of the table, still the newest versions; the names of all files of 24 GitHub repositories on covering designs, and 132 of their tables and texts; the five newer Zenodo archives named below. No other source has a covering for these two parameter sets with t = 3. By the rules at the top of this page, the La Jolla data and V. Korol's data give nothing smaller than the values shown.

### Comparison on 2026-12-27, 04:15 to 04:35 UTC

For the first thirteen parameter sets, and for C(56,13,3) and C(69,15,3):

- **Newest versions on Zenodo:** still 1.2.1 of the La Jolla data and 2.0 of V. Korol. The complete list of sizes of the first and `records.csv` of the second were read, also for a smaller value by the rules at the top of this page.
- **22 GitHub repositories** on covering designs or named above, by the names of all their files, and by the tables of results where they have them. AytuncUnal, amorello77 and viftode4 changed on 2026-12-26 or 2026-12-27 and have nothing for these parameters.
- **Five newer archives on Zenodo,** by the names and the text of their files: 25573778 (M. de Messieres), 25624298 (J. Pantano), 25625788 (A. Zilm), 25620414 (M. Yuan) and 25673307 (A. Faust, 2026-12-27). Nothing for these parameters, also no new lower bound.
- **arXiv:** the titles of the 250 newest entries in combinatorics, up to 2026-12-25. Nothing about coverings with these parameters.
- **Result:** no covering with fewer or equally many blocks was found for any of them.

## 2. Limits

- A repository of the account OFCode-dev is named by V. Korol, but is not visible. It was not checked.
- Archives and repositories were not read completely. A covering in a file without parameters in its name can be missed.
- Journals behind a paywall and private results were not checked.
- **This field moves daily.** The last comparison with public sources is of 2026-12-27. The live values below are of the same day.

**Live values of the Covering Repository,** read by the author on 2026-12-27, after all submissions: all 17 current bounds of the [README](../../README.md) are listed as records under the author's name, with the same numbers of blocks. This includes (71,16) with 137, (95,21) with 143 and (96,21) with 143, all three with the date 2026-12-27.

## 3. Status of the older entries on 2026-12-26

| Covering | Version | Smaller covering known | Status |
|---|---|---|---|
| C(56,13,3) ≤ 133 | 1.0.0 | None found | Nothing smaller found |
| C(57,13,3) ≤ 137 | 1.0.0 | 136, version 1.1.0; 135, V. Korol 2.0 | Superseded |
| C(57,13,3) ≤ 136 | 1.1.0 | **135, V. Korol 2.0** | **Superseded** |
| C(58,13,3) ≤ 142 | 1.1.0 | **141, F. Atzeni, 2026-12-24; 140, V. Korol 2.0** | **Superseded** |
| C(65,17,3) ≤ 83 | 1.1.0 | **82, L. Bizzio, version 1.2.0** | **Superseded** by the author |
| C(69,15,3) ≤ 146 | 1.0.0 | None found | Nothing smaller found |
| C(75,17,3) ≤ 142 | 1.0.0 | 141, version 1.1.0; 138, V. Korol 2.0; 137, version 1.2.0 | Superseded |
| C(75,17,3) ≤ 141 | 1.1.0 | **138, V. Korol 2.0; 137, L. Bizzio, version 1.2.0** | **Superseded** |
| C(76,17,3) ≤ 143 | 1.1.0 | **139, V. Korol 2.0** | **Superseded** |

- **"V. Korol 2.0"** is Zenodo 10.5281/zenodo.25654452, published on 2026-12-26. V. Korol's list names weighted point sets in PG(3,q) under a prescribed group, then local search, as the last step for (57,13), (75,17) and (76,17).
- **Checked here:** the file with 138 blocks for (75,17,3), by both programs. The values 135, 139 and 140 were read from V. Korol's file `records.csv`. Their coverings were not checked here.
- **C(76,17,3) ≤ 139 and C(75,17,3) ≤ 139 follow from C(77,17,3) ≤ 139 of this version** by taking away one or two points. The Covering Repository showed both on 2026-12-27 as known designs, "simple construction from (77,17)" and "from (76,17)", as read by the author. So the 143 and the 141 of version 1.1.0 are no longer the values of that site. The 139 for (76,17) is a tie with V. Korol 2.0, and the 139 for (75,17) is one block above the 138. Neither is claimed as a new bound. The author's C(75,17,3) ≤ 137 of this version is smaller: section 1.
- F. Atzeni's 141 is named in the same file.
- For (56,13) and (69,15), the sources were the data of La Jolla and of V. Korol, the values of the Covering Repository on 2026-12-26, and the file names of 63 GitHub repositories read on that day.
- **A superseded covering is still a valid covering.** The superseded coverings of versions 1.0.0 and 1.1.0 stay in the package.
