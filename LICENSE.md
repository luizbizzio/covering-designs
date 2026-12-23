# Licences

These licences cover only the author's own material in this package. Third-party work is not
relicensed; see "Third-party material" at the end of this file.

**Data:** the author's own material in `coverings/`, `seeds/`, `submission/covering_repository/` and `audit/*.json`,
and the documents (`*.md`). Licensed under Creative Commons Attribution 4.0 International (CC BY 4.0),
https://creativecommons.org/licenses/by/4.0/legalcode; full text in `LICENSES/CC-BY-4.0.txt`.

**Code:** the author's own code in `reproduce/`, `verification/*.py`, `audit/*.py` and
`submission/*.py`. Licensed under the MIT licence; full text in `LICENSES/MIT.txt`
(Copyright (c) 2026 Luiz Bizzio).

## Third-party material

This package redistributes no file written by anyone else. It refers to the following works, which
remain under their own terms. Anyone reusing this package must keep these attributions.

| Work | Use in this package | Its terms |
|---|---|---|
| D. M. Gordon, La Jolla Covering Repository data v1.2.1, doi:10.5281/zenodo.24119701 | covering sizes and lower bounds compared in `audit/novelty_audit.json` and the documents | CC BY 4.0 |
| V. Korol, covering-design dataset, doi:10.5281/zenodo.25539694 | covering sizes compared in the audit; two of its files verified locally, not redistributed | CC BY 4.0 |
| Covering Repository, https://coveringrepository.com | six current values read by the author on 2026-12-23 (`audit/user_reported_coveringrepository_2026-12-23.json`) | facts, cited with source and date |
| Public GitHub repositories listed in `NOVELTY_AUDIT.md` | file names and block counts compared in the audit | each repository's own licence; nothing copied |
| xoshiro256** (D. Blackman and S. Vigna) | random number generator in `reproduce/src/cover_state.hpp`, reimplemented from the published algorithm | reference implementation dedicated to the public domain |
| wls2 (W. van Staden) | ideas for the local search; no code taken | cited in `REPORT.md` |
| Creative Commons, CC BY 4.0 legal code (`LICENSES/CC-BY-4.0.txt`) | licence text, unmodified | dedicated to the public domain by Creative Commons (CC0) |
| numpy (BSD-3-Clause), numba (BSD-2-Clause) | runtime dependencies of `reproduce/tools/pg_seeds.py`; not redistributed | their own licences |
