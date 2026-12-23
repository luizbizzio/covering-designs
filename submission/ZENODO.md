# Zenodo archive and DOI

**Status:** archived on 2026-12-23 through the GitHub integration. Version 1.0.0 has DOI
10.5281/zenodo.25555550; the concept DOI for all versions is 10.5281/zenodo.25555549. The steps below
are kept as a record and as a template.

**Recommended route: the GitHub integration.**

1. Sign in at zenodo.org with GitHub.
2. Under *Account → GitHub*, switch on `luizbizzio/covering-designs`.
3. Publish the GitHub release `v1.0.0` (see `GITHUB.md`). Zenodo archives that release and mints a
   DOI.

Zenodo reads `.zenodo.json` for these fields:

- title and description;
- creator, with ORCID and affiliation;
- licence: CC BY 4.0, the main licence; the MIT code licence is stated in `LICENSE.md`;
- keywords;
- related identifiers:
  - this GitHub repository;
  - the four Covering Repository entries;
  - LJCR (10.5281/zenodo.24119701), Korol (10.5281/zenodo.25539694) and Gordon–Kuperberg–Patashnik
    (arXiv:math/9502238).

`CITATION.cff` passes the same author data and references to GitHub's citation box.

**After the DOI exists**, add it to `README.md` (Citation section) and to `CITATION.cff` (a `doi:`
field), then release v1.0.1. Zenodo creates a new version under the same concept DOI.

**Alternative: direct upload.** Run `python submission/make_zip.py`, upload the zip at zenodo.org,
and copy the fields from `.zenodo.json`. Use one route only, not both.

Zenodo does not allow files to change after publication; only a new version can replace them.
