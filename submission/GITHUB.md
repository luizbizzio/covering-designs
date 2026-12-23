# GitHub release v1.0.0

**Status:** published on 2026-12-23 at commit 90960f3 (tag `v1.0.0`). The steps below are kept as a
record and as a template for later versions.

The repository https://github.com/luizbizzio/covering-designs holds the package as a single initial
commit. To publish the release, run from the repository root:

1. Connect Zenodo first, if a DOI is wanted (see `ZENODO.md`), so that the release is archived.
2. Check the package:

       sha256sum -c SHA256SUMS
       python verification/verify.py 56 13 3 coverings/C_56_13_3_133.txt

3. Create the release:

       git tag -a v1.0.0 -m "v1.0.0: four improved covering design upper bounds"
       git push origin v1.0.0
       gh release create v1.0.0 --title "v1.0.0: four improved covering design upper bounds" --notes-file submission/RELEASE_NOTES.md

If any file changes after the release, publish a new version (v1.0.1) instead of moving the tag.
