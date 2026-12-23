# Covering Repository submission

**Status:** all nine coverings of this package were submitted by the author through the Wheeling Systems
Validator and published on 2026-12-23 under the name Luiz Bizzio. The four of version 1.0.0:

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

## Version 1.1.0: five coverings published

The author submitted these through WSV on 2026-12-23, in the same way as the four above; the assistant did not
subscribe, sign in, accept terms or run WSV. WSV accepted all five, and the site lists each as a record
(Record = Yes), free for all, with no co-authors:

| Covering | Entry |
|---|---|
| C(57,13,3) ≤ 136 | https://coveringrepository.com/history.aspx?id=111598 |
| C(58,13,3) ≤ 142 | https://coveringrepository.com/history.aspx?id=111599 |
| C(65,17,3) ≤ 83 | https://coveringrepository.com/history.aspx?id=111940 |
| C(75,17,3) ≤ 141 | https://coveringrepository.com/history.aspx?id=111950 |
| C(76,17,3) ≤ 143 | https://coveringrepository.com/history.aspx?id=111951 |

The `history.aspx` ids are per cell, so the entries for C(57,13,3) and C(75,17,3) share their pages with the
v1.0.0 entries 137 and 142. Those two are now listed with Record = No, as historical improvements. In all the
author has 9 entries on the site: 7 current records and 2 superseded ones. These facts come from the author's
account page, as reported by the author on 2026-12-23.

The files as submitted:

| File | Parameters | Blocks | Replaced | SHA-256 |
|---|---|---:|---|---|
| `57,13,03,03=136.txt` | v=57, k=13, t=3 | 136 | 137 (Luiz Bizzio, 2026-12-23) | `7b8d6784e32e0d04b338a3cf5f0fd62fe93a5b53ff990d8b9b1004fa00a0d42b` |
| `58,13,03,03=142.txt` | v=58, k=13, t=3 | 142 | 146 on the site | `a81f8d7bc6fed32e1d80b49df0f8acee230665aac3024cb7967fb71110b53eb7` |
| `65,17,03,03=83.txt` | v=65, k=17, t=3 | 83 | 84 (LJCR) | `9955c671d92547a6d750cdbf42da4858beb5dee1ef6b5c5b36ec746c9cd24793` |
| `75,17,03,03=141.txt` | v=75, k=17, t=3 | 141 | 142 (Luiz Bizzio, 2026-12-23) | `845979e04cc977a17fac9f326988db90fcc023a6980d1f4ee3e203c9301dc370` |
| `76,17,03,03=143.txt` | v=76, k=17, t=3 | 143 | 144 (F. Atzeni) | `6afae4f7901915527b4dd7ddd55989a69c351d97deec63dd237847b32dbf1bdb` |

**About the files:**

- **Format:** two-digit labels separated by spaces, CRLF line endings. The same conversion, applied to the
  four v1.0.0 coverings, gives the four files above byte for byte.
- **Verification:** each file is accepted by `verify.py` and `check_pairs.py`, as is its plain form in
  `coverings/`.
- **C(58,13,3):** the site lists 146, but V. Korol's 143 (Zenodo, 2026-12-22) is lower. If WSV asks for the
  previous best, give 143 with that source.

**Text prepared for WSV** (the exact text entered in WSV is the author's and is not recorded here)

**Creator:** Luiz Bizzio

**Method (short):**

| Covering | Text |
|---|---|
| (57,13), (58,13) | `PG(3,5) plane construction + weighted local search` |
| (65,17) | `PG(3,4) plane construction + weighted local search` |
| (75,17), (76,17) | `point deletion from C(77,17,3)<=145 + weighted local search` |

**Method (long, if the form allows):**

> Seed: planes of PG(3,q) with point weights 0/1/2 chosen by simulated annealing and a tabu repair, or a
> point deleted from a (v+1,17,3) covering. Then weighted local search removes blocks. Prepared with AI
> assistance (Claude); verified by two independent exhaustive checks. Data, code and provenance:
> github.com/luizbizzio/covering-designs (v1.1.0).

The last sentence holds only once v1.1.0 is published; leave it out otherwise.

**Before submitting** (done): the author re-read the five cells and C(64,16,3) on the live site on
2026-12-23 (`NOVELTY_AUDIT.md`), and the entries were recorded here, in `../CHECKLIST.md` and in
`PROVENANCE.json`.
