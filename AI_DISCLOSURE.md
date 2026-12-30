# Use of AI tools

For versions 1.0.0, 1.1.0, 1.2.0 and 1.3.0.

## Author

**Luiz Bizzio** (Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926)):

- started and directed the project and chose its goals;
- set the goal, the limits and the first targets of the searches of version 1.0.0; approved the searches of versions 1.1.0 and 1.2.0,
  and the parameter sets of 1.2.0;
- started the searches of version 1.2.0, except the test run that found C(65,17,3) ≤ 82, and every search list of version 1.3.0;
- read the live values on the Covering Repository and submitted all coverings there;
- approved the release of each version, and decided on the content and the credits of versions 1.2.0 and 1.3.0;
- is responsible for what is published.

AI systems are not authors.

## AI systems

**Claude wrote most of the programs, proofs and texts,** under the author's direction.

| AI system | What it did | Versions |
|---|---|---|
| **Claude Opus 5.6** (Anthropic) | Wrote the first verifier, the search program and the generator of the starting coverings | 1.0.0, used again in 1.1.0 |
| | Wrote the later search program, CovSearch, together with Claude Opus 5.5. Its version 0.1.0 was not published itself; the program is now published as OpenCovering. Proposed parameter sets by counting, and prepared the searches. Built the coverings for (45,13), (50,14) and (77,17) from planes. Ran the test that found C(65,17,3) ≤ 82. Compared the results with public sources and wrote most of the documents. In a separate session it reviewed the work, counted the coverings again and wrote the file for (95,21) | 1.2.0 |
| **Claude Opus 5.5** (Anthropic) | Screened parameter sets, prepared and ran the searches, checked the coverings and compared them with public sources. Wrote the second verifier, the programs that repeat the searches, and the documents | 1.0.0, 1.1.0 |
| | **Built and proved C(86,22,3) ≤ 84.** Wrote the later search program together with Claude Opus 5.6, the generator for weightings with many points of weight 2, and part of the documents. Ran the generator for the starts of (71,16) and (96,21) | 1.2.0 |
| **Claude Opus 5.6** (Anthropic) | Built C(50,14,3) ≤ 74 from planes alone. Wrote the program that runs the search lists, and prepared list 2c, which found C(90,20,3) ≤ 141 | 1.3.0 |
| **Claude Opus 5.6** (Anthropic), in a separate session | Reviewed the results of 1.3.0, counted the coverings of (49,14), (82,19), (83,19) and (84,19) again, and read the main texts | 1.3.0 |
| **Claude Opus 5.5** (Anthropic) | Prepared lists 5 and 6b, which found C(76,20,3) ≤ 81, C(82,22,3) ≤ 79 and C(77,21,3) ≤ 78. Wrote the joining program and ran the screen of weightings that gave the start of C(83,19,3) ≤ 135, and prepared list 9a, which found it. Ran the third part of the screen and prepared list 9b, which found C(49,14,3) ≤ 73. Made the start of C(84,19,3) ≤ 138, from C(83,19,3) ≤ 135 with one point added, and prepared list 9c, which found it. Made the starts of list 9d from the states of list 9c, and prepared list 9d, which found C(82,19,3) ≤ 133. Imported and checked the nine coverings and wrote the documents of version 1.3.0. Compared the results with public sources on 2026-12-27 and 2026-12-28: La Jolla data 1.2.1, V. Korol's data 1.0 and 2.0, numaro-tech, the collections of C. Pyo and M. Yuan, and names of files in public GitHub repositories and Zenodo records ([novelty audit](docs/v1.3.0/NOVELTY_AUDIT.md)). The values of the Covering Repository were read by the author | 1.3.0 |
| **Astra 6.3**, used through Codex, as reported by the author | Made the first investigation: literature, research opportunities, mathematical analysis and the technical specification | 1.0.0 |
| | Reviewed the search program. Checked the proof of C(86,22,3) ≤ 84 and built its blocks again | 1.2.0 |
| | Screened weightings; two of them were the starts of C(76,20,3) ≤ 81 and C(82,22,3) ≤ 79. Wrote the generator of weightings used in the screens that gave the starts of C(83,19,3) ≤ 135 and C(49,14,3) ≤ 73 | 1.3.0 |
| | Reviewed the release package of 1.3.0 before publication, and checked all its coverings and starting coverings with its own programs. This was an AI review, not a review by a person | 1.3.0 |
| **GPT-6.2 Sol** (OpenAI), as reported by the author | Read values on the Covering Repository. Checked 17 reference coverings and all 15 candidates with its own two methods | 1.0.0 |

## How the results were checked

- **Coverings:** checked exhaustively by two independent programs in this repository. Those submitted by the author were accepted
  by the validator of the Covering Repository. Anyone can repeat the check.
- **Proofs and documents:** AI systems reviewed them. No person has reviewed them, and there has been no peer review.

No new algorithm is claimed. The ideas of V. Korol and W. van Staden are credited in the [report](docs/v1.2.0/REPORT.md).

**Related note.** The author's note *Two families of triple covering numbers from PG(3,q)*, version 2.2, [10.5281/zenodo.25772396](https://doi.org/10.5281/zenodo.25772396), is a separate work with its own account of AI use: its proofs were found by Astra 6.3, and its formal proof in Lean 4 was written by Claude Opus 5.6. No person has reviewed the proofs yet, neither the written ones nor the Lean proof.

The full earlier account is in the [tag v1.2.0](https://github.com/luizbizzio/covering-designs/blob/v1.2.0/AI_DISCLOSURE.md).
