#!/usr/bin/env bash
# Create a Ghidra project for Morrowind.exe, analyse it, seed it with the
# function starts from build/function_index.json (and optional reference
# names), and export Ghidra's function list.
#
#   tools/ghidra_import.sh [work-dir]          (default: ../mw_decomp-work)
#
# Needs: MW_IMAGE, Ghidra's analyzeHeadless on PATH (or GHIDRA_HOME), JDK 21.
# Optional: MW_REF_NAMES (JSON {address: name}) to label functions.
# The project contains a copy of the game binary: never commit the work dir.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
root="$(dirname "$here")"
work="${1:-$root/../mw_decomp-work}"
: "${MW_IMAGE:?set MW_IMAGE to your Morrowind.exe}"

headless="$(command -v analyzeHeadless || true)"
[ -z "$headless" ] && [ -n "${GHIDRA_HOME:-}" ] && headless="$GHIDRA_HOME/support/analyzeHeadless"
[ -x "$headless" ] || { echo "analyzeHeadless not found: put Ghidra's support/ on PATH or set GHIDRA_HOME" >&2; exit 1; }

python3 "$here/check_image.py" --image "$MW_IMAGE"
mkdir -p "$work/ghidra"
seeds="$work/seeds.tsv"
python3 - "$root/build/function_index.json" "${MW_REF_NAMES:-}" > "$seeds" <<'EOF'
import json, sys, os
idx = json.load(open(sys.argv[1]))["functions"]
names = json.load(open(sys.argv[2])) if len(sys.argv) > 2 and sys.argv[2] and os.path.isfile(sys.argv[2]) else {}
for addr, _size in idx:
    print(addr + ("\t" + names[addr] if addr in names else ""))
EOF

"$headless" "$work/ghidra" Morrowind \
  -import "$MW_IMAGE" -overwrite \
  -scriptPath "$here/ghidra" \
  -postScript MwSeedAndExport.java "$seeds" "$work/ghidra_functions.tsv" \
  -analysisTimeoutPerFile 7200 \
  -log "$work/ghidra_import.log"

echo
echo "Ghidra project: $work/ghidra/Morrowind.gpr"
echo "function list:  $work/ghidra_functions.tsv"
