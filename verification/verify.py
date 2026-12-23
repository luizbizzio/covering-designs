#!/usr/bin/env python3
"""Independent covering-design verifier. Standard library only, exact integers only.

Shares no code, ranks, masks or parser with the C++ engine. Two separate checks:
  A. enumerate the t-subsets of every block as tuples and count them;
  B. for every t-subset of the universe, intersect the sets of rows containing its points.

usage: verify.py V K T FILE [--blocks B] [--max-blocks B] [--no-second-check]
                 [--canonical OUT] [--json OUT]
exit status: 0 valid covering, 1 rejected, 2 usage or I/O error
"""
import argparse
import hashlib
import json
import sys
from itertools import combinations
from math import comb


class Reject(Exception):
    pass


def parse(text, v, k):
    """One block per line, k distinct integers in 1..v, no duplicate blocks."""
    rows, seen = [], {}
    for n, line in enumerate(text.splitlines(), 1):
        if not line.strip():
            continue
        fields = line.replace(",", " ").split()
        for f in fields:
            if not (f.isascii() and f.isdigit()):
                raise Reject(f"line {n}: malformed label {f!r}")
        row = [int(f) for f in fields]
        if len(row) != k:
            raise Reject(f"line {n}: {len(row)} points, expected {k}")
        for p in row:
            if not 1 <= p <= v:
                raise Reject(f"line {n}: point {p} outside 1..{v}")
        if len(set(row)) != k:
            raise Reject(f"line {n}: repeated point")
        row = tuple(sorted(row))
        if row in seen:
            raise Reject(f"line {n}: duplicates the block on line {seen[row]}")
        seen[row] = n
        rows.append(row)
    if not rows:
        raise Reject("no blocks")
    return rows


def check_by_blocks(rows, v, k, t):
    counts = {}
    for row in rows:
        for s in combinations(row, t):
            counts[s] = counts.get(s, 0) + 1
    if sum(counts.values()) != len(rows) * comb(k, t):
        raise Reject("internal error: incidence total mismatch")
    missing, first = 0, None
    for s in combinations(range(1, v + 1), t):
        if s not in counts:
            missing += 1
            first = first or s
    return counts, missing, first


def check_by_points(rows, v, t):
    containing = [frozenset(i for i, r in enumerate(rows) if p in r) for p in range(v + 1)]
    missing = 0
    for s in combinations(range(1, v + 1), t):
        common = containing[s[0]]
        for p in s[1:]:
            common = common & containing[p]
        if not common:
            missing += 1
    return missing


def verify(text, v, k, t, blocks=None, max_blocks=None, second=True):
    if not v >= k >= t >= 1:
        raise Reject("parameters must satisfy v >= k >= t >= 1")
    rows = parse(text, v, k)
    if blocks is not None and len(rows) != blocks:
        raise Reject(f"{len(rows)} blocks, expected exactly {blocks}")
    if max_blocks is not None and len(rows) > max_blocks:
        raise Reject(f"{len(rows)} blocks, expected at most {max_blocks}")
    counts, missing, first = check_by_blocks(rows, v, k, t)
    if second and check_by_points(rows, v, t) != missing:
        raise Reject("internal error: the two coverage checks disagree")
    canonical = "".join(" ".join(map(str, r)) + "\n" for r in sorted(rows))
    hist = {}
    for c in counts.values():
        hist[c] = hist.get(c, 0) + 1
    degree = [sum(p in r for r in rows) for p in range(1, v + 1)]
    return {
        "v": v, "k": k, "t": t, "blocks": len(rows),
        "valid": missing == 0,
        "required_subsets": comb(v, t),
        "covered_subsets": len(counts),
        "uncovered": missing,
        "first_uncovered": list(first) if first else None,
        "incidences": sum(counts.values()),
        "multiplicity_histogram": {str(m): hist[m] for m in sorted(hist)},
        "min_degree": min(degree), "max_degree": max(degree),
        "sha256_canonical": hashlib.sha256(canonical.encode("ascii")).hexdigest(),
    }, canonical


def main():
    ap = argparse.ArgumentParser(description="independent covering-design verifier")
    ap.add_argument("v", type=int)
    ap.add_argument("k", type=int)
    ap.add_argument("t", type=int)
    ap.add_argument("file")
    ap.add_argument("--blocks", type=int, help="require exactly this many blocks")
    ap.add_argument("--max-blocks", type=int)
    ap.add_argument("--no-second-check", action="store_true")
    ap.add_argument("--canonical", help="write the sorted, normalized block list here (only if valid)")
    ap.add_argument("--json", help="write the report here")
    a = ap.parse_args()
    try:
        with open(a.file, "rb") as f:
            raw = f.read()
        text = raw.decode("utf-8")
    except (OSError, UnicodeDecodeError) as e:
        print(f"ERROR: {e}", file=sys.stderr)
        return 2
    try:
        report, canonical = verify(text, a.v, a.k, a.t, a.blocks, a.max_blocks, not a.no_second_check)
    except Reject as e:
        print(f"REJECTED: {e}")
        return 1
    report["sha256_file"] = hashlib.sha256(raw).hexdigest()
    for key, val in report.items():
        print(f"{key}: {val}")
    if a.json:
        with open(a.json, "w", encoding="utf-8", newline="\n") as f:
            json.dump(report, f, indent=1)
            f.write("\n")
    if not report["valid"]:
        print(f"REJECTED: {report['uncovered']} uncovered, first {report['first_uncovered']}")
        return 1
    if a.canonical:
        with open(a.canonical, "w", encoding="utf-8", newline="\n") as f:
            f.write(canonical)
    print(f"VALID: ({a.v},{a.k},{a.t}) covering with {report['blocks']} blocks")
    return 0


if __name__ == "__main__":
    sys.exit(main())
