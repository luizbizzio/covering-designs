# Security policy

## What counts as a security issue

A security issue is a vulnerability in the software in this repository that could harm someone who
runs it. Examples:

- a crafted input file that makes `verification/verify.py` or `verification/check_pairs.py` execute code,
  write outside its working folder, or exhaust memory in an unexpected way.

The other programs of versions 1.0.0 and 1.1.0, in `reproduce/`, `audit/` and `submission/`, are only in the
[tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0) and on Zenodo.

A **mathematical error** is not a security issue. Examples:

- a covering that misses a t-subset;
- a wrong bound or a wrong comparison with earlier results;
- a verifier that accepts an invalid covering, or rejects a valid one.

Please report mathematical errors in public, as a GitHub issue, so the record can be corrected
openly; see [`CONTRIBUTING.md`](CONTRIBUTING.md). A verifier that wrongly accepts invalid files is
both a correctness problem and a reason to distrust the record. Report it as an issue, with the
counterexample file.

## Reporting a vulnerability privately

Do not open a public issue for a vulnerability. Use GitHub's private vulnerability reporting:

1. Open the repository's **Security** tab.
2. Choose **Report a vulnerability**. You can also go directly to
   https://github.com/luizbizzio/covering-designs/security/advisories/new.

Please include:

- the affected file and version or commit;
- the steps or input needed to reproduce the problem;
- its effect.

You will receive an acknowledgement within 7 days. Fixes are released as a new version, and the
published coverings themselves are unaffected by software fixes. Reporters are credited unless they
ask otherwise.

## Supported versions

| Version | Supported |
|---|---|
| latest release | yes |
| older releases | archived on Zenodo; no fixes, upgrade instead |
