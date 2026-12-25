#!/usr/bin/env bash
# Rebuild the certifier and rerun one mode at -O0 and -O2.
# Usage: replay.sh MODE OUTDIR   (writes OUTDIR/cert_MODE.txt)
set -euo pipefail
m="$1"; out="$(realpath "$2")"
cd "$(dirname "$0")"
CF="-std=gnu11 -Wall -Wextra -msse2 -mfpmath=sse -mno-fma -ffp-contract=off"
for o in O0 O2; do
  gcc $CF -$o -o "$out/cert_$m.$o.bin" cert_antiwick.c
  "$out/cert_$m.$o.bin" "$m" > "$out/cert_$m.$o.txt"
done
cmp "$out/cert_$m.O0.txt" "$out/cert_$m.O2.txt"
cp "$out/cert_$m.O2.txt" "$out/cert_$m.txt"
