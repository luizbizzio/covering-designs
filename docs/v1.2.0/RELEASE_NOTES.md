Version 1.2.0: explicit covering designs for fifteen parameter sets, below the best upper bounds of other authors that we found in public sources on 2026-12-26 and 2026-12-27:

- C(38,11,3) ≤ 71 (previously 72)
- C(41,12,3) ≤ 71 (previously 72)
- C(48,14,3) ≤ 71 (previously 72)
- C(84,19,3) ≤ 140 (previously 142)
- C(65,17,3) ≤ 82 (previously 84 by other authors, 83 in version 1.1.0)
- C(86,22,3) ≤ 84 (previously 85). With the known lower bound, C(86,22,3) is 83 or 84. Which one is open
- C(50,14,3) ≤ 75 (previously 76)
- C(71,16,3) ≤ 137 (previously 142)
- C(45,13,3) ≤ 72 (previously 73)
- C(60,16,3) ≤ 80 (previously 81)
- C(65,15,3) ≤ 132 (previously 137)
- C(77,17,3) ≤ 139 (previously 140)
- C(75,17,3) ≤ 137 (previously 138)
- C(96,21,3) ≤ 143 (previously 145)
- C(95,21,3) ≤ 143 (previously 145). It follows from C(96,21,3) ≤ 143 by deleting one point

These are upper bounds. None is proven optimal. The author submitted all fifteen to the [Covering Repository](https://coveringrepository.com). On 2026-12-27 the author read there that they are listed as records under the author's name.

**Correction of the status of older entries.** These bounds of versions 1.0.0 and 1.1.0 are no longer the best known:

- C(57,13,3) ≤ 136: V. Korol has 135
- C(58,13,3) ≤ 142: F. Atzeni has 141, V. Korol has 140
- C(75,17,3) ≤ 141: V. Korol has 138, and the author has 137, in this version
- C(76,17,3) ≤ 143: V. Korol has 139. The same value follows from C(77,17,3) ≤ 139 of this version
- C(65,17,3) ≤ 83: the author has 82, in this version

V. Korol's values are in version 2.0 of their dataset, doi:10.5281/zenodo.25654452.

**Method:** C(86,22,3) ≤ 84 is a construction by hand, with a short proof in `docs/v1.2.0/REPORT.md`. C(45,13,3) ≤ 72, C(50,14,3) ≤ 75 and C(77,17,3) ≤ 139 come from planes alone, with many points of weight 2, an idea of V. Korol. C(60,16,3) ≤ 80 comes from such planes by a search of less than a second, C(71,16,3) ≤ 137 by a search of about one minute, and C(65,15,3) ≤ 132 by a search of about three minutes. C(75,17,3) ≤ 137 comes from the planes of the (77,17) weighting with two points less, by a search of about six seconds, and C(96,21,3) ≤ 143 from its own planes by a search of about five seconds. The others come from planes of PG(3,4) and PG(3,5) with point weights 0, 1 and 2, then weighted local search. The search follows ideas of wls2 by W. van Staden. No new algorithm is claimed.

**Not included:** the program that found the coverings by search. It stays private, by decision of the author. Each covering can be checked with the two programs in `verification/`, but the searches of this version cannot be repeated from the package.

**No longer in the package:** `reproduce/`, `submission/`, `audit/` and `LICENSE_REVIEW.md`. The programs that repeat versions 1.0.0 and 1.1.0, and these files, are in the [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0) and on Zenodo. The reports are now in `docs/`.

The coverings, seeds, verifiers and verifier output of versions 1.0.0 and 1.1.0 are unchanged.
