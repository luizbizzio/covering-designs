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
