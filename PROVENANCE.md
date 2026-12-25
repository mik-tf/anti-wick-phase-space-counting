# Provenance

This file records how the paper was made. Certificates and checks can be repeated from `code/`.

## Timeline

| Date | Step |
|---|---|
| 2026-12-25 | Analytic proofs of Lemma 1, Theorems 1 to 4, and Corollary 1 |
| 2026-12-25 | Interval C99 certifier `code/cert_antiwick.c` built at -O0 and -O2 with zero libm, FMA, x87, or hardware sqrt |
| 2026-12-25 | Independent high-precision mpmath cross-check (`code/verify_mpmath.py`) |
| 2026-12-25 | Companion introduction (`intro/intro.md`) and manuscript figures (`figures/`) |
| 2026-12-25 | Independent AI referee rounds 1 to 3 (Claude) and cross-family AI audit and verification (Gemini) (reports recorded in the private research archive) |
| 2026-12-25 | Residual-risk upgrades: outward-rounded 13-decimal formatter, paired unsabotaged controls, and 1,138-point boundary scan (`results/residual_risk_audit_2026-12-25.txt`) |
| 2026-12-25 | Independent residual-risk delta verification and release metadata staging |

## Not done

No human referee has examined the proof. MathSciNet was not accessible during the literature search. The boundary scan is a high-precision numerical check, not a proof. There is no Lean formalization.

## Authorship

The author is Michaël Perreault. The use of AI is stated in the paper.
