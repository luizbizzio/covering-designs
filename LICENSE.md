# Licences

These licences cover only the author's own material in this package. Third-party work is not
relicensed; see "Third-party material" at the end of this file.

**Data:** the author's own material in `coverings/` and `seeds/`, the documents (`*.md`), and the JSON files in `docs/` and `verification/results/`. Licensed under Creative Commons Attribution 4.0 International (CC BY 4.0),
https://creativecommons.org/licenses/by/4.0/legalcode; full text in `LICENSES/CC-BY-4.0.txt`.

**Code:** the author's own code in `verification/*.py`. Licensed under the MIT licence; full text in `LICENSES/MIT.txt`
(Copyright (c) 2026 Luiz Bizzio). The other programs and data of versions 1.0.0 and 1.1.0, in
`reproduce/`, `audit/` and `submission/`, keep their licences. They are in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0), not in this version.

## Third-party material

This package redistributes no covering or program of anyone else. It contains two texts of others: the CC BY 4.0 legal code,
and the Contributor Covenant 2.1, adapted in `CODE_OF_CONDUCT.md`. It refers to the following works, which
remain under their own terms. Anyone reusing this package must keep these attributions.

| Work | Use in this package | Its terms |
|---|---|---|
| D. M. Gordon, La Jolla Covering Repository data v1.2.1, doi:10.5281/zenodo.24119701 | covering sizes and lower bounds compared in the documents | CC BY 4.0 |
| V. Korol, covering-design dataset, doi:10.5281/zenodo.25539694 | covering sizes compared in the audit; two of its files verified locally, not redistributed | CC BY 4.0 |
| V. Korol, the same dataset, version 2.0, doi:10.5281/zenodo.25654452 | covering sizes compared in `docs/v1.2.0/NOVELTY_AUDIT.md` and `docs/v1.3.0/NOVELTY_AUDIT.md`; one of its files verified locally, not redistributed | CC BY 4.0 |
| Covering Repository, https://coveringrepository.com | values read by the author: six on 2026-12-23 (`docs/v1.1.0/NOVELTY_AUDIT.md`), others on 2026-12-26 and 2026-12-27 (`docs/v1.2.0/NOVELTY_AUDIT.md`) and on 2026-12-28 (`docs/v1.3.0/NOVELTY_AUDIT.md`) | facts, cited with source and date |
| C. Pyo and M. Yuan, collections of coverings on Zenodo, named in `docs/v1.3.0/NOVELTY_AUDIT.md` | covering sizes compared in the audit; nothing copied | their own terms |
| Public GitHub repositories listed in `docs/v1.1.0/NOVELTY_AUDIT.md` and the later audits | file names and block counts compared in the audit | each repository's own licence; nothing copied |
| xoshiro256** (D. Blackman and S. Vigna) | random number generator in `reproduce/src/cover_state.hpp` of versions 1.0.0 and 1.1.0, reimplemented from the published algorithm; not in this version | reference implementation dedicated to the public domain |
| wls2 (W. van Staden), https://github.com/WynandVStaden/covering-design-records | ideas for the local search; no code taken | MIT; cited in `docs/v1.0.0/REPORT.md` and credited in `docs/v1.2.0/REPORT.md` |
| Creative Commons, CC BY 4.0 legal code (`LICENSES/CC-BY-4.0.txt`) | licence text, unmodified | dedicated to the public domain by Creative Commons (CC0) |
| Contributor Covenant 2.1, https://www.contributor-covenant.org | adapted in `CODE_OF_CONDUCT.md`, with attribution | CC BY 4.0 |
| numpy (BSD-3-Clause), numba (BSD-2-Clause) | runtime dependencies of `reproduce/tools/pg_seeds.py` of versions 1.0.0 and 1.1.0; not redistributed, not needed in this version | their own licences |
