#!/usr/bin/env python3
"""Geometric seeds: coverings by planes of PG(3,q), t = 3.

Any three points of PG(3,q) lie in a plane. Give the points integer weights 0..2 of total V such that
every plane has weight <= K; replacing a point of weight w by w copies and padding every plane to K
points gives a (V,K,3) covering with at most q^3+q^2+q+1 blocks. Planes of weight <= 2 are dropped.
Annealing looks for weights that keep the bound and make the light planes cheap to absorb.

usage: pg_seeds.py V K COUNT OUTDIR [--seed S] [--q 5] [--steps 3000000]
"""
import argparse
import random
from itertools import product
from pathlib import Path

import numpy as np
from numba import njit


def field(q):
    """Addition and multiplication tables of GF(q), q prime or q in (4, 8)."""
    if q in (4, 8):  # characteristic 2: elements are bit vectors, product modulo x^2+x+1 or x^3+x+1
        poly, e = {4: 0b111, 8: 0b1011}[q], {4: 2, 8: 3}[q]
        def mul(a, b):
            r = 0
            for i in range(e):
                if b >> i & 1: r ^= a << i
            for i in range(2 * e - 2, e - 1, -1):
                if r >> i & 1: r ^= poly << (i - e)
            return r
        return [[a ^ b for b in range(q)] for a in range(q)], [[mul(a, b) for b in range(q)] for a in range(q)]
    if any(q % d == 0 for d in range(2, q)):
        raise SystemExit(f"GF({q}) not supported")
    return [[(a + b) % q for b in range(q)] for a in range(q)], [[a * b % q for b in range(q)] for a in range(q)]


def geometry(q):
    """Point-plane incidence of PG(3,q); planes are dual points (dot product zero)."""
    add, mul = field(q)
    pts = [p for p in product(range(q), repeat=4) if any(p) and next(x for x in p if x) == 1]
    I = np.zeros((len(pts), len(pts)), bool)
    for i, a in enumerate(pts):
        for j, b in enumerate(pts):
            d = 0
            for x, y in zip(a, b):
                d = add[d][mul[x][y]]
            I[i, j] = d == 0
    n = q * q + q + 1
    assert (I.sum(0) == n).all() and (I.sum(1) == n).all(), "incidence check failed"
    return I


@njit(cache=True)
def anneal(on, npl, cost, V, K, steps, seed, t0, t1, wmax, bonus):
    np.random.seed(seed)
    n = on.shape[0]
    w = np.zeros(n, np.int64)
    s = np.zeros(npl, np.int64)
    tot = 0
    while tot < V:
        p = np.random.randint(n)
        if w[p] < wmax:
            w[p] += 1
            tot += 1
            for l in on[p]:
                s[l] += 1
    bestw, beste = w.copy(), 1e18
    e = 0.0
    for l in range(npl):
        e += cost[s[l]]
    d = np.zeros(npl, np.int64)
    for it in range(steps):
        T = t0 * (t1 / t0) ** (it / steps)
        a, b = np.random.randint(n), np.random.randint(n)
        if a == b or w[a] == 0 or w[b] >= wmax:
            continue
        for l in on[a]:
            d[l] -= 1
        for l in on[b]:
            d[l] += 1
        de = 0.0
        for l in on[a]:
            if d[l] != 0:
                de += cost[s[l] + d[l]] - cost[s[l]]
        for l in on[b]:
            if d[l] != 0:
                de += cost[s[l] + d[l]] - cost[s[l]]
        de += bonus * ((w[a] == 2) - (w[b] == 1))
        if de <= 0 or np.random.random() < np.exp(-de / T):
            for l in on[a]:
                s[l] += d[l]; d[l] = 0
            for l in on[b]:
                s[l] += d[l]; d[l] = 0
            w[a] -= 1
            w[b] += 1
            e += de
            if e < beste - 1e-9:
                beste = e
                bestw = w.copy()
        else:
            for l in on[a]:
                d[l] = 0
            for l in on[b]:
                d[l] = 0
    return bestw, beste


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("V", type=int); ap.add_argument("K", type=int); ap.add_argument("COUNT", type=int); ap.add_argument("OUT")
    ap.add_argument("--seed", type=int, default=1); ap.add_argument("--q", type=int, default=5)
    ap.add_argument("--steps", type=int, default=3000000); ap.add_argument("--wmax", type=int, default=2)
    ap.add_argument("--bonus", default="0,0.3,0.6,1,1.5", help="comma-separated rewards per doubled point to sample from")
    a = ap.parse_args()
    I = geometry(a.q)
    n = len(I)
    on = np.array([np.nonzero(r)[0] for r in I])
    out = Path(a.OUT); out.mkdir(parents=True, exist_ok=True)
    rng = random.Random(a.seed)
    done = tries = 0
    while done < a.COUNT and tries < a.COUNT * 10:
        tries += 1
        power = rng.choice([0.7, 1.0, 1.4])
        bonus = rng.choice([float(x) for x in a.bonus.split(",")])  # reward per doubled point
        base = np.array([0.0 if s <= 2 else ((s - 2) / (a.K - 2)) ** power for s in range(2 * a.V + 2)])
        for s in range(a.K + 1, len(base)):
            base[s] = 1 + 1.5 * (s - a.K) ** 1.5
        w, e = anneal(on, n, base, a.V, a.K, a.steps, rng.randrange(2**31), 0.7, 0.03, a.wmax, bonus)
        size = I.astype(np.int64) @ w
        if size.max() > a.K:
            continue
        label, nxt = {}, 1
        for p in range(n):
            label[p] = list(range(nxt, nxt + w[p])); nxt += int(w[p])
        rows = set()
        for l in range(n):
            if size[l] <= 2:
                continue
            blk = [x for p in np.nonzero(I[l])[0] for x in label[p]]
            blk += rng.sample([x for x in range(1, a.V + 1) if x not in blk], a.K - len(blk))
            rows.add(tuple(sorted(blk)))
        name = out / f"pg_{a.V}_{a.K}_{a.seed}_{done:03d}.txt"
        name.write_text("".join(" ".join(map(str, r)) + "\n" for r in sorted(rows)), newline="\n")
        h = np.bincount(size)
        print(name.name, "blocks", len(rows), "power", power, "bonus", bonus, "doubled", int((w == 2).sum()), "plane sizes", {i: int(c) for i, c in enumerate(h) if c}, flush=True)
        done += 1
    print(f"{done} seeds from {tries} attempts")


if __name__ == "__main__":
    main()
