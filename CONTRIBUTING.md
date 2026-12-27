# Contributing

Contributions are welcome:

- new or smaller coverings;
- independent checks of the published ones;
- corrections to the documents;
- improvements to the verification tools.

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

Released versions are archived on Zenodo. The concept DOI
[10.5281/zenodo.25555549](https://doi.org/10.5281/zenodo.25555549) stands for all versions. Released coverings and their
provenance are never edited in place. A correction or improvement goes into a new version, and the
change is recorded in the documents.

## Proposing a covering

**You need only a file in `coverings/` and the two verifiers.**

1. **The covering**, at `coverings/C_v_k_t_b.txt`:
   - one block per line;
   - points `1..v` separated by single spaces;
   - blocks sorted.

   `python verification/verify.py v k t FILE --canonical OUT` writes this canonical form.
2. **Verification.** Both checkers must accept the file:

       python verification/verify.py v k t coverings/C_v_k_t_b.txt
       python verification/check_pairs.py v k coverings/C_v_k_t_b.txt

   `check_pairs.py` covers t = 3 only. For other t, describe your second independent method.

**Please write in the pull request,** as far as you know it:

- how the covering was found, and whether this can be repeated;
- the best value that you know, and where you read it. A smaller covering for a larger v or a smaller k also counts;
- every construction, program, dataset or covering that you started from, with its licence. Do not add files of other people
  unless their licence allows it;
- which AI tools took part, and for what.

The author adds the comparison with other sources, the provenance, the output of the verifiers and the checksums when a new version
is prepared.

## Claims

- **Upper bounds:** a covering proves an upper bound only. Call a value optimal only if a lower-bound
  proof, with a checkable certificate, accompanies it.
- **Methods:** describe new methods precisely and compare them with the established ones. Do not
  claim originality without evidence.

## Code changes

- Keep the verifiers dependency-free: Python standard library, exact integer arithmetic.
- A change to `verification/` must keep both checkers independent of each other and of the search
  code.
- The programs that repeat versions 1.0.0 and 1.1.0 are not in this version. They stay as they are in the
  [tag v1.1.0](https://github.com/luizbizzio/covering-designs/tree/v1.1.0/reproduce).

## Licences

By contributing you agree that:

- your data and documents are released under [CC BY 4.0](LICENSES/CC-BY-4.0.txt);
- your code is released under the [MIT licence](LICENSES/MIT.txt);
- you will be credited by name.

## Commits

- Write a short, descriptive commit message in English.
- Use your real name, or the name you want to be credited under.
