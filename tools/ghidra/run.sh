#!/bin/sh
# Usage: tools/ghidra/run.sh <image name without -decrypted.bin> <output dir>
#    or: tools/ghidra/run.sh <image file> <output dir> <base address>
# Example: tools/ghidra/run.sh KS-S16Pt_v255 analysis/controller/2.55
#          tools/ghidra/run.sh firmware/bms/KSS16+A_v219_id1049.bin analysis/bms/2.19 0x08003000
# Files reach the output dir only if every step worked. After a failure only ghidra.log is written there.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); mkdir -p "$2"; O=$(cd "$2" && pwd)
B=${3:-0x08008000}
if [ -n "$3" ]; then I=$1; else I=$R/firmware/controller/$1-decrypted.bin; fi
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; W=$T/out; mkdir "$W" "$T/project"
if [ -f "$O/symbols.json" ]; then cp "$O/symbols.json" "$W/"; fi
"$R/.venv/bin/python" "$R/tools/restore_ram.py" "$I" "$W" "$B"
JAVA_HOME=$(ls -d "$R"/.tools/jdk-*/Contents/Home | head -1); export JAVA_HOME
S=0
"$(ls -d "$R"/.tools/ghidra_*/ | head -1)support/analyzeHeadless" "$T/project" ks -import "$I" -processor ARM:LE:32:Cortex \
 -loader BinaryLoader -loader-baseAddr "$B" -scriptPath "$R/tools/ghidra" -preScript ImportKS.java "$W" "$B" \
 -postScript SeedKS.java "$W" -postScript ExportKS.java "$W" -max-cpu 3 > "$W/ghidra.log" 2>&1 || S=$?
cp "$W/ghidra.log" "$O/ghidra.log"
# Ghidra exits with 0 even when a script fails, so the log has to be checked too
if [ "$S" -ne 0 ] || grep -q 'SCRIPT ERROR' "$W/ghidra.log" || ! grep -q 'ExportKS.java> exported' "$W/ghidra.log"; then
  grep -E 'ERROR|Exception' "$W/ghidra.log" | head >&2 || true
  echo "failed: $O was not updated; see ghidra.log there" >&2; exit 1
fi
grep -E 'switch tables|seeded|corrected|cut short|exported' "$W/ghidra.log"
cp "$W"/* "$O/"
