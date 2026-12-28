# Changes against version 1.2.0

## Added

- `coverings/`, nine files:
  - `C_49_14_3_73.txt`
  - `C_50_14_3_74.txt`
  - `C_76_20_3_81.txt`
  - `C_77_21_3_78.txt`
  - `C_82_19_3_133.txt`
  - `C_82_22_3_79.txt`
  - `C_83_19_3_135.txt`
  - `C_84_19_3_138.txt`
  - `C_90_20_3_141.txt`
- `verification/results/`: one `.verify.json` report for each of the nine.
- `seeds/v1.3/`: the starting covering of each search of version 1.3.0, eight files.
- `docs/v1.3.0/PROVENANCE.json`: the provenance of each covering of version 1.3.0, in the form of version 1.2.0.
- `docs/v1.3.0/`: `REPORT.md`, `NOVELTY_AUDIT.md`, `RELEASE_NOTES.md` and this file.

## Changed

- **`README.md`:**
  - version line;
  - table of current bounds: (50,14) is now 74, (84,19) is now 138, there are seven new rows, and (95,21) is marked derived;
  - a note on derived values and a section on the related note (version 2.0, doi:10.5281/zenodo.25701919);
  - method, citation and reproduction text for 1.3.0;
  - a section "All contributions", with the three parameter sets where others now have a smaller value;
  - the Python version needed by the checkers, and a description of what the provenance does and does not give.
- **`CITATION.cff` and `.zenodo.json`:** title, version, date, DOI and abstract. They also add the related note as a reference, and 1.2.0 is now the previous version. The seven history pages of the Covering Repository are linked with "references" instead of "isIdenticalTo".
- **`AI_DISCLOSURE.md`:** the work of 1.3.0 and the related note.
- **`docs/HISTORY.md`:** a version row, C(50,14,3) ≤ 75 and C(84,19,3) ≤ 140 as superseded, the entries of 1.3.0, a dated correction of the 1.2.0 statement on (95,21), one line each on C(90,20,3) ≤ 144 and C(83,19,3) ≤ 138, and a section that clarifies four points of versions 1.1.0 and 1.2.0.
- **`docs/v1.3.0/RELEASE_NOTES.md`:** corrects the 1.2.0 statement on (95,21) explicitly.
- **`LICENSE.md`:** the JSON files are named under CC BY 4.0; the texts of others in the package (CC BY 4.0 legal code, Contributor Covenant) are named; the 1.3.0 audit and its sources are added; one file of V. Korol's data 2.0 was verified locally, not two.
- **`SHA256SUMS`:** computed again over the whole package at release time.

## Unchanged

- **Files:** every covering, seed, verifier and verifier report of versions 1.0.0, 1.1.0 and 1.2.0, including `C_50_14_3_75.txt` and `C_84_19_3_140.txt`.
- **Folders:** `LICENSES/`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md`, `.github/`.
