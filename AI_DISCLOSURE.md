# Use of AI tools

## Author

**Luiz Bizzio** (Independent Researcher, ORCID 0009-0007-3653-0926):

- directed the project and selected its research objectives;
- supervised the computational investigation;
- is responsible for reviewing and approving the final publication.

## AI contributions

Sources for each entry:

- The two Claude entries come from the Claude Code session transcript of 2026-12-23. It records which
  model made each tool call; times are UTC.
- The Astra and GPT-6.2 Sol entries are as stated by the author. They took place outside that
  session and cannot be checked from its records.

**Astra 6.3** (as stated by the author): conducted the initial scientific investigation, literature
review, identification of research opportunities, mathematical analysis, and preparation of the
technical implementation specification. These are the project documents `Research.md` and
`Specification.md`, which are not part of this package.

**Claude Opus 5.6** (Anthropic), used through Claude Code, 03:45–04:34:

- Read the research documents, checked the published record for C(61,14,3), downloaded the reference
  coverings, and validated them.
- Wrote the independent verifier `verification/verify.py`.
- Wrote the search program in `reproduce/src/` (`cover_state.hpp`, `repair.hpp`, `main.cpp`) and its
  `CMakeLists.txt`.
- Wrote the test suite and benchmarks, and chose the weight rule used by the search (`--local-min 1
  --wcap 8`).
- Wrote the PG(3,5) seed generator `reproduce/tools/pg_seeds.py`, including the annealing of point
  weights and the reward for weight-2 points.
- Built the binary that later found the four coverings (build stamp "Dec 23 2026 05:18:34", local
  time). At the start of the second research stage it archived the project state; `reproduce/src` is
  taken from that archive.
- At 04:38 a safeguard fallback recorded in the transcript ("model_refusal_fallback") moved the
  session to Claude Opus 5.5.

**Claude Opus 5.5** (Anthropic), used through Claude Code, from 04:39:

- Wrote the screening tools (`tools/public_table.py`, `tools/pg_screen.py`; not in this package).
- Added GF(4) and GF(8) arithmetic to `pg_seeds.py`. This is not used for q = 5.
- Ran the PG(3,4)/PG(3,5) screen over 251 parameter sets that found the 15 candidates, among them the
  four coverings published here. It used Opus 5.6's archived binary.
- Verified and archived the candidates.
- Added an exact-repair module to the search program. It was not used for these results and is not
  in this package.
- After the author's check of the live repository:
  - ran the novelty audit (`audit/`), which removed C(68,15,3) and C(70,15,3);
  - reproduced the four coverings byte for byte, from the archived binary and from a fresh build of
    the source;
  - wrote the second verifier `verification/check_pairs.py`, the reproduction scripts, the documents
    in this package, its metadata and the submission material.

**GPT-6.2 Sol** (OpenAI), used through ChatGPT (as stated by the author):

- consulted the live Covering Repository;
- independently validated all 17 downloaded reference coverings;
- verified all 15 candidate constructions using two exhaustive mathematical verification methods,
  without relying on the project's verification software.

The outputs of these checks are not included in this package.

## What this does and does not establish

**Correctness:** no claim in this package rests on trusting any AI tool. Each covering is a plain list
of blocks. Anyone can check it exhaustively with the two included programs, which were written in
different sessions by different models and share no code, or with a program of their own.

**Originality:** no originality is claimed for the methods. The plane construction in projective space
and weighted local search are established techniques; see `docs/v1.0.0/REPORT.md`. The contribution is the four
explicit coverings.

## Version 1.1.0

Source: the Claude Code session transcript of 2026-12-23. The author directed every stage, and also:

- approved each computational campaign and its duration;
- read the Covering Repository values on the live site;
- submitted the five coverings through WSV and reported the published entries;
- authorised the reproduction runs and the preparation of this version.

**Claude Opus 5.5** (Anthropic), used through Claude Code:

- **Experiments.** Designed and ran the two phase-2 campaigns. It wrote their scripts, which are not in this
  package, including:
  - the tabu repair of weightings;
  - the point-deletion jobs;
  - the search-setting variants.
- **Verification.** Verified every candidate with both checkers.
- **Novelty audit.** Carried out the audit, including the GitHub code search that found the numaro-tech
  results. That search reclassified C(67,15,3) ≤ 142 as a tie.
- **Reproduction.** Wrote `reproduce/reproduce_v1_1.py` and ran it with three engines.
- **Package.** Wrote the documents, provenance, metadata and Covering Repository files of this version.

**Code reused unchanged from version 1.0.0:**

- the search program and the seed generator, written by Claude Opus 5.6;
- the two verifiers, written by Claude Opus 5.6 and Claude Opus 5.5.

The search program was modified for the phase-2 experiments: the exact repair was taken out of the main loop,
and near-coverings are saved. That build found four of the five coverings. The package does not include it,
because the unchanged v1.0.0 program reproduces all five byte for byte.

**No other AI tool took part in version 1.1.0.**

**Correctness and originality:** the statements of the previous section apply unchanged. Each covering can be
checked directly, and no new method is claimed.

## Version 1.2.0

**The author, Luiz Bizzio:**

- chose the parameter sets, approved the lists of searches and started the runs;
- read the values of the Covering Repository on the site;
- submitted all fifteen coverings to the Covering Repository between 2026-12-23 and 2026-12-27, and read there on 2026-12-27 that they are listed as records;
- decided that the search program stays private;
- decides on this release and is responsible for it.

**AI systems, by role.** Model names come from the session records of the tool, or from the project records named here as "recorded".

| Role | System |
|---|---|
| CovSearch 0.1.0, the program that found the coverings: first engine and later versions | Claude Opus 5.6 and Claude Opus 5.5 (Anthropic), as recorded. The records do not separate every part |
| CovSearch 0.1.0: changes from the imported engine to version 0.1.0, tests, search queue | Claude Opus 5.6 |
| Generator of the weightings with a fixed number of points of weight 2 | Claude Opus 5.5, as recorded |
| Choice and preparation of the starting coverings and of the searches, for the author's approval | Claude Opus 5.6, with the AI reviewer of the project, Claude Opus 5.6 in a separate session, as reported by the author |
| Construction by hand and proof of C(86,22,3) ≤ 84 | Claude Opus 5.5, as recorded. Another AI system, recorded as Codex, checked the proof and built the blocks again |
| (45,13), (50,14), (60,16), (65,15), (71,16) and (77,17): choice of the parameters by counting, tests of the generator, construction from planes, preparation of searches | Claude Opus 5.6. A second AI reviewer checked the coverings with a separate count and both verifiers |
| The program that runs the searches one after another, and the searches that found C(65,15,3) ≤ 132 and C(75,17,3) ≤ 137; the starts for (75,17) from the (77,17) weighting | Claude Opus 5.6. The AI reviewer checked both coverings with a separate count and both verifiers |
| Longer run of the unchanged generator, which gave the starts of C(71,16,3) ≤ 137 and C(96,21,3) ≤ 143 | Claude Opus 5.5 prepared and started it, as recorded; Claude Opus 5.6 read the results |
| Preparation of the searches that found C(71,16,3) ≤ 137 and C(96,21,3) ≤ 143 | Claude Opus 5.6. The author started them. The AI reviewer checked both coverings, and the one for (95,21), with a separate count and both verifiers |
| Deletion of one point for C(95,21,3) ≤ 143 | Proposed by Claude Opus 5.6, with a list of neighbouring parameters. The AI reviewer, Claude Opus 5.6 in a separate session, wrote the file, as reported by the author |
| C(65,17,3) ≤ 82: speed test of an earlier build of the program, in which it was found | Claude Opus 5.6, as recorded in the report of that stage |
| Technical review of the program | Astra 6.3, as reported by the author, and the AI reviewer of the project, Claude Opus 5.6 |
| Comparison with other public sources, verification runs, drafts of the documents of this version | Claude Opus 5.6 |
| Additions of 2026-12-27 to the documents: C(65,15,3) ≤ 132, C(75,17,3) ≤ 137, the times of their searches, the dates of the entries and the names of the reviewers | Claude Opus 5.5, from 01:19 UTC on, as recorded in the session records of the tool |
| Last comparison with public sources, new layout of the repository with its short README and `docs/HISTORY.md`, addition of the coverings for (71,16), (95,21) and (96,21), shorter report, removal of `reproduce/`, `submission/`, the audit data and the licence review by the author's decision, checks of the package | Claude Opus 5.6 |

**The folders `reproduce/`, `audit/` and the submission material,** named in the sections above, are not in version 1.2.0. They are in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0).

**The weighted local search follows ideas of wls2 by W. van Staden.** That is the work of a person, not of an AI system of this project. See `docs/v1.2.0/REPORT.md`.

**No human review.** The reviews above were made by AI systems. They are not peer review.

**Correctness** does not rest on any of these systems. Each covering can be checked with the two programs in `verification/`, or with a program of your own.
