# Novelty audit, 2026-12-23

**Question:** does any public source give a covering at least as good as ours, directly or by
monotonicity?

**Monotonicity:** C(v,k,3) ≤ C(v′,k′,3) whenever v′ ≥ v and k′ ≤ k. A bound for any such cell
therefore counts against ours. `audit/novelty_audit.py` takes the minimum over all such cells and all
sources below. Its output is `audit/novelty_audit.json`.

## Outcome

Six candidates were sent for the audit, after the user compared them with coveringrepository.com.
Four remain novel.

| Candidate | Best other value, direct or implied | Verdict |
|---|---|---|
| C(56,13,3) ≤ 133 | 136 | **novel** |
| C(57,13,3) ≤ 137 | 142 | **novel** |
| C(69,15,3) ≤ 146 | 148, via C(70,15,3) ≤ 148 (Korol 2026-12-22); 149 listed directly | **novel** |
| C(75,17,3) ≤ 142 | 143 | **novel** |
| C(68,15,3) ≤ 145 | 144 (Korol 2026-12-22; file checked valid here) | superseded, not included |
| C(70,15,3) ≤ 148 | 148 (Korol 2026-12-22; file checked valid here) | tie with earlier publication, not included |

## Sources checked

| Source | Date read | What was checked | Limitation |
|---|---|---|---|
| coveringrepository.com | 2026-12-23 | Current values for the six cells, relayed by the author, who reports consulting the live site with GPT-6.2 Sol (`audit/user_reported_coveringrepository_2026-12-23.json`) | Automated access is blocked by Cloudflare. Only those six cells were read live, so neighbouring cells used for implied bounds come from the 16 Nov copy and from Korol's 22 Dec snapshot columns. |
| Copy of coveringrepository.com in quantavane-benchmark `cells.jsonl` | 2026-11-16 | All t = 3 cells | Five weeks old |
| La Jolla Covering Repository v1.2.1 (Zenodo 10.5281/zenodo.24119701) | frozen March 2026 | All t = 3 cells, lower bounds, history | Frozen; superseded by coveringrepository.com |
| Korol dataset, Zenodo 10.5281/zenodo.25539694 | published 2026-12-22 | `records.csv` (2571 coverings, including previous-best values from coveringrepository.com on 2026-12-22); its two relevant t = 3 files were downloaded and verified | 419 MB archive; only the index, `records.csv` and the two files were read, by HTTP range requests |
| Zenodo search | 2026-12-23 | 338 records matching "covering design(s)", "covering repository" and related queries; titles, descriptions and file names scanned for the six parameter sets; file indexes of 13 covering archives read | Archives under 64 KB could not be indexed by range request. Every one of those is a release of a GitHub repository that was cloned and scanned in full. One 7 GB archive of lower-bound certificates was indexed only. |
| Zenodo 10.5281/zenodo.25244321 (S. Ahmed, 2026-12-16) | 2026-12-23 | The relevant design files | Byte-identical to codeNinja62's repository files (136, 142, 160, 145 blocks) |
| GitHub: 37 covering-design repositories, namely the relevant hits of repository searches for pushes since 2026-11-01 plus those cloned earlier | 2026-12-23 (HEAD commits in `audit/github_repos_commits.txt`) | 428 covering files whose names encode a relevant (v,k,3), all counted; every file at or below a candidate was verified. Text search for the parameter strings. | GitHub code search hit its rate limit after 10 of 12 queries. A repository (OFCode-dev/covering-design-bounds) that the web search reported as claiming C(57,13,3) ≤ 140 returns 404; 140 > 137 in any case. |
| arXiv | 2026-12-23 | 60 newest math.CO papers with "covering" in the title; abstracts scanned | No covering-design paper among them touches these cells. Full texts not read. |
| Web search (several engines through the assistant's search tool) | 2026-12-23 | Exact strings such as "C(57,13,3)" and recent covering-design preprints | Only repositories already covered above |

## Final live check, 2026-12-23

The live site was read directly in a browser on 2026-12-23 (`audit/live_check_2026-12-23.json`):

| Cell | Blocks | Lower bound on the site |
|---|---:|---:|
| C(56,13,3) | 136 | 117 |
| C(57,13,3) | 142 | 119 |
| C(58,13,3) | 146 | 130 |
| C(69,15,3) | 149 | 138 |
| C(70,15,3) | 151 | 140 |
| C(75,17,3) | 143 | 120 |
| C(76,17,3) | 144 | 126 |

All four results remain below these values. Note the site's lower bound of 130 for C(58,13,3).

## Residual risk

- A result posted to coveringrepository.com for one of the four cells, or a neighbouring cell
  (v′ ≥ v, k′ ≤ k), after the user read it on 2026-12-23.
- A result in a source not indexed above: journals behind paywalls, private communications, or files
  without parameters in their names.

Re-check the four cells on the day of submission, together with the nearest cell that implies a bound
on each:

| Candidate | Nearest implying cell | Its best known value |
|---|---|---:|
| C(56,13,3) ≤ 133 | C(57,13,3) | 142 (public; our own 137 aside) |
| C(57,13,3) ≤ 137 | C(58,13,3) | 143 (Korol) |
| C(69,15,3) ≤ 146 | C(70,15,3) | 148 (Korol) |
| C(75,17,3) ≤ 142 | C(76,17,3) | 145 (16 Nov copy) |

## Version 1.1.0 audit, 2026-12-23

**Question:** the same as above, for the best coverings of 13 cells from the phase-2 experiments.

**Rules applied:**

- monotonicity;
- C(v+1,k+1,3) ≤ C(v,k,3), adding one point to every block.

`audit/novelty_audit_v1.1.json` is the machine-readable copy.

**Covering Repository values.** The author read the cells on the live site on 2026-12-23 and gave them to the
assistant. The assistant did not read these cells itself.

**Sources outside the Covering Repository:**

- everything listed above for version 1.0.0;
- a GitHub code search on 2026-12-23 for each of the 13 cells;
- numaro-tech/numaro-results, `covering-designs-la-jolla/dec2026`, commit f520c88, results committed on
  2026-12-21. This repository was not known when version 1.0.0 was audited, and it was found by that code
  search.
  - **Licence:** none stated. Its three relevant files were therefore verified here with both checkers
    (all valid), but they are not redistributed. Their SHA-256 hashes are in the JSON file.

| Covering | Ours | Covering Repository (upper / lower) | Best outside it | Best public | Difference | Classification |
|---|---:|---:|---|---:|---:|---|
| C(57,13,3) | 136 | 137 / 119 | — | 137 (ours, v1.0.0) | −1 | **novel**, included |
| C(58,13,3) | 142 | 146 / 130 | 143 (Korol, 2026-12-22) | 143 | −1 | **novel**, included |
| C(65,17,3) | 83 | 84 / 77 | — | 84 | −1 | **novel**, included |
| C(75,17,3) | 141 | 142 / 120 | — | 142 (ours, v1.0.0) | −1 | **novel**, included |
| C(76,17,3) | 143 | 144 / 126 | — | 144 (F. Atzeni) | −1 | **novel**, included |
| C(67,15,3) | 142 | 143 / 126 | 142 (numaro-tech, 2026-12-21) | 142 | 0 | tie with an earlier result; not included |
| C(37,11,3) | 68 | 68 / 58 | — | 68 | 0 | tie; not included |
| C(46,13,3) | 76 | 76 / 64 | — | 76 | 0 | tie; not included |
| C(49,14,3) | 74 | 74 / 63 | — | 74 | 0 | tie; not included |
| C(55,15,3) | 78 | 78 / 74 | — | 78 | 0 | tie; not included |
| C(60,16,3) | 81 | 81 / 75 | — | 81 | 0 | tie; not included |
| C(82,18,3) | 147 | 147 / 128 | 145 (numaro-tech) | 145 | +2 | worse; not included |
| C(83,18,3) | 149 | 148 / 134 | 147 (numaro-tech) | 147 | +2 | worse; not included |

**Results:**

- **No implied improvements.** None of the five improves another cell under either rule, against any of
  these sources.
- **C(58,13,3).** Korol's 143 is read from his `records.csv`. His file was not verified here, but this does
  not change the verdict, because 142 < 143.
- **C(67,15,3) ≤ 142.** It would improve the Covering Repository by one block. It is not claimed, because the
  same value was public two days earlier.

### Residual risk and checks before submission

The residual risks are the same as for version 1.0.0. Re-check the five cells on the live site on the day of
submission, together with the two nearest implying cells of each: (v+1,k) by monotonicity and (v−1,k−1) by
adding a point.

Values marked "local" come from the sources above. They were not read live.

| Candidate | (v+1,k): best known | (v−1,k−1): best known |
|---|---|---|
| C(57,13,3) ≤ 136 | C(58,13,3): 142 (ours, this version); 143 otherwise | C(56,12,3): 167 (local) |
| C(58,13,3) ≤ 142 | C(59,13,3): 161 (local) | C(57,12,3): 175 (local) |
| C(65,17,3) ≤ 83 | C(66,17,3): 85 (local) | C(64,16,3): **84** (local), only one block above |
| C(75,17,3) ≤ 141 | C(76,17,3): 143 (ours, this version); 144 otherwise | C(74,16,3): 147 (local) |
| C(76,17,3) ≤ 143 | C(77,17,3): 145 (local) | C(75,16,3): 148 (local) |

### Live re-check before submission, 2026-12-23

The author read the five cells on the live site again, together with C(64,16,3), and gave the values to the
assistant. The assistant did not read the site itself.

| Cell | Upper | Lower | Change since the first check |
|---|---:|---:|---|
| C(57,13,3) | 137 | 119 | none |
| C(58,13,3) | 146 | 130 | none |
| C(65,17,3) | 84 | 77 | none |
| C(75,17,3) | 142 | 120 | none |
| C(76,17,3) | 144 | 126 | none |
| C(64,16,3) | 84 | 84 | first read live |

**C(64,16,3) = 84 exactly:** its upper and lower bounds coincide. C(65,17,3) ≤ C(64,16,3) therefore gives
only 84, and C(65,17,3) ≤ 83 stands.

**Not re-read live:** the other implying cells. Their known values leave a margin of at least two blocks:

- C(77,17,3): 145, against our 143;
- C(66,17,3): 85, against our 83;
- the rest: 147 or more.

The values are recorded in `audit/novelty_audit_v1.1.json`, under `live_recheck_before_submission`.

### Outcome of the submission, 2026-12-23

The author submitted the five coverings through WSV on 2026-12-23. WSV accepted all five, and the site lists
each as the record of its cell. The entries are in `submission/covering_repository/SUBMISSION.md` and in
`audit/novelty_audit_v1.1.json`, under `submission_outcome`. This is the author's report; the assistant did not
read the site.

**Source attribution.** No covering by anyone else was used to build the five. Every seed and intermediate,
including the source covering C(77,17,3) ≤ 145 and the intermediate C(76,17,3) ≤ 144, is generated from nothing
by `reproduce/reproduce_v1_1.py`; the packaged copies are used only for comparison. The two intermediates tie
the best known values of their cells and are not claimed. The previous bounds are credited as follows:

| Cell | Previous bound | Credited to |
|---|---:|---|
| C(57,13,3) | 137 | Luiz Bizzio (v1.0.0 of this package) |
| C(58,13,3) | 143; 146 on the Covering Repository | V. Korol, Zenodo 10.5281/zenodo.25539694 (2026-12-22) |
| C(65,17,3) | 84 | LJCR (La Jolla Covering Repository), as credited in the Covering Repository history of the cell |
| C(75,17,3) | 142 | Luiz Bizzio (v1.0.0 of this package) |
| C(76,17,3) | 144 | F. Atzeni, on the Covering Repository |
