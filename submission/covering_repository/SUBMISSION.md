# Covering Repository submission

**Status:** submitted by the author through the Wheeling Systems Validator. The four coverings were
published on 2026-12-23 under the name Luiz Bizzio:

| Covering | Entry |
|---|---|
| C(56,13,3) ≤ 133 | https://coveringrepository.com/history.aspx?id=111597 |
| C(57,13,3) ≤ 137 | https://coveringrepository.com/history.aspx?id=111598 |
| C(69,15,3) ≤ 146 | https://coveringrepository.com/history.aspx?id=111779 |
| C(75,17,3) ≤ 142 | https://coveringrepository.com/history.aspx?id=111950 |

The record below documents how the submission was prepared.

## How the site accepts submissions

From its Terms of Service, last updated 18 November 2026, read on 2026-12-23:

- Designs can be submitted **only** through the Wheeling Systems Validator (WSV). E-mail and other
  channels are refused.
- WSV is a Windows program, available only to **paid subscribers** (3, 6 or 12 months). There is no
  trial, and the price is shown only after accepting the Terms.
- WSV verifies each design and, if it improves the current record, submits it from the subscriber's
  account. The contributor supplies authorship, co-authorship and sources. A design can be marked
  "Free for all".
- Designs published there are not automatically CC BY 4.0. Our files keep their own CC BY 4.0
  licence, because we hold the rights and publish them under that licence in this package.

Subscribing, accepting the Terms, signing in and running WSV are the author's own steps; the assistant
does not perform them.

## Steps for the author

1. Subscribe at https://coveringrepository.com/subscribe.aspx and download WSV
   (see https://coveringrepository.com/download.aspx#wsv).
2. In WSV, load each file from the table below, validate it, and submit it. Use the creator and
   method text below, and mark it "Free for all" if you want open access.
3. Check that each entry appears at https://coveringrepository.com/systems.aspx. Then record the date
   in `../CHECKLIST.md`.

| File (repository format: two-digit labels, CRLF) | Parameters | Blocks | Replaces |
|---|---|---:|---:|
| `56,13,03,03=133.txt` | v=56, k=13, t=3 | 133 | 136 |
| `57,13,03,03=137.txt` | v=57, k=13, t=3 | 137 | 142 |
| `69,15,03,03=146.txt` | v=69, k=15, t=3 | 146 | 149 |
| `75,17,03,03=142.txt` | v=75, k=17, t=3 | 142 | 143 |

**Creator:** Luiz Bizzio

**Method (short):** `PG(3,5) plane construction + weighted local search`

**Method (long, if the form allows):**

> Seed: the planes of PG(3,5), with point weights 0/1/2 chosen by simulated annealing so that every
> plane has weight at most k (156 blocks). Then weighted local search with tabu removes blocks.
> Prepared with AI assistance (Astra 6.3; Claude Opus 5.6 and 5.5; independently verified with GPT-6.2 Sol). Files, source code and reproduction:
> [GitHub/Zenodo link once public].

**Before sending:**

1. Check each file:

       python ../../verification/verify.py 56 13 3 "56,13,03,03=133.txt"

2. Make sure each value on the site is still above ours.
