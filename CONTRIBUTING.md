# Contributing

Contributions are welcome:

- new or smaller coverings;
- independent checks of the published ones;
- corrections to the documents;
- improvements to the verification and reproduction tools.

This repository is a scientific record, so every contribution must be checkable by anyone. All
participants follow the [Code of Conduct](CODE_OF_CONDUCT.md).

## Where to start

| You want to | Use |
|---|---|
| report a mathematical error (an invalid covering, a wrong bound, a wrong citation) | a GitHub issue, with the file, the parameters and a counterexample if you have one |
| propose a new or improved covering | a pull request (see below) |
| ask a question or discuss an idea | GitHub Discussions |
| report a software vulnerability | the private procedure in [`SECURITY.md`](SECURITY.md), not a public issue |

## The published record

Released versions are archived on Zenodo; version 1.0.0 is
[10.5281/zenodo.25555550](https://doi.org/10.5281/zenodo.25555550). Released coverings and their
provenance are never edited in place. A correction or improvement goes into a new version, and the
change is recorded in the documents.

## Proposing a covering

A pull request with a covering must include all of the following.

1. **The covering**, at `coverings/C_v_k_t_b.txt`:
   - one block per line;
   - points `1..v` separated by single spaces;
   - blocks sorted.

   `python verification/verify.py v k t FILE --canonical OUT` writes this canonical form.
2. **Mathematical verification.** Both checkers must accept the file:

       python verification/verify.py v k t coverings/C_v_k_t_b.txt
       python verification/check_pairs.py v k coverings/C_v_k_t_b.txt

   `check_pairs.py` covers t = 3 only. For other t, describe your second independent method.
   Include the report written by `verify.py ... --json OUT`.
3. **Novelty check.** On the day of the pull request:
   - state the current value on the [Covering Repository](https://coveringrepository.com);
   - state any other public source you checked, such as Zenodo, GitHub or papers;
   - check implied bounds: C(v,k,t) ≤ C(v′,k′,t) for v′ ≥ v and k′ ≤ k, so a smaller covering for a
     larger v or a smaller k also counts.

   Follow the format of [`NOVELTY_AUDIT.md`](NOVELTY_AUDIT.md). An entry that only ties a known value
   is not an improvement.
4. **Reproducibility:**
   - seeds;
   - exact commands;
   - program versions and source, or a pinned reference to them;
   - random seeds;
   - hardware;
   - running time.

   If the result cannot be regenerated, say so; the covering can still be checked directly.
5. **Provenance.** Add an entry to `PROVENANCE.json` with:
   - the SHA-256 of each file;
   - the date found;
   - the method;
   - the previous best value and its source.
6. **Citations.** Credit every construction, program, dataset or covering you started from, with its
   licence. Do not include third-party files unless their licence allows redistribution, and record
   them in `LICENSE.md`.
7. **AI disclosure.** State which AI tools took part and what each did, in the style of
   [`AI_DISCLOSURE.md`](AI_DISCLOSURE.md). Contributions without AI assistance should say so.

Then regenerate the checksums with `python submission/make_sha256sums.py`.

## Claims

- **Upper bounds:** a covering proves an upper bound only. Call a value optimal only if a lower-bound
  proof, with a checkable certificate, accompanies it.
- **Methods:** describe new methods precisely and compare them with the established ones. Do not
  claim originality without evidence.

## Code changes

- Keep the verifiers dependency-free: Python standard library, exact integer arithmetic.
- A change to `verification/` must keep both checkers independent of each other and of the search
  code.
- A change to `reproduce/` must keep `reproduce/reproduce.ps1` passing for the released coverings.
  If it cannot, add a new version instead of altering the released one.

## Licences

By contributing you agree that:

- your data and documents are released under [CC BY 4.0](LICENSES/CC-BY-4.0.txt);
- your code is released under the [MIT licence](LICENSES/MIT.txt);
- you will be credited by name.

## Commits

- Write a short, descriptive commit message in English.
- Use your real name, or the name you want to be credited under.
