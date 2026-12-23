#!/usr/bin/env python3
"""Novelty audit: best known upper bound for each target C(v,k,3), direct and implied.

usage: novelty_audit.py GH_DIR LJCR_COVERDATA KOROL_RECORDS_CSV USER_REPORTED_JSON EXTRA_DIR

A bound for (v',k') with v' >= v and k' <= k implies the same bound for (v,k), because deleting
points and enlarging blocks keep a covering valid. The audit takes the minimum over all such cells
and all sources. Sources:
  ljcr      LJCR v1.2.1 coverdata.json (frozen March 2026)
  live16nov quantavane-benchmark cells.jsonl (copy of coveringrepository.com, 16 Nov 2026)
  korol     Korol, Zenodo 10.5281/zenodo.25539694 (2026-12-22): blocks, and previous_blocks
            (coveringrepository.com snapshot of 2026-12-22) for each cell it improved
  user      values read from coveringrepository.com by the user on 2026-12-23
  files     any covering file in GH_DIR or EXTRA_DIR whose name encodes v,k,3: counted here and
            verified with verify.py when it would match or beat a target
Prints JSON.
"""
import csv, json, re, subprocess, sys
from pathlib import Path

gh, ljcr_path, korol_path, user_path, extra = sys.argv[1:6]
ROOT = Path(__file__).resolve().parent.parent
TARGETS = {(56, 13): 133, (57, 13): 137, (68, 15): 145, (69, 15): 146, (70, 15): 148, (75, 17): 142}
VMAX = 99
cells = {}  # (v,k) -> list of (size, source, detail)

def add(v, k, size, src, detail=""):
    if 3 <= k < v <= VMAX: cells.setdefault((v, k), []).append((int(size), src, detail))

for n, e in json.load(open(ljcr_path, encoding="utf-8")).items():
    v, k, t = map(int, n[2:-1].split(","))
    if t == 3: add(v, k, e["size"], "ljcr")
for line in open(Path(gh) / "arhancanli__quantavane-benchmark/families/covering-design/cells.jsonl", encoding="utf-8"):
    c = json.loads(line); p = c["params"]
    if c.get("variant") is None and p.get("m", p["t"]) == p["t"] and p["t"] == 3:
        add(p["v"], p["k"], c["best"], "live16nov", c.get("holder", ""))
for r in csv.DictReader(open(korol_path, encoding="utf-8")):
    if r["t"] == "3":
        add(int(r["v"]), int(r["k"]), r["blocks"], "korol", r["file"])
        add(int(r["v"]), int(r["k"]), r["previous_blocks"], "repo20261222", r["previous_credit"])
for key, size in json.load(open(user_path, encoding="utf-8"))["values"].items():
    v, k, t = map(int, key.split(","))
    add(v, k, size, "user20261223")

pat = re.compile(r"(?<!\d)C?_?(\d{2})[_,\- ](\d{1,2})[_,\- ]3(?:[_,\- ]3)?(?:[_=\- ]b?(\d{2,4}))?\.(?:txt|cov|dat)$")
files = []
for base in (Path(gh), Path(extra)):
    for f in base.rglob("*"):
        if ".git" in f.parts or not f.is_file(): continue
        m = pat.search(f.name)
        if not m or "log" in f.name.lower(): continue
        v, k = int(m[1]), int(m[2])
        if not any(v >= tv and k <= tk for tv, tk in TARGETS): continue
        try: n = sum(1 for l in f.read_text(errors="ignore").splitlines() if re.match(r"\s*\d", l))
        except OSError: continue
        if n: files.append((v, k, n, f))

out = {"targets": []}
for (tv, tk), ours in sorted(TARGETS.items()):
    best = []
    for (v, k), lst in cells.items():
        if v >= tv and k <= tk:
            for size, src, det in lst:
                best.append({"size": size, "cell": f"C({v},{k},3)", "source": src, "detail": det})
    checked = []
    for v, k, n, f in files:
        if v >= tv and k <= tk and n <= ours:
            r = subprocess.run([sys.executable, str(ROOT / "verify.py"), str(v), str(k), "3", str(f)],
                               capture_output=True, text=True)
            ok = r.returncode == 0
            checked.append({"file": str(f), "cell": f"C({v},{k},3)", "lines": n, "valid": ok})
            if ok: best.append({"size": n, "cell": f"C({v},{k},3)", "source": "file", "detail": str(f)})
    best.sort(key=lambda b: b["size"])
    direct = [b for b in best if b["cell"] == f"C({tv},{tk},3)"]
    out["targets"].append({
        "target": f"C({tv},{tk},3)", "ours": ours,
        "best_direct": direct[0] if direct else None,
        "best_implied": best[0] if best else None,
        "best_other_cell": next((b for b in best if b["cell"] != f"C({tv},{tk},3)"), None),
        "files_at_or_below_ours": checked,
        "novel": bool(best) and ours < best[0]["size"],
    })
out["cells_loaded"] = len(cells); out["files_seen"] = len(files)
print(json.dumps(out, indent=1))
