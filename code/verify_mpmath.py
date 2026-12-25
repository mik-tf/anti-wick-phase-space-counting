"""Independent check (mpmath, 40 digits; no code shared with cert_antiwick.c).

1. recomputes the certified roots and constants and tests them against the brackets;
2. checks the integral formula for delta by quadrature;
3. recomputes eigenvalues of anti-Wick operators by integrating the symbol against the
   Gamma density and counts them directly, against the claimed bounds;
4. checks the near-threshold expansion K = 1 + 3 d eta^2 / (8 (d-1)) + o(eta^2);
5. checks the comparison theorem on symbols that are not powers.
"""
import os
from mpmath import mp, mpf, log, exp, psi, loggamma, gamma, quad, sinh, inf, findroot, factorial, binomial

mp.dps = 40
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "results")
bad = 0


def ok(c, what):
    global bad
    if not c:
        bad += 1
        print("FAIL", what)


def rows(name):
    for line in open(os.path.join(R, name)):
        if line[0] not in "#R":
            yield line.split()


def ln_m(p, x):
    return psi(0, x) if p == 0 else (loggamma(x + p) - loggamma(x)) / p


def ratio(d, k, p):
    return binomial(k + d, d) * factorial(d) * exp(-d * ln_m(p, mpf(k + d)))


def delta(d, x, p):
    a = log((x + 1) / (x + 1 - d)) / d
    return a - (1 / x if p == 0 else log(1 + p / x) / p)


n = 0
for d, k, lo, hi in rows("cert_roots.txt"):
    d, k = int(d), int(k)
    r = findroot(lambda p: delta(d, mpf(k + d), p), (mpf(lo), mpf(hi)), solver="anderson", tol=1e-60)
    ok(mpf(lo) < r < mpf(hi), ("root", d, k))
    n += 1
print("roots inside certified brackets:", n)

n = 0
for d, eta, ks, lo, hi in rows("cert_staircase.txt"):
    d, ks = int(d), int(ks)
    a, b = eta.split("/")
    p = 2 - d - mpf(a) / mpf(b)
    v = [ratio(d, k, p) for k in range(400)]
    K = max(v)
    ok(abs(v[ks] / K - 1) < mpf(10) ** -35, ("argmax", d, eta))
    ok(mpf(lo) - mpf(10) ** -13 <= K <= mpf(hi) + mpf(10) ** -13, ("K", d, eta))
    n += 1
print("constants and maximal levels confirmed:", n)

n = 0
mp.dps = 20
for d in (1, 2, 3, 5):
    for eta in ("-1.5", "-0.5", "0.25", "0.75", "1.5"):
        p = 2 - d - mpf(eta)
        if p <= -d:
            continue
        for x in (mpf(d), mpf(d) + mpf("2.5")):
            y, h, q = x + 1 - mpf(d) / 2, mpf(d) / 2, abs(p) / 2
            sh = lambda t: sinh(t) / t if t else mpf(1)
            f = lambda t: exp(-y * t) * (sh(h * t) - exp(mpf(eta) * t / 2) * sh(q * t))
            I = quad(f, [0, 1, 4, 16, 64, 200])
            ok(abs(I - delta(d, x, p)) < mpf(10) ** -12, ("integral", d, eta, x))
            n += 1
print("integral formula confirmed at", n, "points")

n = 0
for d in (1, 2, 3):
    for p in (mpf(2 - d), mpf(2 - d) - mpf(1) / 2, mpf(2 - d) + mpf(3) / 4):
        F = (lambda r: log(r)) if p == 0 else (lambda r: r ** p)
        ev = [quad(lambda r: F(r) * r ** (k + d - 1) * exp(-r) / gamma(k + d), [0, 1, 5, 20, 60, inf])
              for k in range(8)]
        for k in range(8):
            ok(abs(ev[k] - (psi(0, k + d) if p == 0 else gamma(k + d + p) / gamma(k + d))) < mpf(10) ** -7, ("eig", d, p, k))
            cnt = sum(binomial(j + d - 1, d - 1) for j in range(8)
                      if (ev[j] <= ev[k] + mpf(10) ** -9 if p >= 0 else ev[j] >= ev[k] - mpf(10) ** -9))
            W = (exp(d * ev[k]) if p == 0 else ev[k] ** (d / p)) / factorial(d)
            K = max(ratio(d, j, p) for j in range(60)) if p < 2 - d else 1
            ok(cnt <= K * W * (1 + mpf(10) ** -6), ("count", d, p, k))
            n += 1
print("direct counts confirmed:", n)

mp.dps = 40
for d in (2, 3, 5):
    for eta in ("0.02", "0.01"):
        e = mpf(eta)
        kmax = int(4 * d / e)
        K = max(ratio(d, k, 2 - d - e) for k in range(kmax))
        c = (K - 1) / (mpf(3) * d * e * e / (8 * (d - 1)))
        ok(abs(c - 1) < 8 * e, ("asym", d, eta))
        print("near threshold d=%d eta=%s (K-1)/leading = %s" % (d, eta, mp.nstr(c, 8)))

# Comparison theorem: r^(d-1) |F'(r)| nondecreasing. Increasing F: log r + r (d=2), r - 1/r (d=3);
# decreasing F: 1/(1+r) (d=3). The condition matters: F = 1/r + 1/r^2 (d=3) violates it and
# the bound fails for it at level 0.
mp.dps = 20
n = 0
E = lambda F, k, d: quad(lambda r: F(r) * r ** (k + d - 1) * exp(-r) / gamma(k + d), [0, 1, 5, 20, 60, inf])
for d, F, inc in ((2, lambda r: log(r) + r, 1), (3, lambda r: r - 1 / r, 1), (3, lambda r: 1 / (1 + r), 0)):
    for k in range(6):
        lam = E(F, k, d)
        rad = findroot(lambda r: F(r) - lam, (mpf(k) + mpf("0.5"), mpf(k + d + 1)), solver="anderson", tol=1e-25)
        ok(binomial(k + d, d) <= rad ** d / factorial(d), ("comparison", d, inc, k))
        n += 1
F = lambda r: 1 / r + 1 / r ** 2
lam = E(F, 0, 3)
rad = findroot(lambda r: F(r) - lam, (mpf("0.5"), mpf(4)), solver="anderson", tol=1e-25)
ok(1 > rad ** 3 / 6, "counterexample without the condition")
print("without the condition, d=3, F=1/r+1/r^2: N/Weyl at level 0 =", mp.nstr(6 / rad ** 3, 10))
print("comparison theorem confirmed at", n, "levels")
print("RESULT verify_mpmath fails=%d %s" % (bad, "FAIL" if bad else "PASS"))
raise SystemExit(1 if bad else 0)
