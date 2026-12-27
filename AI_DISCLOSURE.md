# Use of AI tools

For versions 1.0.0, 1.1.0 and 1.2.0.

## Author

**Luiz Bizzio** (Independent Researcher, ORCID [0009-0007-3653-0926](https://orcid.org/0009-0007-3653-0926)):

- started and directed the project and chose its goals;
- set the goal, the limits and the first targets of the searches of version 1.0.0; approved the searches of versions 1.1.0 and 1.2.0,
  and the parameter sets of 1.2.0;
- started the searches of version 1.2.0, except the test run that found C(65,17,3) ≤ 82;
- read the live values on the Covering Repository and submitted all coverings there;
- approved the release of each version, and decided on the content and the credits of version 1.2.0;
- is responsible for what is published.

AI systems are not authors.

## AI systems

**Claude wrote most of the programs, proofs and texts,** under the author's direction.

| AI system | What it did | Versions |
|---|---|---|
| **Claude Opus 5.6** (Anthropic) | Wrote the first verifier, the search program and the generator of the starting coverings | 1.0.0, used again in 1.1.0 |
| | Wrote the later search program, which is not published, together with Claude Opus 5.5. Proposed parameter sets by counting, and prepared the searches. Built the coverings for (45,13), (50,14) and (77,17) from planes. Ran the test that found C(65,17,3) ≤ 82. Compared the results with public sources and wrote most of the documents. In a separate session it reviewed the work, counted the coverings again and wrote the file for (95,21) | 1.2.0 |
| **Claude Opus 5.5** (Anthropic) | Screened parameter sets, prepared and ran the searches, checked the coverings and compared them with public sources. Wrote the second verifier, the programs that repeat the searches, and the documents | 1.0.0, 1.1.0 |
| | **Built and proved C(86,22,3) ≤ 84.** Wrote the later search program together with Claude Opus 5.6, the generator for weightings with many points of weight 2, and part of the documents. Ran the generator for the starts of (71,16) and (96,21) | 1.2.0 |
| **Astra 6.3**, used through Codex, as reported by the author | Made the first investigation: literature, research opportunities, mathematical analysis and the technical specification | 1.0.0 |
| | Reviewed the search program. Checked the proof of C(86,22,3) ≤ 84 and built its blocks again | 1.2.0 |
| **GPT-6.2 Sol** (OpenAI), as reported by the author | Read values on the Covering Repository. Checked 17 reference coverings and all 15 candidates with its own two methods | 1.0.0 |

## How the results were checked

- **Coverings:** checked exhaustively by two independent programs in this repository, and accepted by the validator of the Covering
  Repository. Anyone can repeat the check.
- **Proofs and documents:** reviewed with AI systems. They have not been peer reviewed.

No new algorithm is claimed. The ideas of V. Korol and W. van Staden are credited in the [report](docs/v1.2.0/REPORT.md).

The full earlier account is in the [tag v1.2.0](https://github.com/luizbizzio/covering-designs/blob/v1.2.0/AI_DISCLOSURE.md).
