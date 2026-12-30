# Covering Designs

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25555549.svg)](https://doi.org/10.5281/zenodo.25555549)

**Luiz Bizzio**, Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926)
Version 1.3.0, 2026-12-28, DOI [10.5281/zenodo.25708417](https://doi.org/10.5281/zenodo.25708417)

Explicit covering designs with 3-element subsets, each with a file that anyone can check. A (v,k,t) covering design is a
family of k-element subsets (blocks) of a v-set such that every t-element subset lies in at least one block. C(v,k,t) is the
least number of blocks that is possible.

## Current upper bounds, all versions

State of 2026-12-28. It can change on any day.

| Parameters | Lower bound | **Our upper bound** | Best of others | Version |
|---|---:|---:|---|---|
| C(38,11,3) | 63 | [**71**](coverings/C_38_11_3_71.txt) | 72, numaro-tech and l4rp7 | 1.2.0 |
| C(41,12,3) | 62 | [**71**](coverings/C_41_12_3_71.txt) | 72, H. Farahani | 1.2.0 |
| C(45,13,3) | 63 | [**72**](coverings/C_45_13_3_72.txt) | 73, La Jolla data | 1.2.0 |
| C(48,14,3) | 62 | [**71**](coverings/C_48_14_3_71.txt) | 72, F. Atzeni | 1.2.0 |
| C(49,14,3) | 63 | [**73**](coverings/C_49_14_3_73.txt) | 74, Covering Repository | 1.3.0 |
| C(50,14,3) | 68 | [**74**](coverings/C_50_14_3_74.txt) | 76, Covering Repository | 1.3.0 |
| C(56,13,3) | 117 | [**133**](coverings/C_56_13_3_133.txt) | 135, from C(57,13,3) by V. Korol | 1.0.0 |
| C(60,16,3) | 75 | [**80**](coverings/C_60_16_3_80.txt) | 81, Covering Repository | 1.2.0 |
| C(65,15,3) | 117 | [**132**](coverings/C_65_15_3_132.txt) | 137, V. Korol | 1.2.0 |
| C(65,17,3) | 77 | [**82**](coverings/C_65_17_3_82.txt) | 84, La Jolla data | 1.2.0 |
| C(69,15,3) | 138 | [**146**](coverings/C_69_15_3_146.txt) | 148, from C(70,15,3) by V. Korol | 1.0.0 |
| C(71,16,3) | 120 | [**137**](coverings/C_71_16_3_137.txt) | 142, V. Korol | 1.2.0 |
| C(75,17,3) | 120 | [**137**](coverings/C_75_17_3_137.txt) | 138, V. Korol | 1.2.0 |
| C(76,20,3) | 76 | [**81**](coverings/C_76_20_3_81.txt) | 82, Covering Repository and numaro-tech | 1.3.0 |
| C(77,17,3) | 127 | [**139**](coverings/C_77_17_3_139.txt) | 140, V. Korol | 1.2.0 |
| C(77,21,3) | 70 | [**78**](coverings/C_77_21_3_78.txt) | 79, Covering Repository | 1.3.0 |
| C(82,19,3) | 108 | [**133**](coverings/C_82_19_3_133.txt) | 134, a file of ashtonwallen on GitHub | 1.3.0 |
| C(82,22,3) | 71 | [**79**](coverings/C_82_22_3_79.txt) | 80, Covering Repository | 1.3.0 |
| C(83,19,3) | 114 | [**135**](coverings/C_83_19_3_135.txt) | 139, V. Korol | 1.3.0 |
| C(84,19,3) | 120 | [**138**](coverings/C_84_19_3_138.txt) | 142, F. Atzeni | 1.3.0 |
| C(86,22,3) | 83 | [**84**](coverings/C_86_22_3_84.txt) | 85, La Jolla data | 1.2.0 |
| C(90,20,3) | 126 | [**141**](coverings/C_90_20_3_141.txt) | 145, Covering Repository | 1.3.0 |
| C(95,21,3) | 127 | [**143**](coverings/C_95_21_3_143.txt), derived | 145, V. Korol | 1.2.0 |
| C(96,21,3) | 128 | [**143**](coverings/C_96_21_3_143.txt) | 145, V. Korol | 1.2.0 |

- **These are upper bounds. None is proven optimal.** C(86,22,3) is 83 or 84, and which one is open.
- **Derived** means obtained only by deleting points from a covering in this table. C(95,21,3) ≤ 143 follows from C(96,21,3) ≤ 143
  by deleting one point; it is a correct bound but not a separate result. The same rule gives C(89,20,3) ≤ 141 from C(90,20,3) ≤ 141,
  which is not listed as a row.
- **Listed on the [Covering Repository](https://coveringrepository.com):** on 2026-12-28 the author read that all nine bounds of
  version 1.3.0 and C(38,11,3) ≤ 71 are listed under the author's name. For seven of the nine, all but (49,14) and (50,14), the
  author also read the lower bound on the site: it agrees with this table. The names for the
  other rows were read on 2026-12-27 ([`docs/HISTORY.md`](docs/HISTORY.md)); the site lists C(95,21,3) ≤ 143 as a construction
  from (96,21). The upper bounds on the site on 2026-12-28 agree with all 24 rows of this table.
- **Best of others** for the nine rows of version 1.3.0: the values before our submissions, from the site's table of 2026-12-26,
  and for (83,19) from V. Korol's data, version 2.0 (2026-12-26); for (49,14) also the site's export of 2026-12-28; for (82,19) the name of a file of others on GitHub, read on
  2026-12-26, while the site showed 135. The names of
  the holders of these earlier entries on the site were not read, except F. Atzeni for (84,19), read on 2026-12-26. For (49,14) no public source on disk names the
  holder of 74.
- **Lower bounds:** La Jolla data, version 1.2.1, [10.5281/zenodo.24119701](https://doi.org/10.5281/zenodo.24119701), for all
  rows. The Covering Repository showed the same values on 2026-12-28 for the seven rows of version 1.3.0 read there. Those of
  (60,16), (65,17), (69,15), (76,20) and (86,22) are equal to the Schönheim bound.
- **Superseded bounds** of all versions, and who has the better value: [`docs/HISTORY.md`](docs/HISTORY.md).
- **Sources and limits of the comparison:** [`docs/v1.3.0/NOVELTY_AUDIT.md`](docs/v1.3.0/NOVELTY_AUDIT.md) and
  [`docs/v1.2.0/NOVELTY_AUDIT.md`](docs/v1.2.0/NOVELTY_AUDIT.md).

## All contributions

Versions 1.0.0 to 1.3.0 give coverings for 27 parameter sets, each smaller than every value of others found in the novelty
audit of its version. Of these, 24 are the current bounds in the table above, one of them derived, and in 3 others now have a
smaller value. None of the 24 is a tie.

| Parameters | Ours | Version | Better value now | Who |
|---|---:|---|---:|---|
| C(57,13,3) | [137](coverings/C_57_13_3_137.txt), [136](coverings/C_57_13_3_136.txt) | 1.0.0, 1.1.0 | 135 | V. Korol¹ |
| C(58,13,3) | [142](coverings/C_58_13_3_142.txt) | 1.1.0 | 140 | V. Korol¹ |
| C(76,17,3) | [143](coverings/C_76_17_3_143.txt) | 1.1.0 | 139 | V. Korol¹ ² |

¹ V. Korol's data, version 2.0, [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452), 2026-12-26. The Covering
Repository showed the same three values on 2026-12-28. La Jolla data 1.2.1 and the other sources of the novelty audit give no
smaller value.
² The same value, 139, also follows from C(77,17,3) ≤ 139 of version 1.2.0 by deleting one point: a tie, not counted above.

**Exact values:** C(36,12,3) = C(39,13,3) = 40 and C(80,20,3) = C(84,21,3) = 85, from the related note, version 2.2
([10.5281/zenodo.25772396](https://doi.org/10.5281/zenodo.25772396)); see the next section.

**All superseded coverings** of this repository, with the better values and their dates: [`docs/HISTORY.md`](docs/HISTORY.md).

## Related note: exact values

The author's note *Two families of triple covering numbers from PG(3,q)*, version 2.2, Zenodo, 30 December 2026,
[10.5281/zenodo.25772396](https://doi.org/10.5281/zenodo.25772396), proves C(q³+q², q²+q, 3) ≥ q³+q²+q+1 (Theorem 1.1) and
C(q³+q²+q, q²+q+1, 3) ≥ q³+q²+q+1 (Theorem 1.2) for every integer q ≥ 3, with equality for prime powers q. In particular
C(36,12,3) = C(39,13,3) = 40 and C(80,20,3) = C(84,21,3) = 85. In the words of the note: "For every integer q ≥ 4, the lower bound
of Theorem 1.2, with equality for prime powers, is stated in the draft [13] of James Sealtiel, public on GitHub since 21 December 2026
(commit e90bbe2) and so earlier than version 1.0 of this note." Reference [13] of the note is James Sealtiel, *A proposed formula for
triple covering numbers and projective-plane links in Schönheim-tight coverings*, research draft,
[github.com/jamessmath/triple-covering-numbers](https://github.com/jamessmath/triple-covering-numbers).

Both theorems, with the equality for prime powers, have a formal proof in Lean 4. The written proofs were found by an AI system,
and the Lean proof was written by another AI system. **No person has reviewed the proofs yet**, neither the written ones nor the
Lean proof; see the note. All versions of the note: [10.5281/zenodo.25700343](https://doi.org/10.5281/zenodo.25700343). The files of version 2.2, with the Lean project and the check
programs: [covering-papers, folder `triple-coverings-pg3q`](https://github.com/luizbizzio/covering-papers/tree/main/triple-coverings-pg3q).

## Related repositories

- [opencovering](https://github.com/luizbizzio/opencovering): OpenCovering, the search program, published since version 1.0.0; DOI for all versions [10.5281/zenodo.25773349](https://doi.org/10.5281/zenodo.25773349).
- [covering-papers](https://github.com/luizbizzio/covering-papers): the author's papers on covering designs, with their formal
  proofs and check programs.

## Verify

You need only Python 3.8 or later, with no packages. The last command needs `sha256sum`.

    python verification/verify.py 65 15 3 coverings/C_65_15_3_132.txt --blocks 132
    python verification/check_pairs.py 65 15 coverings/C_65_15_3_132.txt
    sha256sum -c SHA256SUMS

The two programs share no code. Each tests every triple with exact integer arithmetic. A file has one block on each line, with
points 1 to v.

## Repeat the searches

- **Versions 1.0.0 and 1.1.0:** the programs are in the [tag v1.1.0, folder `reproduce/`](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce).
- **Versions 1.2.0 and 1.3.0 can be checked, but their searches cannot be repeated from this package.** They were made with a later
  program, called CovSearch in the provenance files: version 0.1.0, and an earlier build for (65,17). **Version 0.1.0 was not
  published itself.** The program is now published as OpenCovering, [opencovering](https://github.com/luizbizzio/opencovering), DOI for all versions [10.5281/zenodo.25773349](https://doi.org/10.5281/zenodo.25773349). (86,22), (45,13), (50,14) and (77,17) need no search: they can be built again from the reports, and
  (95,21) from the file for (96,21).
- **For version 1.3.0:** [`docs/v1.3.0/PROVENANCE.json`](docs/v1.3.0/PROVENANCE.json) gives, for each of the eight searches, the starting
  covering, the arguments of the search and the time it was found, and for each covering its state on the Covering Repository.
  It gives the SHA-256 hashes of the search program and of the files submitted to the Covering Repository. The starting coverings
  are in `seeds/v1.3/`. **Not included:** CovSearch 0.1.0, the submitted files, the search lists and the logs of the runs.
  The search lists and the logs have no hash here.

## Method and credits

- **Method:** planes of PG(3,4) and PG(3,5) with point weights 0, 1 and 2, then weighted local search. C(86,22,3) ≤ 84 was built
  without a search, with a short proof. C(50,14,3) ≤ 74 comes from planes alone, without a search. The other coverings of version
  1.3.0 were found by CovSearch 0.1.0, which was not published itself (see above), in search lists started by the author. No new algorithm is claimed. Details:
  [`docs/v1.3.0/REPORT.md`](docs/v1.3.0/REPORT.md) and [`docs/v1.2.0/REPORT.md`](docs/v1.2.0/REPORT.md).
- **V. Korol:** the idea of using many points of weight 2, from version 2.0 of their data,
  [10.5281/zenodo.25654452](https://doi.org/10.5281/zenodo.25654452).
- **W. van Staden:** the local search follows ideas of
  [wls2](https://github.com/WynandVStaden/covering-design-records).
- **D. M. Gordon:** the La Jolla data, [10.5281/zenodo.24119701](https://doi.org/10.5281/zenodo.24119701).

## Cite

Use [`CITATION.cff`](CITATION.cff), which GitHub shows as "Cite this repository". The concept DOI
[10.5281/zenodo.25555549](https://doi.org/10.5281/zenodo.25555549) stands for all versions.

**Versions 1.0.0, 1.1.0 and 1.2.0 are unchanged in their tags and on Zenodo:**
[10.5281/zenodo.25555550](https://doi.org/10.5281/zenodo.25555550),
[10.5281/zenodo.25577454](https://doi.org/10.5281/zenodo.25577454) and
[10.5281/zenodo.25676851](https://doi.org/10.5281/zenodo.25676851).
The folders `reproduce/`, `submission/` and `audit/` of versions 1.0.0 and 1.1.0 are only in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0).

## Files

| Path | Content |
|---|---|
| `coverings/`, `seeds/` | the coverings, and the starting coverings of the searches (`seeds/v1.3/` for version 1.3.0; C(50,14,3) ≤ 74 needs none) |
| `verification/` | the two checkers, and the JSON reports of `verify.py` |
| `docs/` | history, and for each version: report, novelty audit, provenance. Versions 1.0.0 and 1.1.0 share the audit and provenance in `docs/v1.1.0/` |

## Author and tools

**Luiz Bizzio** started and directs this project: chose its goals, set or approved the searches of every version, submitted every
record, and is responsible for what is published. All searches ran on the author's personal computer.

**AI tools used:** Claude Opus 5.6, Claude Opus 5.5, Astra 6.3 and GPT-6.2 Sol. Under the author's direction, Claude wrote most of
the programs, proofs and texts. The others helped with the first investigation, reviews and checks. Details:
[`AI_DISCLOSURE.md`](AI_DISCLOSURE.md).

**Every covering can be checked by anyone** with the two programs in this repository. AI systems reviewed the proofs and documents.
No person has reviewed them, and there has been no peer review.

## Licence and contributing

Coverings, seeds and documents: [CC BY 4.0](LICENSES/CC-BY-4.0.txt). Code: [MIT](LICENSES/MIT.txt). Third-party works are cited, not
relicensed: [`LICENSE.md`](LICENSE.md). To contribute, see [`CONTRIBUTING.md`](CONTRIBUTING.md) and the
[Code of Conduct](CODE_OF_CONDUCT.md). To report a software vulnerability, see [`SECURITY.md`](SECURITY.md).
