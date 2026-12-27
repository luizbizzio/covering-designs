Version 1.1.0: five further explicit covering designs, each one block below the best upper bound
publicly known on 2026-12-23:

- C(57,13,3) ≤ 136 (previously 137, version 1.0.0 of this package)
- C(58,13,3) ≤ 142 (previously 143, V. Korol; 146 on the Covering Repository)
- C(65,17,3) ≤ 83 (previously 84, LJCR)
- C(75,17,3) ≤ 141 (previously 142, version 1.0.0 of this package)
- C(76,17,3) ≤ 143 (previously 144)

These are upper bounds; none is proven optimal. All five were published on the Covering Repository on
2026-12-23 under the author's name (https://coveringrepository.com/history.aspx?id=111598, https://coveringrepository.com/history.aspx?id=111599,
https://coveringrepository.com/history.aspx?id=111940, https://coveringrepository.com/history.aspx?id=111950, https://coveringrepository.com/history.aspx?id=111951).

Constructions:

- weighted PG(3,5) and PG(3,4) plane seeds;
- point deletion from a C(77,17,3) ≤ 145 covering;
- weighted local search, with the unchanged version 1.0.0 program.

Added in this version:

- the five coverings, in plain form and in Covering Repository format;
- every seed and intermediate covering (`seeds/v1.1/`);
- `reproduce/reproduce_v1_1.py`, a step-limited, byte-exact reproduction;
- verifier output, provenance, a novelty audit and an AI disclosure for this version (`docs/v1.1.0/REPORT.md`).

The coverings, seeds, verifier output and code of version 1.0.0 are unchanged; its documents gain sections for
this version. The two superseded coverings, C(57,13,3) ≤ 137 and C(75,17,3) ≤ 142, stay in the package.
