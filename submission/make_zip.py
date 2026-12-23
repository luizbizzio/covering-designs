#!/usr/bin/env python3
"""Builds ../covering-upper-bounds-2026-12-23.zip from the package, with fixed timestamps."""
import zipfile
from pathlib import Path
root = Path(__file__).resolve().parent.parent
out = root.parent / f"{root.name}.zip"
files = sorted(p for p in root.rglob("*") if p.is_file()
               and not any(x in p.parts for x in (".git", "__pycache__", "work")))
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
    for p in files:
        info = zipfile.ZipInfo(f"{root.name}/{p.relative_to(root).as_posix()}", (2026, 12, 23, 0, 0, 0))
        info.compress_type = zipfile.ZIP_DEFLATED
        z.writestr(info, p.read_bytes())
print(out, len(files), "files")
