# History

All versions, all superseded bounds, and who has the better value. State of 2026-12-28. The current bounds are in the [README](../README.md).

**A superseded covering stays valid.** The files of versions 1.0.0, 1.1.0 and 1.2.0 stay in `coverings/`. Larger coverings that were submitted on the way to the bounds of version 1.2.0 are on the Covering Repository.

## Versions

| Version | Date | DOI | New | Documents |
|---|---|---|---|---|
| 1.3.0 | 2026-12-28 | concept DOI [10.5281/zenodo.25555549](https://doi.org/10.5281/zenodo.25555549) | 7 parameter sets, one covering each; (50,14) and (84,19) replace 75 and 140 | [report](v1.3.0/REPORT.md), [novelty audit](v1.3.0/NOVELTY_AUDIT.md), [provenance](v1.3.0/PROVENANCE.json), [release notes](v1.3.0/RELEASE_NOTES.md) |
| 1.2.0 | 2026-12-27 | [10.5281/zenodo.25676851](https://doi.org/10.5281/zenodo.25676851) | 15 parameter sets, one covering each | [report](v1.2.0/REPORT.md), [novelty audit](v1.2.0/NOVELTY_AUDIT.md), [provenance](v1.2.0/PROVENANCE.json), [release notes](v1.2.0/RELEASE_NOTES.md) |
| 1.1.0 | 2026-12-23 | [10.5281/zenodo.25577454](https://doi.org/10.5281/zenodo.25577454) | 5 coverings | [report](v1.1.0/REPORT.md), [novelty audit of 1.0.0 and 1.1.0](v1.1.0/NOVELTY_AUDIT.md), [provenance of 1.0.0 and 1.1.0](v1.1.0/PROVENANCE.json), [release notes](v1.1.0/RELEASE_NOTES.md) |
| 1.0.0 | 2026-12-23 | [10.5281/zenodo.25555550](https://doi.org/10.5281/zenodo.25555550) | 4 coverings | [report](v1.0.0/REPORT.md), [licence review](https://github.com/luizbizzio/covering-designs/blob/v1.1.0/LICENSE_REVIEW.md) in the tag |

**Versions 1.0.0 and 1.1.0 are unchanged in their tags and on Zenodo.** Version 1.2.0 moved their reports into this folder. Only links and paths in the documents were changed. The coverings, seeds, verifiers and verifier output of both versions are the same bytes at the same paths.

**Not in version 1.2.0,** only in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0) and on Zenodo:

- [`reproduce/`](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce): the programs that repeat versions 1.0.0 and 1.1.0;
- [`submission/`](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/submission): the files in the format of the Covering Repository, with their hashes;
- [`audit/`](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/audit): the data and the program of the novelty audit;
- [`LICENSE_REVIEW.md`](https://github.com/luizbizzio/covering-designs/blob/v1.1.0/LICENSE_REVIEW.md).

The documents of versions 1.0.0 and 1.1.0 still name them. They mean the files in the tag.

## Superseded bounds

| Bound | Version | Better value now |
|---|---|---|
| [C(50,14,3) ≤ 75](../coverings/C_50_14_3_75.txt) | 1.2.0 | **74**, L. Bizzio, version 1.3.0 |
| [C(57,13,3) ≤ 137](../coverings/C_57_13_3_137.txt) | 1.0.0 | **135**, V. Korol¹ |
| [C(57,13,3) ≤ 136](../coverings/C_57_13_3_136.txt) | 1.1.0 | **135**, V. Korol¹ |
| [C(58,13,3) ≤ 142](../coverings/C_58_13_3_142.txt) | 1.1.0 | **140**, V. Korol¹. Before that 141, F. Atzeni, 2026-12-24 |
| [C(65,17,3) ≤ 83](../coverings/C_65_17_3_83.txt) | 1.1.0 | **82**, L. Bizzio, version 1.2.0 |
| [C(75,17,3) ≤ 142](../coverings/C_75_17_3_142.txt) | 1.0.0 | **137**, L. Bizzio, version 1.2.0. V. Korol¹ has 138 |
| [C(75,17,3) ≤ 141](../coverings/C_75_17_3_141.txt) | 1.1.0 | **137**, L. Bizzio, version 1.2.0. V. Korol¹ has 138 |
| [C(76,17,3) ≤ 143](../coverings/C_76_17_3_143.txt) | 1.1.0 | **139**, V. Korol¹. The same value follows from C(77,17,3) ≤ 139 of version 1.2.0 |
| [C(84,19,3) ≤ 140](../coverings/C_84_19_3_140.txt) | 1.2.0 | **138**, L. Bizzio, version 1.3.0 |

¹ V. Korol, version 2.0, Zenodo [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452), 2026-12-26. V. Korol's covering with 138 blocks was checked here. The other three values were read from V. Korol's list.

## Entries on the Covering Repository

The author submitted every covering. The nine of versions 1.0.0 and 1.1.0 were published there on 2026-12-23: [record in the tag v1.1.0](https://github.com/luizbizzio/covering-designs/blob/v1.1.0/submission/covering_repository/SUBMISSION.md).

| Date of the entry | Coverings of version 1.2.0 |
|---|---|
| 2026-12-23 | (65,17) 82 |
| 2026-12-24 | (86,22) 84 |
| 2026-12-26 | (38,11) 71, (41,12) 71, (48,14) 71, (84,19) 140 |
| 2026-12-27 | (45,13) 72, (50,14) 75, (60,16) 80, (65,15) 132, (71,16) 137, (75,17) 137, (77,17) 139, (95,21) 143, (96,21) 143 |

| Date of the entry | Coverings of version 1.3.0 |
|---|---|
| 2026-12-27 | (50,14) 74, (76,20) 81, (77,21) 78, (82,22) 79, (90,20) 141 |
| 2026-12-28 | (49,14) 73, (82,19) 133, (83,19) 135, (84,19) 138 |

Dates of the entries as read by the author on the site on 2026-12-28; all nine are listed under the author's name.

The site lists C(95,21,3) ≤ 143 and C(89,20,3) ≤ 141 as simple constructions from (96,21) and (90,20), not under the author's name, as seen by the author on 2026-12-27.

**Statement of version 1.2.0, corrected below:** "On 2026-12-27, after all submissions, the author read on the site that all 17 current bounds of the README are listed as records under the author's name, with the same numbers of blocks."

**Correction, 2026-12-28.** This statement was not correct for (95,21). On 2026-12-27 the author saw that the site lists C(95,21,3) ≤ 143 as a simple construction from (96,21), not under the author's name. Version 1.3.0 marks it as derived. The covering stays valid. The statement is kept as it was published.

On 2026-12-28 the author read the names again for (38,11), (49,14), (50,14), (76,20), (77,21), (82,19), (82,22), (83,19), (84,19) and (90,20): all under the author's name. The values on the site on 2026-12-28 agree with the upper bounds of all 24 rows of the README of version 1.3.0.

**C(90,20,3) ≤ 144** was submitted by the author on 2026-12-27 and replaced on the same day by C(90,20,3) ≤ 141 of version 1.3.0. It is in no version of this repository.

**C(83,19,3) ≤ 138** was submitted by the author on 2026-12-28 and replaced on the same day by C(83,19,3) ≤ 135 of version 1.3.0. It is included as the starting covering `seeds/v1.3/83_19_138_planes_m24_2884518446.txt`, but it is not a separate result.

Entries with a known address:

| Parameters | Entry |
|---|---|
| (56,13) | [111597](https://coveringrepository.com/history.aspx?id=111597) |
| (57,13) | [111598](https://coveringrepository.com/history.aspx?id=111598) |
| (58,13) | [111599](https://coveringrepository.com/history.aspx?id=111599) |
| (65,17) | [111940](https://coveringrepository.com/history.aspx?id=111940) |
| (69,15) | [111779](https://coveringrepository.com/history.aspx?id=111779) |
| (75,17) | [111950](https://coveringrepository.com/history.aspx?id=111950) |
| (76,17) | [111951](https://coveringrepository.com/history.aspx?id=111951) |

## Clarifications of earlier versions

The files of versions 1.0.0, 1.1.0 and 1.2.0 are kept as they were published. These points correct or explain them.

- **Zenodo metadata of 1.1.0 and 1.2.0:** they link the seven history pages of the Covering Repository with the relation
  "isIdenticalTo". The right relation is "references": each page shows one entry, not the whole dataset. Version 1.3.0 uses
  "references".
- **`docs/v1.1.0/REPORT.md`, "each of the 15 files":** the program `reproduce_v1_1.py` of the tag v1.1.0 compares 14 different
  files with the package: seeds, intermediate coverings and coverings. The intermediate C(77,17,3) ≤ 145 belongs to two of the chains.
- **`docs/v1.1.0/PROVENANCE.json`, entries such as "C(56,13,3)=133":** the number after "=" is the number of blocks of the entry
  on the site. It is an upper bound, not an exact value: read "=" as "≤".
- **`LICENSE.md` of version 1.2.0:** it says that two files of V. Korol's data, version 2.0, were verified locally. The novelty
  audit of 1.2.0 records one: the covering with 138 blocks for (75,17).
