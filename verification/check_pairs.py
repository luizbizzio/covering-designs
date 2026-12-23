#!/usr/bin/env python3
"""Second, separately written check that a file is a (v,k,3) covering design. Standard library only.

usage: python check_pairs.py v k file

Method: for every pair {a,b}, take the union of the blocks that contain both a and b. The file is a
(v,k,3) covering exactly when every such union contains all v points, because a triple {a,b,c} is
covered iff some block holds a, b and c. Blocks are bit masks (Python integers), so every test is
exact integer arithmetic. The program shares no code with verify.py.
"""
import sys


def main():
    v, k = int(sys.argv[1]), int(sys.argv[2])
    blocks = []
    for n, line in enumerate(open(sys.argv[3], encoding="ascii"), 1):
        if not line.strip():
            continue
        pts = [int(x) for x in line.split()]
        if len(pts) != k or len(set(pts)) != k or not all(1 <= p <= v for p in pts):
            sys.exit(f"line {n}: not {k} distinct points in 1..{v}")
        blocks.append(sum(1 << (p - 1) for p in pts))
    if len(set(blocks)) != len(blocks):
        sys.exit("repeated block")
    full = (1 << v) - 1
    on = [[i for i, m in enumerate(blocks) if m >> p & 1] for p in range(v)]
    for a in range(v):
        sa = set(on[a])
        for b in range(a + 1, v):
            union = 0
            for i in on[b]:
                if i in sa:
                    union |= blocks[i]
            if union != full:
                c = next(c for c in range(v) if not union >> c & 1)
                sys.exit(f"NOT A COVERING: triple {{{a + 1},{b + 1},{c + 1}}} is in no block")
    print(f"COVERING: ({v},{k},3) with {len(blocks)} blocks")


if __name__ == "__main__":
    main()
