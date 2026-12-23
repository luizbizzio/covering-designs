# Licence review

| Item | Origin | Third-party material | Proposed licence |
|---|---|---|---|
| `coverings/`, `seeds/`, `submission/covering_repository/` | computed by our programs from PG(3,5) | none: no repository covering was used as input | CC BY 4.0 |
| `reproduce/src/` (C++20) | written for this project | none copied. xoshiro256** is reimplemented from the published algorithm (Blackman and Vigna, reference code public domain). The search follows ideas, not code, of wls2. | MIT |
| `reproduce/tools/pg_seeds.py`, `verification/*.py`, `audit/novelty_audit.py` | written for this project | none. Runtime dependencies: numpy (BSD-3-Clause) and numba (BSD-2-Clause), not redistributed | MIT |
| `audit/user_reported_coveringrepository_2026-12-23.json` | six numbers read from coveringrepository.com | facts (bounds), with source and date | CC BY 4.0 for the file; the facts belong to no one |
| `audit/novelty_audit.json` | output of the audit | covering sizes from LJCR (CC BY 4.0), the Covering Repository, Korol (CC BY 4.0) and public GitHub repositories; file paths and sizes only | CC BY 4.0, with those sources credited in `NOVELTY_AUDIT.md` |

**Not included:** any covering file by other authors. Korol's two verified files and the LJCR data
stay in the local audit folder and are cited, not redistributed.

**Compatibility:**

- CC BY 4.0 matches the LJCR dataset and Korol's dataset, which are the nearest comparable releases.
- MIT is compatible with BSD dependencies.
- Zenodo accepts both licences. GitHub shows a single licence file, so `LICENSE.md` explains the split.

**Decision:** approved by the author on 2026-12-23. CC BY 4.0 applies to the author's own data and
MIT to the author's own code, on condition that third-party licences and attributions are respected.
They are listed in `LICENSE.md`, "Third-party material".
