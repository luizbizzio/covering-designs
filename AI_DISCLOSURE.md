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
and weighted local search are established techniques; see `REPORT.md`. The contribution is the four
explicit coverings.
