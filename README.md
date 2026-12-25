# Sharp phase-space counting bounds for power-type anti-Wick operators

Michaël Perreault (ORCID 0009-0003-0017-7658), Independent researcher

Version 1.0.1, 2026-12-25.

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25641768.svg)](https://doi.org/10.5281/zenodo.25641768)

Analytic proofs and directed-rounding C99 interval certificates for sharp phase-space eigenvalue counting bounds of power-type anti-Wick (Toeplitz, Berezin) operators on Bargmann-Fock space over C^d.

## Main results

- **Sharp threshold (Theorem 1):** For the anti-Wick operator with symbol |z|^(2p) (p > -d; ln|z|^2 at p = 0) on Bargmann-Fock space over C^d, the Pólya-type counting bound N(lambda) <= V(lambda) holds at every energy if and only if p >= 2 - d, strictly except at d = p = 1.
- **General radial criterion and Riesz means (Theorem 2, Corollary 1):** The counting bound with constant one holds for every monotone radial symbol F(|z|^2) with r^(d-1)|F'(r)| nondecreasing, and implies sharp sub-unit Riesz-mean bounds for 0 < sigma < 1.
- **Ground-state regime (Theorem 3):** For -d < p <= 1 - d (and all -1 < p < 1 when d = 1), the supremum K(d,p) = sup_lambda N/V is attained at the ground state, with K(d, 1-d) = d / ((d-1)!)^(1/(d-1)) increasing from 2 to e for d >= 2.
- **Staircase maximisers (Theorem 4):** For d >= 2 and 1 - d < p < 2 - d, the maximising level climbs through all integers across switching roots p_k, with quadratic borderline excess K(d,p) - 1 ~ (3d / (8(d-1))) (2 - d - p)^2 as p -> (2 - d)-.

## Contents

- `anti-wick-phase-space-counting.pdf` and `paper.md`: the research manuscript.
- `intro/`: plain-language companion introduction (`intro/intro.md`, `intro/intro.pdf`).
- `figures/`: manuscript and introduction figures (`PDF` and `PNG`).
- `code/`: zero-libm directed-rounding C99 interval certifier (`cert_antiwick.c`), `run_all.sh`, `replay.sh`, `verify_mpmath.py`, `generate_figures.py`, and `c99_guard.log`.
- `results/`: certified outputs (`cert_roots.txt`, `cert_staircase.txt`, `cert_polya.txt`, `cert_endpoint.txt`), `sabotage.txt`, `verify_mpmath.txt`, `residual_risk_audit_2026-12-25.txt`, and `SHA256SUMS`.
- `PROVENANCE.md`: timeline and authorship record.

## Verification

On x86-64 Linux with `gcc`, `binutils`, and Python 3 with `mpmath`:

```bash
bash code/run_all.sh
```

This compiles `code/cert_antiwick.c` at both `-O0` and `-O2` with `-std=gnu11 -msse2 -mfpmath=sse -mno-fma -ffp-contract=off`, verifies zero `libm`, zero FMA, zero x87, and zero hardware square root instructions, confirms byte-identical `-O0` and `-O2` transcripts for all four certificate modes, runs paired passing controls and failing sabotage checks, and executes `code/verify_mpmath.py`.

## Cite as

Michaël Perreault (2026). *Sharp phase-space counting bounds for power-type anti-Wick operators*, version 1.0.1 (DOI: [10.5281/zenodo.25641768](https://doi.org/10.5281/zenodo.25641768)). URL: https://github.com/mik-tf/anti-wick-phase-space-counting

## Licenses

The manuscripts and figures are under CC BY 4.0 (`LICENSE-paper.md`). The code is under the MIT license (`LICENSE`).
