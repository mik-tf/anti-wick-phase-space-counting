---
title: "Does each quantum state get its room? An introduction to sharp phase-space counting bounds for anti-Wick operators"
description: "A plain-language introduction to the paper: when the volume of phase space bounds the number of quantum levels at every energy, and by how much the bound fails otherwise."
author: "Michaël Perreault"
date: "2026-12-25"
format: "article"
mainfont: "Latin Modern Roman"
mainfontoptions: "SmallCapsFont=Latin Modern Roman Caps"
sansfont: "Latin Modern Sans"
monofont: "Latin Modern Mono"
greekfont: "cmunrm.otf"
greekfontoptions: "BoldFont=cmunbx.otf,ItalicFont=cmunti.otf,BoldItalicFont=cmunbi.otf"
toc: false
header_footer_policy: "all"
footer: "© 2026 Michaël Perreault · CC BY 4.0"
pageof: true
date_footer: "YYYY-MM-DD"
header-includes:
  - \usepackage{float}
  - \floatplacement{figure}{H}
header_title: "Does each quantum state get its room?"
---

**Abstract.** An old rule says that each quantum state occupies one unit of phase space. How can this rule become a strict inequality? For powers of the distance to the origin in phase space there is a complete answer: one can say for which powers the inequality is true at every energy, and how large the violation is otherwise. This text explains the answer with simple arithmetic only. It accompanies the research paper *Sharp phase-space counting bounds for power-type anti-Wick operators*.

**Keywords.** Phase space; quantization; counting quantum levels; Weyl law; Pólya's conjecture.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25641768](https://doi.org/10.5281/zenodo.25641768). This text is licensed under CC BY 4.0.*

# One state, one cell {#sec.onecell}

A moving particle is described by its position and its momentum. Together they form a point in phase space. For motion in $d$ directions, phase space has $2d$ dimensions.

In quantum mechanics a state cannot be a point. It needs some room, and in suitable units it occupies a cell of volume one. This gives a quick way to count. Take a quantity such as the energy. Ask how many quantum levels lie below a value $\lambda$. The rule says: about as many as the volume of the part of phase space where the classical quantity is below $\lambda$.

For large values of $\lambda$ the rule is a theorem, called Weyl's law. It says that the ratio of the two numbers tends to one. It does not say which of the two is larger.

# From a rule to an inequality {#sec.inequality}

For the vibrations of a drum, George Pólya conjectured that the volume is never smaller than the count [Pol61]. The bound should hold at every frequency, not just at high ones. He proved it for shapes that tile the plane. The general case is still open, and the case of the disk was settled only recently [FLPS23].

The research paper asks the same question in a setting where it can be answered completely. There are several ways to turn a classical quantity into a quantum one. The one used here is called anti-Wick quantization. It averages the classical quantity over small round blobs of phase space, one blob for each point. It has the merit that a positive quantity stays positive.

Write $r$ for the square of the distance from the origin in phase space. The quantities studied are the powers $r^p$. The exponent $p$ may be positive, and then the quantity grows with the distance. It may also be negative, and then the quantity has a sharp, infinitely high peak at the origin. The exponent must stay above $-d$, since otherwise the average is infinite. For negative $p$ one counts the levels above $\lambda$ rather than below.

# An example by hand {#sec.example}

Take $d=3$ and the quantity $1/r$. Its quantum levels turn out to be $1/2,\ 1/3,\ 1/4,\dots$, and they occur $1,3,6,\dots$ times. So the number of levels that are at least $1/2$, $1/3$, $1/4$ is $1$, $4$, $10$. The region where $1/r\ge1/n$ has volume $n^3/6$; for $n=2,3,4$ this is $1.33$, $4.5$, $10.67$. The volume wins each time.

This is no accident. The count at the level $1/n$ is $(n-1)n(n+1)/6$. Since $(n-1)(n+1)=n^2-1$, this is always a little less than $n^3/6$.

Now take $1/r^2$ instead. The highest level is again $1/2$, and it occurs once. The volume is now only $0.47$. One state sits in less than half a cell, and the inequality fails. Figure 1 shows both cases.

![The number of levels (steps) and the phase-space volume (curve) for $d=3$. For $1/r$, on the left, the steps never rise above the curve. For $1/r^2$, on the right, they do.](../figures/intro_fig1_counting.png){width=88%}

<!-- audio-description
Two panels for three directions, each with the staircase of the level count against the smooth curve of the phase-space volume. The left panel is for one over r, the right panel for one over r squared.
-->

The two pictures differ in kind, not only in size. On the left the steps stay below the curve at every height, by an amount that is small compared with the count itself. On the right every step lands above the curve, so going to higher counts does not repair the inequality, although the ratio of the two numbers still tends to one.

# Where the inequality begins to hold {#sec.threshold}

The example $1/r$ in dimension $d=3$ is exactly the border case. The paper proves that the volume bounds the count at every value of $\lambda$ if $p\ge2-d$, and that it fails for some value of $\lambda$ if $p<2-d$.

The first half holds for more than powers. It is enough that the quantity changes steadily with the distance, always in the same direction, and that it does not flatten out too fast. The paper gives the exact condition.

Below the border the volume must be multiplied by a constant larger than one to restore the inequality. The paper finds the smallest constant that works, for each $d$ and each $p$. Figure 2 shows the three possible situations.

![The three situations, for each number $d$ of directions. Green: the inequality holds. Yellow: it fails, and the worst level moves with $p$. Red: it fails, and the worst level is the first one.](../figures/intro_fig4_regimes.png){width=80%}

<!-- audio-description
Vertical bars for one to seven directions. In each, green at the top marks the exponents where the inequality holds. Below it, red marks failure with the worst case at the first level. With two or more directions, a yellow range lies between them, where the inequality fails and the worst level moves with p.
-->

The picture shows that more directions make the inequality easier to satisfy: each added direction lowers the border by one. With one direction even the slowly growing powers between $0$ and $1$ fail. With two or more directions every growing power is safe, and among the powers only those with a peak at the origin can fail.

# A staircase of worst cases {#sec.staircase}

Far below the border the failure is largest at the very first level. This is what happened for $1/r^2$, where the constant is $3/\sqrt2=2.12\ldots$. This quantity is, up to a factor, what the gravitational potential of a point mass would be in a space of six dimensions, the dimension of this phase space. For the corresponding potential in phase spaces of higher and higher dimension the constant grows, and it approaches the number $e=2.718\ldots$.

With at least two directions, as $p$ moves up to the border, the worst case leaves the first level. It goes to the second, then to the third, and so on through all of them. The switches happen at definite values of $p$, which the paper describes by an equation. In dimension $d=3$ the first switch is at exactly $p=-3/2$, and there the first two levels tie, with the constant $3\pi/8=1.178\ldots$. With at least two directions, close to the border the constant exceeds one by an amount proportional to the square of the distance to the border. So the inequality is lost gently. With one direction the worst case stays at the first level, and the excess is proportional to the distance itself. Figure 3 shows the constant and the worst level.

![Left: the smallest constant that restores the inequality, against the distance below the border. Right: the level at which the worst case occurs. For two or more directions, it climbs without bound as the border is approached.](../figures/intro_fig3_constant.png){width=92%}

<!-- audio-description
The left panel shows curves of the best constant for one, two, three and six directions. The right panel shows, for two, three and six directions, step curves of the level where the worst case occurs.
-->

The two panels should be read together. Near the border the worst level is far up the staircase, but the constant there is almost one. Far from the border the constant is large, and the first level alone decides it.

# Why it is true {#sec.why}

For these quantities the quantum levels are known. Counting the levels from $1$, as in Figure 3, the level number $n$ is the average of $r^p$ when $r$ is drawn at random from a bell-like distribution, known as the Gamma distribution, centred near $n+d-1$. The number of states up to that level is a product of $d$ consecutive whole numbers, divided by $d!$. So everything comes down to comparing an average with a product. When $p\ge2-d$, one shows that the average is always on the right side of the product; for more general quantities a classical inequality of Jensen on averages reduces the question to this case. Below the border one follows how the ratio of count to volume changes from one level to the next. The paper shows that it can go up and then down, but never down and then up. Hence there is a single worst case, or a tie between two neighbours.

This also marks the limits of the result. It uses that the quantity depends only on the distance to the origin.

# How the proof is checked {#sec.check}

The proofs are written out in full in the paper and do not depend on a computer. The numbers quoted there are computed with guaranteed bounds on the rounding errors.

# Concluding remarks {#sec.conclusion}

The rule of one state per cell is a good first guess, and for the powers of the distance one can say exactly how good. At and above the border exponent it is a guarantee at every level. Below the border it needs a correction, and the paper gives the smallest correction that works. The answer rests on the round symmetry of these quantities.

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for drafting, figures and checks.

# Read the research paper {#sec.read .unnumbered}

*Sharp phase-space counting bounds for power-type anti-Wick operators*, Michaël Perreault. Preprint, version 1.0, 2026-12-25 (in the same repository as this text). It contains the exact statements, the proofs, the tables and the code.

# References {#sec.refs .unnumbered}

- **[FLPS23]** N. Filonov, M. Levitin, I. Polterovich, D. A. Sher, *Pólya's conjecture for Euclidean balls*, Invent. Math. **234** (2023), no. 1, 129-169, doi:10.1007/s00222-023-01198-1.
- **[Pol61]** G. Pólya, *On the eigenvalues of vibrating membranes*, Proc. London Math. Soc. (3) **11** (1961), 419-433, doi:10.1112/plms/s3-11.1.419.
