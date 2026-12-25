"""Figures 1-4 of the paper, and Figures 1-3 of the introductory text with plain labels
(floating point, illustration only)."""
import os
import numpy as np
from math import lgamma, exp, log, comb, factorial
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "figures")
C = ["#0072B2", "#D55E00", "#009E73", "#7A3E9D", "#B8860B", "#444444"]
plt.rcParams.update({"font.family": "serif", "mathtext.fontset": "cm", "font.size": 10,
                     "axes.spines.top": False, "axes.spines.right": False,
                     "legend.frameon": False, "lines.linewidth": 1.6})


def psi(x):
    s = 0.0
    while x < 20:
        s -= 1 / x
        x += 1
    return s + log(x) - 1 / (2 * x) - 1 / (12 * x**2) + 1 / (120 * x**4) - 1 / (252 * x**6)


def ln_m(p, x):
    return psi(x) if abs(p) < 1e-9 else (lgamma(x + p) - lgamma(x)) / p


def ratio(d, k, p):
    x = k + d
    return exp(sum(log(x - j) for j in range(d)) - d * ln_m(p, x))


def best(d, p, kmax=1500):
    b, kb = ratio(d, 0, p), 0
    for k in range(1, kmax):          # the ratio is unimodal in k
        r = ratio(d, k, p)
        if r <= b:
            break
        b, kb = r, k
    return b, kb


def save(f, name):
    for ext in ("pdf", "png"):
        f.savefig(os.path.join(OUT, name + "." + ext), dpi=220, bbox_inches="tight",
                  metadata={"CreationDate": None} if ext == "pdf" else None)
    plt.close(f)


# Figure 1: counting functions against the phase-space volume, d = 3
def fig_counting(lay):
    f, ax = plt.subplots(1, 2, figsize=(7.2, 3.0), sharey=True)
    for a, p, t in ((ax[0], -1.0, r"the quantity $1/r$" if lay else r"critical power, $a=|z|^{-2}$"),
                        (ax[1], -2.0, r"the quantity $1/r^2$" if lay else r"ground-state regime, $a=|z|^{-4}$")):
        lam = [exp(p * ln_m(p, k + 3)) for k in range(9)]
        x = [1 / l for l in lam]
        xs, ys = [0], [0]
        for k in range(8):
            xs += [x[k], x[k]]
            ys += [ys[-1], comb(k + 3, 3)]
        top = 1.02 * x[7]
        xs.append(top)
        ys.append(ys[-1])
        g = np.linspace(0, top, 300)
        a.plot(g, g ** (-3 / p) / 6, color=C[1], label="phase-space volume")
        a.plot(xs, ys, color=C[0], label=r"number of levels $\geq\lambda$" if lay else r"number of eigenvalues $\geq\lambda$")
        a.set_title(t, fontsize=10)
        a.set_xlabel(r"$1/\lambda$")
        a.set_xlim(0, top)
        a.set_ylim(0, 130)
    ax[0].set_ylabel("count")
    ax[0].legend(loc="upper left", fontsize=8.5)
    f.tight_layout()
    save(f, "intro_fig1_counting" if lay else "fig1_counting")


# Figure 2: ratio by level, d = 3
f, a = plt.subplots(figsize=(6.0, 3.3))
ks = range(0, 31)
for i, (p, t) in enumerate(((-2.0, "$p=-2$"), (-1.5, "$p=-3/2$"), (-1.25, "$p=-5/4$"),
                            (-1.0, "$p=-1$ (critical)"), (0.0, "$p=0$ (logarithm)"))):
    a.plot(ks, [ratio(3, k, p) for k in ks], "o-", ms=3, lw=1, color=C[i], label=t)
a.axhline(1, color="0.5", lw=0.8, ls="--")
a.set_ylim(0.2, 2.2)
a.set_xlabel(r"level $k$")
a.set_ylabel(r"$N/V$ at the eigenvalue $\lambda_k$")
a.legend(fontsize=8.5, loc="upper right")
save(f, "fig2_ratio")

# Figure 3: optimal constant against eta (the plain version numbers the levels from 1)
def fig_constant(lay):
    xl = "distance below the border" if lay else r"$\eta=2-d-p$"

    def name(d):
        return ("%d direction" % d + ("s" if d > 1 else "")) if lay else r"$d=%d$" % d

    f, ax = plt.subplots(1, 2, figsize=(7.2, 3.1))
    E = np.linspace(0.004, 1.0, 500)
    for i, d in enumerate((1, 2, 3, 6)):
        c = C[i]
        ax[0].plot(np.r_[-0.4, 0, E], [1, 1] + [best(d, 2 - d - e)[0] for e in E], color=c, label=name(d))
    ax[0].axvline(0, color="0.6", lw=0.8, ls=":")
    ax[0].set_xlabel(xl)
    ax[0].set_ylabel("smallest constant" if lay else r"optimal constant $K(d,p)$")
    ax[0].legend(fontsize=8.5)
    E = np.linspace(0.02, 1.0, 1400)
    for i, d in ((1, 2), (2, 3), (3, 6)):
        ax[1].step(E, [best(d, 2 - d - e)[1] + lay for e in E], color=C[i], label=name(d))
    ax[1].set_xlabel(xl)
    ax[1].set_ylabel("number of the worst level" if lay else r"level $k$ where $K(d,p)$ is attained")
    ax[1].set_ylim(-0.6, 25)
    ax[1].legend(fontsize=8.5)
    f.tight_layout()
    save(f, "intro_fig3_constant" if lay else "fig3_constant")


# Figure 4: the regimes in the (d,p) plane
def fig_regimes(lay):
    f, a = plt.subplots(figsize=(6.0, 3.6))
    for d in range(1, 8):
        w = 0.36
        lo = 1 - d if d > 1 else 1
        a.fill_between([d - w, d + w], 2 - d, 2.6, color="#9BD3BE", lw=0)
        if d > 1:
            a.fill_between([d - w, d + w], 1 - d, 2 - d, color="#F6D58A", lw=0)
        a.fill_between([d - w, d + w], -d, lo, color="#F0A58C", lw=0)
        a.plot([d - w, d + w], [2 - d] * 2, color="k", lw=1.4)
    for d in range(1, 8):
        a.text(d, 1.65, "holds" if lay else r"$K=1$", ha="center", fontsize=8.5)
    a.legend(handles=[Patch(color="#9BD3BE", label="the inequality holds" if lay else r"$p\geq 2-d$: no excess"),
                      Patch(color="#F6D58A", label="fails, worst level moves with $p$" if lay else "staircase regime"),
                      Patch(color="#F0A58C", label="fails, worst case at first level" if lay else "ground-state regime")], fontsize=8.5, loc="lower left")
    a.set_xlabel(r"number $d$ of directions" if lay else r"dimension $d$")
    a.set_ylabel(r"exponent $p$ in $r^p$" if lay else r"power $p$ in $a=|z|^{2p}$")
    a.set_ylim(-7.1, 2.6)
    save(f, "intro_fig4_regimes" if lay else "fig4_regimes")


for lay in (False, True):
    fig_counting(lay)
    fig_constant(lay)
    fig_regimes(lay)
