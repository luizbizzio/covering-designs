Version 1.3.0: explicit covering designs for nine parameter sets, below the best upper bounds of other authors that we found in public sources up to 2026-12-28:

- C(49,14,3) ≤ 73 (previously 74)
- C(50,14,3) ≤ 74 (previously 76 by other authors, 75 in version 1.2.0)
- C(76,20,3) ≤ 81 (previously 82)
- C(77,21,3) ≤ 78 (previously 79)
- C(82,19,3) ≤ 133 (previously 134)
- C(82,22,3) ≤ 79 (previously 80)
- C(83,19,3) ≤ 135 (previously 139)
- C(84,19,3) ≤ 138 (previously 142 by other authors, 140 in version 1.2.0)
- C(90,20,3) ≤ 141 (previously 145)

These are upper bounds. None is proven optimal. Each covering is checked by the two programs in `verification/`. The author submitted them to the [Covering Repository](https://coveringrepository.com). On 2026-12-28 the author read that all nine are listed there under the author's name.

**Derived values.** A value obtained only by deleting points from another covering is marked as derived and is not counted as a separate result:
- C(95,21,3) ≤ 143 of version 1.2.0 follows from C(96,21,3) ≤ 143 by deleting one point. The README now marks it as derived.
- C(89,20,3) ≤ 141 follows in the same way from C(90,20,3) ≤ 141. It has no file and no row.

**Correction to version 1.2.0.** Version 1.2.0 counted C(95,21,3) ≤ 143 among its 15 new parameter sets, and its README said that all 17 current bounds were listed as records under the author's name. For (95,21) this was not correct. On 2026-12-27 the author saw that the Covering Repository lists C(95,21,3) ≤ 143 as a simple construction from (96,21), not under the author's name. The covering itself is valid, and its file stays in `coverings/`. Version 1.2.0 is not changed; this note and `docs/HISTORY.md` record the correction.

**None of C(82,19,3) ≤ 133, C(83,19,3) ≤ 135 and C(84,19,3) ≤ 138 follows from another of the three by deleting points.** They are close, but exact counting shows that deleting one or two points from the larger ones leaves no block that can be left out.

**Superseded:** C(50,14,3) ≤ 75 and C(84,19,3) ≤ 140 of version 1.2.0. Their files stay in `coverings/`.

**Method:**
- C(50,14,3) ≤ 74 comes from planes alone, without a search.
- The other eight were found by the private search program of version 1.2.0, in search lists started by the author. Details are in `docs/v1.3.0/REPORT.md`.
- The search for C(83,19,3) ≤ 135 started from a covering with 138 blocks made from the planes of a weighting of PG(3,5), without a search: the planes were joined, and an integer program then left out blocks that were not needed. The weighting was made by a generator written by Astra 6.3, in a screen of weightings run by Claude Opus 5.5 at the author's request; Claude Opus 5.5 also wrote the joining program. The covering with 138 blocks was submitted by the author on 2026-12-28 and replaced on the same day. It is included as the starting covering `seeds/v1.3/83_19_138_planes_m24_2884518446.txt`, but it is not a separate result.
- The search for C(49,14,3) ≤ 73 started from the 84 planes with at least three labels of a weighting of PG(3,4) with 11 points of weight 2; the 85th plane has two. The weighting was made by a generator written by Astra 6.3, in the third part of the screen of weightings run by Claude Opus 5.5 at the author's request.
- The search for C(82,19,3) ≤ 133 started from a state of an earlier search, with 133 blocks and 4 uncovered triples, completed into a covering with 136 blocks. That earlier search began from C(83,19,3) ≤ 135 with one point deleted. Claude Opus 5.5 made these starts.
- The search for C(84,19,3) ≤ 138 started from C(83,19,3) ≤ 135 with one point added: the 135 blocks, and 38 blocks that contain the new point, chosen so that every pair of the old points lies in one of them. Claude Opus 5.5 made this start.
- **Provenance:** `docs/v1.3.0/PROVENANCE.json` names, for each covering, its start, the arguments of the search and the state on the site. The starting covering of each search is in `seeds/v1.3/`.
- No new algorithm is claimed.

**Related note:** L. Bizzio, *Two families of triple covering numbers from PG(3,q)*, version 2.0, Zenodo, 2026-12-28, doi:10.5281/zenodo.25701919. It proves C(q³+q², q²+q, 3) = C(q³+q²+q, q²+q+1, 3) = q³+q²+q+1 for prime powers q ≥ 3. Its proofs were found by an AI system and have not been reviewed by a person.

**Not included:** the search program. It stays private, by decision of the author. The searches of this version cannot be repeated from the package.

The coverings, seeds, verifiers and verifier output of versions 1.0.0, 1.1.0 and 1.2.0 are unchanged.
