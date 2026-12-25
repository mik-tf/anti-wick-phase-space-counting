#!/usr/bin/env bash
# Build at -O0 and -O2, compare transcripts byte for byte, run the sabotage tests and
# the independent mpmath check, write results/SHA256SUMS.
set -euo pipefail
cd "$(dirname "$0")"
OUT=../results
B="$PWD/build"
mkdir -p "$OUT" "$B"
CF="-std=gnu11 -Wall -Wextra -msse2 -mfpmath=sse -mno-fma -ffp-contract=off"
gcc $CF -O0 -o "$B/cert_O0" cert_antiwick.c
gcc $CF -O2 -o "$B/cert_O2" cert_antiwick.c
G="$PWD/c99_guard.log"
: > "$G"
for o in O0 O2; do
  if nm -u "$B/cert_$o" | grep -E ' (log|exp|pow|sqrt|lgamma|tgamma|fma|fesetround)'; then
    echo "libm symbol found"; exit 1
  fi
  dis="$(objdump -d "$B/cert_$o")"
  fma="$(grep -ciE '\bv?fn?m(add|sub)' <<< "$dis" || true)"
  x87="$(grep -cE '\bf(ld|st|mul|add|div|sub)[a-z]*\b' <<< "$dis" || true)"
  hwsqrt="$(grep -ciE '\b(v?sqrt[sp][sd]|fsqrt)' <<< "$dis" || true)"
  echo "$o: FMA=$fma x87=$x87 hwsqrt=$hwsqrt libm=0" | tee -a "$G"
  if [ "$fma" != 0 ] || [ "$x87" != 0 ] || [ "$hwsqrt" != 0 ]; then
    echo "FMA, x87 or hardware square root instruction found"; exit 1
  fi
done
for m in roots staircase polya endpoint; do
  "$B/cert_O0" $m > "$B/$m.O0.txt"
  "$B/cert_O2" $m > "$OUT/cert_$m.txt"
  cmp "$B/$m.O0.txt" "$OUT/cert_$m.txt"
  h0="$(sha256sum < "$B/$m.O0.txt" | cut -c1-64)"
  h2="$(sha256sum < "$OUT/cert_$m.txt" | cut -c1-64)"
  if [ "$h0" != "$h2" ]; then echo "$m: transcripts differ"; exit 1; fi
  echo "$m: -O0 == -O2 (sha256=$h2)" >> "$G"
  tail -n 1 "$OUT/cert_$m.txt"
done
: > "$OUT/sabotage.txt"
for m in control-threshold control-constant control-root; do
  "$B/cert_O2" "$m" >> "$OUT/sabotage.txt" || exit 1
done
for m in sabotage-threshold sabotage-constant sabotage-root; do
  rc=0; "$B/cert_O2" "$m" >> "$OUT/sabotage.txt" || rc=$?
  if [ "$rc" != 1 ]; then echo "$m was NOT caught (exit $rc)"; exit 1; fi
done
cat "$OUT/sabotage.txt"
python3 verify_mpmath.py > "$OUT/verify_mpmath.txt"
tail -n 1 "$OUT/verify_mpmath.txt"
rm -r "${B:?}"
cd ..
sha256sum code/*.c code/*.py code/*.sh code/c99_guard.log results/*.txt > results/SHA256SUMS
echo "ALL PASS"
