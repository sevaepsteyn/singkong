#!/bin/sh
# Usage: tools/ghidra/run.sh <image name without -decrypted.bin> <output dir>
#    or: tools/ghidra/run.sh <image file> <output dir> <base address>
# Example: tools/ghidra/run.sh KS-S16Pt_v255 analysis/controller-2.55
#          tools/ghidra/run.sh firmware/bms/KSS16+A_v219_id1049.bin analysis/bms-2.19 0x08003000
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); O=$2; mkdir -p "$O"; O=$(cd "$O" && pwd)
B=${3:-0x08008000}
if [ -n "$3" ]; then I=$1; else I=$R/firmware/controller-decrypted/$1-decrypted.bin; fi
"$R/.venv/bin/python" "$R/tools/restore_ram.py" "$I" "$O" "$B"
JAVA_HOME=$(ls -d "$R"/.tools/jdk-*/Contents/Home | head -1); export JAVA_HOME
P=$(mktemp -d); trap 'rm -rf "$P"' EXIT
"$(ls -d "$R"/.tools/ghidra_*/ | head -1)support/analyzeHeadless" "$P" ks -import "$I" -processor ARM:LE:32:Cortex \
 -loader BinaryLoader -loader-baseAddr "$B" -scriptPath "$R/tools/ghidra" -preScript ImportKS.java "$O" "$B" \
 -postScript SeedKS.java "$O" -postScript ExportKS.java "$O" -max-cpu 3 > "$O/ghidra.log" 2>&1 || { tail -30 "$O/ghidra.log"; exit 1; }
grep -E 'switch tables|seeded|exported|ERROR|Exception' "$O/ghidra.log" | head
