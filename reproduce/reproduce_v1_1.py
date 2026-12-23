#!/usr/bin/env python3
"""Rebuild the five coverings added in v1.1.0 from nothing, byte for byte.

Each search is stopped by a step count (--max-steps), never by wall-clock time, so the result does not depend on the
speed of the machine. Every random choice of the seed generators uses Python's `random` with a fixed integer key and
the numba annealer of tools/pg_seeds.py with a seed drawn from it.

Chains (every intermediate file is compared with the copy in this package):
  C(57,13,3) <= 136  PG(3,5) weighting (annealing + tabu repair) -> plane seed -> search, 449 536 steps
  C(58,13,3) <= 142  PG(3,5) weighting -> plane seed -> search with uncapped weights, 546 000 steps
  C(65,17,3) <= 83   PG(3,4) weighting -> plane seed -> search with uncapped weights, 244 000 steps
  C(76,17,3) <= 143  C(77,17,3) <= 145 (PG(3,5) seed of tools/pg_seeds.py, search 563 755 steps)
                     -> delete the point of smallest degree -> search with uncapped weights, 1 380 000 steps
  C(75,17,3) <= 141  C(77,17,3) <= 145 -> delete the point of largest degree -> search 531 183 steps -> C(76,17,3) <= 144
                     -> delete a random point -> search with uncapped weights, 1 221 000 steps

usage: python reproduce_v1_1.py COVSEARCH_EXE WORKDIR [case ...]      (cases: 57_13 58_13 65_17 76_17 75_17; default all)
exit status 0 if every file is identical to the packaged one.
"""
import hashlib, json, math, os, random, subprocess, sys, zlib
from pathlib import Path

for _v in ("OMP_NUM_THREADS", "OPENBLAS_NUM_THREADS", "MKL_NUM_THREADS", "NUMBA_NUM_THREADS"):
    os.environ[_v] = "1"
import numpy as np

HERE = Path(__file__).resolve().parent
PKG = HERE.parent
sys.path.insert(0, str(HERE / "tools"))
import pg_seeds as P  # noqa: E402  (unchanged from v1.0.0)

sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
UNCAP = ["--wcap", "1048576", "--local-min", "0"]
_geom = {}


# ---------------------------------------------------------------- weighted plane seeds (as in the phase-2 scripts)
def geom(q):
    if q not in _geom:
        I = P.geometry(q)
        _geom[q] = (I, np.array([np.nonzero(r)[0] for r in I]))
    return _geom[q]


def sizes(q, w):
    return geom(q)[0].astype(np.int64) @ w


def cost(V, K, power, pen=1.5):
    base = np.array([0.0 if s <= 2 else ((s - 2) / (K - 2)) ** power for s in range(2 * V + 2)])
    for s in range(K + 1, len(base)):
        base[s] = max(base[s], 1.0) + pen * (s - K) ** 1.5
    return base


def anneal(q, V, K, rng, steps, power, bonus, pen=1.5):
    I, on = geom(q)
    w, _ = P.anneal(on, len(I), cost(V, K, power, pen), V, K, steps, rng.randrange(2**31), 0.7, 0.03, 2, bonus)
    return np.array(w, dtype=np.int64)


def repair(q, w, K, rng, max_moves=3000, tenure=12):
    """Tabu search on single-copy moves minimising the total plane overload."""
    I, _ = geom(q)
    Ii = I.astype(np.float64)
    n = len(w); w = w.copy(); tabu = np.zeros(n, np.int64); best_over = None
    for m in range(max_moves):
        s = np.rint(Ii @ w).astype(np.int64)
        over = int(np.maximum(s - K, 0).sum())
        if over == 0: return w
        best_over = over if best_over is None else min(best_over, over)
        ge = (s >= K).astype(np.float64); gt = (s > K).astype(np.float64)
        c1 = Ii @ ge; c2 = Ii @ gt
        A = (Ii * ge) @ Ii.T; B = (Ii * gt) @ Ii.T
        delta = np.rint((c1[None, :] - A) - (c2[:, None] - B))
        bad = (w[:, None] == 0) | (w[None, :] >= 2) | np.eye(n, dtype=bool)
        is_tabu = (tabu[None, :] > m) & ~((over + delta) < best_over)
        delta = np.where(bad | is_tabu, 1e9, delta)
        best = delta.min()
        if best >= 1e9: return None
        cand = np.argwhere(delta == best)
        a, b = cand[rng.randrange(len(cand))]
        w[a] -= 1; w[b] += 1
        tabu[a] = m + tenure + rng.randrange(4)
    return None


def plane_seed(q, w, V, K, rng, path):
    I, _ = geom(q)
    s = sizes(q, w)
    label, nxt = {}, 1
    for p in range(len(w)):
        label[p] = list(range(nxt, nxt + int(w[p]))); nxt += int(w[p])
    assert nxt - 1 == V and s.max() <= K
    rows = {}
    for l in range(len(I)):
        if s[l] <= 2: continue
        blk = [x for p in np.nonzero(I[l])[0] for x in label[p]]
        blk += rng.sample([x for x in range(1, V + 1) if x not in blk], K - len(blk))
        rows[tuple(sorted(blk))] = True
    write(sorted(rows), path)
    return path


def write(rows, path):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text("".join(" ".join(map(str, r)) + "\n" for r in rows), newline="\n")
    return Path(path)


def weighting_c2(q, V, K, rng):
    """campaign2.weighting(): power and bonus drawn from rng, 600 000 annealing steps, then tabu repair."""
    power = rng.choice([0.7, 1.0, 1.4]); bonus = rng.choice([0.0, 1.0, 2.5])
    w = anneal(q, V, K, rng, 600000, power, bonus)
    if sizes(q, w).max() > K: w = repair(q, w, K, rng)
    return w


def key(*parts):
    return zlib.crc32("/".join(map(str, parts)).encode())


# ---------------------------------------------------------------- point deletion (as in the phase-2 scripts)
def delete_point(src, v, rng, how, out):
    """Delete one point x of a (v,k,3) covering; each block through x gets a random new point; relabel to 1..v-1."""
    B = [list(map(int, l.split())) for l in open(src) if l.strip()]
    deg = {x: 0 for x in range(1, v + 1)}
    for b in B:
        for x in b: deg[x] += 1
    # all three are evaluated, as in the original code, so the random draws are the same for every `how`
    x = {"min": min(deg, key=lambda y: (deg[y], y)), "max": max(deg, key=lambda y: (deg[y], -y)), "random": rng.randrange(1, v + 1)}[how]
    rows = set()
    for b in B:
        if x in b:
            b = [y for y in b if y != x]; b.append(rng.choice([y for y in range(1, v + 1) if y != x and y not in b]))
        rows.add(tuple(sorted(y - (y > x) for y in b)))
    return write(sorted(rows), out), x


# ---------------------------------------------------------------- search
def search(exe, v, k, child, steps, d, extra=()):
    d = Path(d)
    if d.exists(): sys.exit(f"{d} exists; use a new WORKDIR")
    cmd = [str(exe), "search", "--v", str(v), "--k", str(k), "--t", "3", "--target", "1", "--max-steps", str(steps),
           "--threads", "1", "--seed", "1", "--dir", str(d), "--report", "9999", "--checkpoint", "9999", "--child", str(child), *extra]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode not in (0, 3): sys.exit(f"search failed: {r.stderr[-500:]}")
    res = json.loads(r.stdout.strip().splitlines()[-1])
    assert res["steps"] == steps, res
    return res, " ".join(cmd[1:])


# ---------------------------------------------------------------- the five cases
def run(exe, W, case, log):
    def check(label, path, ref):
        same = Path(path).exists() and sha(path) == sha(PKG / ref)
        log.append(dict(case=case, file=label, produced=str(path), sha256=sha(path) if Path(path).exists() else None, packaged=ref, identical=same))
        print(f"  {label:42s} {'identical' if same else 'DIFFERENT'}  {log[-1]['sha256']}")
        return same

    if case == "57_13":
        v, k, q = 57, 13, 5
        rng = random.Random(55_000 + 1000 * v + 10 * 10 + int(0.7 * 10))   # campaign 1, job B2, power 0.7, seed index 10
        bonus = rng.choice([0.0, 1.0, 2.5])
        w = anneal(q, v, k, rng, 600000, 0.7, bonus)
        if sizes(q, w).max() > k: w = repair(q, w, k, rng)
        s = plane_seed(q, w, v, k, rng, W / "57_13/seed.txt")
        check("seed C(57,13): seeds/v1.1/seed_57_13.txt", s, "seeds/v1.1/seed_57_13.txt")
        search(exe, v, k, s, 449536, W / "57_13/run")   # archived defaults (weight cap 8, weights raised at local minima)
        return check("C(57,13,3) <= 136", W / "57_13/run/cover_57_13_3_136.txt", "coverings/C_57_13_3_136.txt")

    if case in ("58_13", "65_17"):
        part, q, v, k, i, steps = {"58_13": ("C2", 5, 58, 13, 15, 546000), "65_17": ("B6", 4, 65, 17, 1, 244000)}[case]
        rng = random.Random(key(part, q, v, k, i))
        w = weighting_c2(q, v, k, rng)
        s = plane_seed(q, w, v, k, rng, W / f"{case}/seed.txt")
        check(f"seed C({v},{k}): seeds/v1.1/seed_{case}.txt", s, f"seeds/v1.1/seed_{case}.txt")
        b = {"58_13": 142, "65_17": 83}[case]
        search(exe, v, k, s, steps, W / f"{case}/run", UNCAP)
        return check(f"C({v},{k},3) <= {b}", W / f"{case}/run/cover_{v}_{k}_3_{b}.txt", f"coverings/C_{v}_{k}_3_{b}.txt")

    # (77,17) <= 145, the common source of the two remaining cases (session-2 screen, tools/pg_seeds.py)
    src = W / "77_17/C_77_17_3_145.txt"
    if not src.exists():
        g = subprocess.run([sys.executable, str(HERE / "tools/pg_seeds.py"), "77", "17", "3", str(W / "77_17/seeds"), "--q", "5",
                            "--steps", "600000", "--bonus", "0,1,2.5", "--seed", "7717"], capture_output=True, text=True)
        if g.returncode: sys.exit(g.stderr[-500:])
        s = W / "77_17/seeds/pg_77_17_7717_000.txt"
        check("seed C(77,17): seeds/v1.1/pg_77_17_7717_000.txt", s, "seeds/v1.1/pg_77_17_7717_000.txt")
        search(exe, 77, 17, s, 563755, W / "77_17/run")
        f = W / "77_17/run/cover_77_17_3_145.txt"
        check("C(77,17,3) <= 145 (intermediate)", f, "seeds/v1.1/C_77_17_3_145.txt")
        src.write_bytes(f.read_bytes())   # the file name enters the random key of the deletion
    if case == "76_17":
        s, _ = delete_point(src, 77, random.Random(key("B4d", src.name, "min")), "min", W / "76_17/seed.txt")
        check("seed C(76,17): seeds/v1.1/seed_76_17.txt", s, "seeds/v1.1/seed_76_17.txt")
        search(exe, 76, 17, s, 1380000, W / "76_17/run", UNCAP)
        return check("C(76,17,3) <= 143", W / "76_17/run/cover_76_17_3_143.txt", "coverings/C_76_17_3_143.txt")
    if case == "75_17":
        mid = W / "75_17/C_76_17_3_144.txt"
        s, _ = delete_point(src, 77, random.Random(zlib.crc32(f"{src.name}/max".encode())), "max", W / "75_17/seed144.txt")   # campaign 1, job B3
        check("seed C(76,17): seeds/v1.1/seed_76_17_from_77_max.txt", s, "seeds/v1.1/seed_76_17_from_77_max.txt")
        search(exe, 76, 17, s, 531183, W / "75_17/run144")   # archived defaults
        f = W / "75_17/run144/cover_76_17_3_144.txt"
        check("C(76,17,3) <= 144 (intermediate)", f, "seeds/v1.1/C_76_17_3_144.txt")
        mid.write_bytes(f.read_bytes())
        s, _ = delete_point(mid, 76, random.Random(key("B4d", mid.name, "random")), "random", W / "75_17/seed.txt")
        check("seed C(75,17): seeds/v1.1/seed_75_17.txt", s, "seeds/v1.1/seed_75_17.txt")
        search(exe, 75, 17, s, 1221000, W / "75_17/run", UNCAP)
        return check("C(75,17,3) <= 141", W / "75_17/run/cover_75_17_3_141.txt", "coverings/C_75_17_3_141.txt")
    raise SystemExit(f"unknown case {case}")


def main():
    exe, W = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
    cases = sys.argv[3:] or ["57_13", "58_13", "65_17", "76_17", "75_17"]
    W.mkdir(parents=True, exist_ok=True)
    log = []
    for c in cases:
        print(c)
        run(exe, W, c, log)
    (W / "reproduction.json").write_text(json.dumps(dict(engine=str(exe), engine_sha256=sha(exe), python=sys.version.split()[0],
                                                         numpy=np.__version__, files=log), indent=1))
    bad = [x for x in log if not x["identical"]]
    print("all files identical" if not bad else f"{len(bad)} file(s) differ")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
