# Report on version 1.3.0

Written by Claude Opus 5.5 for the author. No human review.

## The coverings

| Covering | Blocks | How it was found | SHA-256 of the file |
|---|---:|---|---|
| [C(49,14,3)](../../coverings/C_49_14_3_73.txt) | 73 | Search list 9b, from the 84 planes with at least three labels of a weighting of PG(3,4) with 11 points of weight 2; the 85th plane has two. The weighting came from a generator written by Astra 6.3, in the third part of the screen of weightings run by Claude Opus 5.5 | `bfee59fda150a8de1a7fde54ffa98ef5f244cad16d6c93ef07f65cf7abdceac1` |
| [C(50,14,3)](../../coverings/C_50_14_3_74.txt) | 74 | From planes alone, without a search: each plane of a weighting gives one block, and light planes are joined. The 85 planes have 14, 10 or 6 labels (61, 13 and 11 planes). Each of the 11 planes with 6 labels is joined with one with 10 labels, which gives 74 blocks after filling up. The weights and the order of the points are in `PROVENANCE.json` | `f20e5646b8e572f965fae2125eff564854ad6d1eb0a5a8b62cc0a76e434b16ff` |
| [C(76,20,3)](../../coverings/C_76_20_3_81.txt) | 81 | Search list 5, from a weighting screened by Astra 6.3 | `5e918886ed442834bb0826b0b444a4c9920f7f858a57015b67aea8a295e3e8e5` |
| [C(77,21,3)](../../coverings/C_77_21_3_78.txt) | 78 | Search list 6b, from an earlier covering improved by joining blocks | `8a2261f25147633de7e44c1f7532f92f4ace3486472df29e9952f5ec39a2ea6b` |
| [C(82,19,3)](../../coverings/C_82_19_3_133.txt) | 133 | Search list 9d, from a state of list 9c with 133 blocks and 4 uncovered triples, completed into a covering with 136 blocks. List 9c had searched from C(83,19,3) ≤ 135 with one point deleted. The starts were made by Claude Opus 5.5 | `7028d0fe80937d60b5f4a360087e6ed4587e7dd3fe104d05b9cf88486fb6dfc4` |
| [C(82,22,3)](../../coverings/C_82_22_3_79.txt) | 79 | Search list 5, from a weighting screened by Astra 6.3 | `31820c7a7efa06ecddddae37abbf48557c074229388e3cfd19f2436b5b550de5` |
| [C(83,19,3)](../../coverings/C_83_19_3_135.txt) | 135 | Search list 9a, from a covering with 138 blocks. That covering came from the planes of a weighting of PG(3,5), without a search: the 156 planes were joined into 140 blocks, and an integer program left out 2 of them. The weighting came from a generator written by Astra 6.3, in a screen of weightings run by Claude Opus 5.5. Claude Opus 5.5 also wrote the joining program | `5abc0768c2d71c97e3f99de74108633b70382c3e786e0a3079fa6f64efb8858f` |
| [C(84,19,3)](../../coverings/C_84_19_3_138.txt) | 138 | Search list 9c, from C(83,19,3) ≤ 135 with one point added (173 blocks), a start made by Claude Opus 5.5. It replaces C(84,19,3) ≤ 140 of version 1.2.0 | `3bb1ef1b0e92a554f3d7025370e2ffb7ad706132dfd0e717809d18fc7902a58d` |
| [C(90,20,3)](../../coverings/C_90_20_3_141.txt) | 141 | Search list 2c | `22e197554e89ca6552c54ea2e389d7816f141e69dca1922c76a47b87d4dabf29` |

- **Search lists:** the author started each list. A list gives each parameter set turns of a few minutes with the private search program of version 1.2.0. The program and the lists are not in the package.
- **Checks:** both programs in `verification/` accept every file. The reports of `verify.py` are in `verification/results/`.

## Derived values

| Value | Derived from | Status |
|---|---|---|
| C(95,21,3) ≤ 143 | C(96,21,3) ≤ 143, deleting one point | in version 1.2.0; now marked as derived |
| C(89,20,3) ≤ 141 | C(90,20,3) ≤ 141, deleting one point | no file, no row |

A derived value is a correct upper bound, but it is not counted as a separate result.

**(82,19), (83,19) and (84,19).** None of the three coverings follows from another by deleting points. After deleting one point from C(84,19,3) ≤ 138 (all 84 tried) or two points (all 3,486 pairs), and one point from C(83,19,3) ≤ 135 (all 83), no block can be left out: every block covers a triple that only it covers and that contains no deleted point. So deleting points gives only 138 and 135. The three are related by construction instead: the searches for (84,19) and (82,19) started from the (83,19) covering with a point added or deleted.

## Limits

- These are upper bounds only. A failed search proves nothing about smaller coverings.
- The comparison with other authors is in [NOVELTY_AUDIT.md](NOVELTY_AUDIT.md).
