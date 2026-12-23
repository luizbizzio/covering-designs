#!/bin/sh
# Rebuilds the four v1.0.0 and five v1.1.0 coverings on Linux or macOS. Exact reproduction was verified only with MSVC on
# Windows (reproduce.ps1). Another compiler may follow a different search path; any cover it prints
# is still checked by verify.py, and the published files never depend on this script.
set -e
here=$(cd "$(dirname "$0")" && pwd); pkg=$(dirname "$here"); work="$here/work"
mkdir -p "$work"
cmake -S "$here" -B "$work/build" -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$work/build" >/dev/null
exe="$work/build/covsearch"
for c in "56 13 133" "57 13 137" "69 15 146" "75 17 142"; do
  set -- $c; v=$1; k=$2; b=$3; s=$((v * 100 + k)); d="$work/C_${v}_${k}_3"
  rm -rf "$d"
  python3 "$here/tools/pg_seeds.py" $v $k 3 "$d/seeds" --q 5 --steps 600000 --bonus 0,1,2.5 --seed $s >/dev/null
  seed="$d/seeds/pg_${v}_${k}_${s}_000.txt"
  cmp -s "$seed" "$pkg/seeds/pg_${v}_${k}_${s}_000.txt" && sm=yes || sm=no
  "$exe" search --v $v --k $k --t 3 --child "$seed" --target 1 --seconds 5 --threads 1 --dir "$d/run" --report 9999 >/dev/null || true
  best=$(ls "$d/run" | sed -n 's/^cover_.*_\([0-9]*\)\.txt$/\1/p' | sort -n | head -1)
  python3 -I "$pkg/verification/verify.py" $v $k 3 "$d/run/cover_${v}_${k}_3_${best}.txt" --canonical "$d/canonical.txt" | tail -1
  cmp -s "$d/canonical.txt" "$pkg/coverings/C_${v}_${k}_3_${b}.txt" && m=yes || m=no
  echo "C($v,$k,3): smallest cover $best (published $b), seed identical=$sm, cover identical=$m"
done
rm -rf "$work/v1_1"
python3 "$here/reproduce_v1_1.py" "$exe" "$work/v1_1" || true
