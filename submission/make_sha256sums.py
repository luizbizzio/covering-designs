#!/usr/bin/env python3
"""Writes SHA256SUMS for every file in the package (run from the package root)."""
import hashlib
from pathlib import Path
root = Path(__file__).resolve().parent.parent
skip = {"SHA256SUMS"}
files = sorted(p for p in root.rglob("*") if p.is_file() and p.name not in skip
               and not any(x in p.parts for x in (".git", "__pycache__", "work")))
lines = [f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.relative_to(root).as_posix()}" for p in files]
(root / "SHA256SUMS").write_text("\n".join(lines) + "\n", encoding="ascii", newline="\n")
print(len(lines), "files hashed")
