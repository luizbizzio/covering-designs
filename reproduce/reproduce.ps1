# Rebuilds the four v1.0.0 coverings and the five v1.1.0 coverings from nothing and checks them against the published files.
# Tested on Windows 11, MSVC 19.44 (Visual Studio 2022 Build Tools), CMake 4.4, Python 3.13.17,
# numpy 2.4.2, numba 0.64.0. Run from this folder:  powershell -ExecutionPolicy Bypass -File reproduce.ps1
$ErrorActionPreference = "Stop"
$here = $PSScriptRoot
$pkg = Split-Path $here -Parent
$work = Join-Path $here "work"
New-Item -ItemType Directory -Force $work | Out-Null

cmake -S $here -B (Join-Path $work "build") -G "Visual Studio 17 2022" | Out-Null
cmake --build (Join-Path $work "build") --config Release | Out-Null
$exe = Join-Path $work "build\Release\covsearch.exe"

$cases = @(@(56,13,133), @(57,13,137), @(69,15,146), @(75,17,142))
$fail = 0
foreach ($c in $cases) {
    $v, $k, $b = $c
    $s = $v * 100 + $k
    $d = Join-Path $work "C_${v}_${k}_3"
    if (Test-Path $d) { Remove-Item -Recurse -Force $d }
    # 1. the PG(3,5) seed (COUNT 3 allows 30 annealing attempts; the first success is seed 000)
    python (Join-Path $here "tools\pg_seeds.py") $v $k 3 (Join-Path $d "seeds") --q 5 --steps 600000 --bonus 0,1,2.5 --seed $s | Out-Null
    $seed = Join-Path $d "seeds\pg_${v}_${k}_${s}_000.txt"
    $same = (Get-FileHash $seed).Hash -eq (Get-FileHash (Join-Path $pkg "seeds\pg_${v}_${k}_${s}_000.txt")).Hash
    # 2. weighted local search from the seed: one thread, engine seed 1, five seconds
    & $exe search --v $v --k $k --t 3 --child $seed --target 1 --seconds 5 --threads 1 --dir (Join-Path $d "run") --report 9999 | Out-Null
    $cover = Join-Path $d "run\cover_${v}_${k}_3_${b}.txt"
    if (-not (Test-Path $cover)) { Write-Host "C($v,$k,3): no $b-block cover produced"; $fail++; continue }
    # 3. independent check and comparison with the published file
    $canon = Join-Path $d "canonical.txt"
    python -I (Join-Path $pkg "verification\verify.py") $v $k 3 $cover --canonical $canon | Select-Object -Last 1
    $match = (Get-FileHash $canon).Hash -eq (Get-FileHash (Join-Path $pkg "coverings\C_${v}_${k}_3_${b}.txt")).Hash
    Write-Host "C($v,$k,3) <= ${b}: seed identical=$same, cover identical to published file=$match"
    if (-not ($same -and $match)) { $fail++ }
}
if ($fail) { Write-Host "$fail case(s) differ" } else { Write-Host "all four reproduced exactly" }

# version 1.1.0: five coverings, every search stopped by step count (needs an empty work folder)
$w11 = Join-Path $work "v1_1"
if (Test-Path $w11) { Remove-Item -Recurse -Force $w11 }
python (Join-Path $here "reproduce_v1_1.py") $exe $w11
if ($LASTEXITCODE -ne 0) { $fail++ }
if ($fail) { exit 1 }
