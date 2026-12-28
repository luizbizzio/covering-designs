# Novelty audit of version 1.3.0

**Question:** does a public source give a covering at least as good as ours, directly or by a simple rule?

**Rule used:** a covering (V,K,3) with B blocks gives C(v,k,3) ≤ B when k ≥ K and v − k ≤ V − K. Add k − K points to every block, then delete points.

**No table of the Covering Repository is part of this package.** Its terms do not allow it to be redistributed. The author read it for comparison only.

Prepared on 2026-12-28 with AI help (Claude Opus 5.5); see `AI_DISCLOSURE.md`. No human review.

## 1. Sources read by us

| Source | (49,14) | (50,14) | (76,20) | (77,21) | (82,19) | (82,22) | (83,19) | (84,19) | (90,20) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **This version** | **73** | **74** | **81** | **78** | **133** | **79** | **135** | **138** | **141** |
| La Jolla data 1.2.1, upper bound | 76 | 77 | 84 | 80 | 135 | 83 | 140 | 142 | 148 |
| La Jolla data 1.2.1, lower bound | 63 | 68 | 76 | 70 | 108 | 71 | 114 | 120 | 126 |
| C. Pyo, version 2; M. Yuan, version 3.0.0 | none | none | none | none | none | none | none | none | none |
| V. Korol, version 1.0 | 143 ¹ | 143 ¹ | 143 ¹ | 143 ¹ | 151 ¹ | 149 ¹ | 151 ¹ | 151 ¹ | 149 ¹ |
| V. Korol, version 2.0 | 125 ¹ | 135 ¹ | 134 ¹ | 83 ¹ | 139 ¹ | 83 ¹ | 139 | 144 ¹ | 149 ¹ |
| numaro-tech, *numaro-results* | 79 ¹ | 79 ¹ | 82 | 82 ¹ | 145 ¹ | 145 ¹ | 145 ¹ | 147 ¹ | 256 ¹ |
| Names of files in other public repositories | 80 ¹ | 80 ¹ | 106 ¹ | 81 ¹ | 134 | 82 | 236 ¹ | 242 ¹ | 149 ¹ |

¹ By the rule above, from a covering with other parameters.
"none": no covering and no lower bound in that source gives a value for this parameter set, even by the rule above.

**Result: no source in this table gives a value equal to or below ours.** The smallest values of others in the table are:
- 76 for (49,14), 77 for (50,14), 80 for (77,21), 142 for (84,19) and 148 for (90,20), La Jolla data 1.2.1;
- 82 for (76,20), numaro-tech;
- 134 for (82,19) and 82 for (82,22), names of files only; for (82,19) a file of ashtonwallen, which we did not check;
- 139 for (83,19), V. Korol 2.0.

**The sources:**
- **La Jolla data, version 1.2.1:** `coverdata.json` of [10.5281/zenodo.24119701](https://doi.org/10.5281/zenodo.24119701) (2026-11-10), read on 2026-12-28. It is the newest version, and its record says that no further updates are planned.
  - It gives the lower bound of every row of the README, as the README states it.
  - The file `coverings/coverdata.json` of [dmgordo/LJCR](https://github.com/dmgordo/LJCR) on GitHub, branch `main`, unchanged since 2022-12-19, is an older file. It has larger upper bounds and the same lower bounds for every row of the README.
- **C. Pyo,** *New upper bounds for 107 covering numbers*, version 2, [10.5281/zenodo.25678513](https://doi.org/10.5281/zenodo.25678513) (2026-12-27), read on 2026-12-28.
  - Read: the 107 coverings, as names of files with their numbers of blocks, and the tables of values in the archive.
  - All of them have t ≥ 4. As a covering with t ≥ 4 also covers every triple, the rule above was applied to each; none reaches our parameter sets.
- **M. Yuan,** *Covering Design Lower-Bound Proofs*, version 3.0.0, [10.5281/zenodo.25620414](https://doi.org/10.5281/zenodo.25620414) (2026-12-25), read on 2026-12-28.
  - Read: its tables of lower bounds and of records. It gives no lower bound for our parameter sets, and no covering that reaches them by the rule above.
- **How they were read:** data files only. No program from these archives was run, and none of their files is in this repository.
- **V. Korol, version 1.0:** `records.csv` of [10.5281/zenodo.25539694](https://doi.org/10.5281/zenodo.25539694), read on 2026-12-23.
- **V. Korol, version 2.0:** `records.csv` of [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452), read on 2026-12-26. On 2026-12-28 version 2.0 was still the newest.
- **numaro-tech:** the results file of [numaro-tech/numaro-results](https://github.com/numaro-tech/numaro-results), read on 2026-12-23, and its names of files, read on 2026-12-26. The only later change, on 2026-12-24, added a licence file.
- **Names of files:** 63 public GitHub repositories, read on 2026-12-26, and the file lists of Zenodo records, read on 2026-12-23.
  - On 2026-12-28 the names of files were read again in the seven repositories changed after 2026-12-26 that a general search for "covering design" found.
  - That is 1,897 files, in amorello77, YourAverageJ0e, AytuncUnal, Lastoneparis, yuanminjie1-max, mobluehq-llc and viftode4.
  - Only names were read; those coverings were not checked.
  - (49,14) and (82,19) were added later on 2026-12-28. The 1,897 names of that day were compared with the other seven parameter sets only; for these two the row of section 1 uses the names read on 2026-12-26.

**Also searched on 2026-12-28:** Zenodo, by title, with the general terms "covering design", "covering designs" and "covering numbers", the newest records.
- **Nine recent records were read:** their descriptions and names of files do not mention any of the parameter sets of this version.
- **Two of their archives were read**, those of C. Pyo and M. Yuan above. The archives of the other seven were not opened.

## 2. What only the author can read: the Covering Repository

| Covering | Ours | State on the site | Best of others before our submission |
|---|---:|---|---|
| C(49,14,3) | 73 | Listed under the author's name, dated 2026-12-28 | 74, the author's exports of 2026-12-26 and 2026-12-28; no public source on disk names the holder |
| C(50,14,3) | 74 | Listed under the author's name, dated 2026-12-27 | 76, site table of 2026-12-26 (75 was our version 1.2.0) |
| C(76,20,3) | 81 | Listed under the author's name, dated 2026-12-27; lower bound 76 | 82, site table of 2026-12-26 |
| C(77,21,3) | 78 | Listed under the author's name, dated 2026-12-27; lower bound 70 | 79, site table of 2026-12-26 |
| C(82,19,3) | 133 | Listed under the author's name, dated 2026-12-28; lower bound 108 | 134, a file of ashtonwallen on GitHub (name read on 2026-12-26); 135, the author's export of 2026-12-28 |
| C(82,22,3) | 79 | Listed under the author's name, dated 2026-12-27; lower bound 71 | 80, site table of 2026-12-26 |
| C(83,19,3) | 135 | Listed under the author's name, dated 2026-12-28; lower bound 114 | 140, site table of 2026-12-26; 139, V. Korol 2.0 |
| C(84,19,3) | 138 | Listed under the author's name, dated 2026-12-28; lower bound 120 | 142, F. Atzeni, site table of 2026-12-26 |
| C(90,20,3) | 141 | Listed under the author's name, dated 2026-12-27; lower bound 126 | 145, site table of 2026-12-26 |

- **State on the site:** read by the author on 2026-12-28 from screenshots, at about 03:05 local time, for (84,19) at about 04:20, and for (49,14) and (82,19) at about 04:45.
- **Not visible there:** the earlier values and their holders. So the last column keeps the values read earlier, with their dates; the names of the holders were not read, except for (84,19).
- **Date of the comparison:** 2026-12-28, the date of the release.

**C(84,19,3) ≤ 140** of version 1.2.0 is replaced in this version by 138, from list 9c of 2026-12-28. On 2026-12-28 the author read the 140 on the site under the author's name, dated 2026-12-26, with lower bound 120.

## 3. Limits

- An explicit covering proves an upper bound only. None of these values is proven optimal.
- The comparison covers only the sources named above, on the dates given. A source we did not find may have a smaller covering.
- Names of files were read but not checked; neither were the coverings of C. Pyo. Archives that we did not open may hold smaller coverings.
