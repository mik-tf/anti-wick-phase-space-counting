---
title: "Sharp phase-space counting bounds for power-type anti-Wick operators"
description: "For the anti-Wick (Toeplitz, Berezin) operator on Bargmann-Fock space over C^d with symbol |z|^(2p), the eigenvalue counting function is bounded by the phase-space volume at every energy if and only if p >= 2-d. Below this exponent the best constant is found exactly: a staircase of maximising levels for 1-d < p < 2-d, and the ground state for -d < p <= 1-d."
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
header_title: "Sharp phase-space counting for anti-Wick operators"
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** Let $T$ be the anti-Wick operator, that is, the Toeplitz operator on Bargmann-Fock space over $\mathbb{C}^d$, with symbol $|z|^{2p}$, $p>-d$ (and $\ln|z|^2$ for $p=0$). We compare its eigenvalue counting function $N(\lambda)$ with the phase-space volume $V(\lambda)$ of the corresponding sublevel set of the symbol, or superlevel set when $p<0$. We prove that the Pólya-type bound $N(\lambda)\le V(\lambda)$ holds at every energy if and only if $p\ge 2-d$. The sufficiency part holds for every monotone radial symbol $F(|z|^2)$ for which $r^{d-1}|F'(r)|$ is nondecreasing. Below the threshold we determine the best constant $K(d,p)=\sup_\lambda N/V$ for every $p$. For $d\ge2$ and $1-d<p<2-d$ the supremum is attained at a finite level, which climbs through all the integers as $p$ increases to $2-d$, switching at the roots of an explicit equation. For $-d<p\le 1-d$ it is attained at the ground state, and for $d=1$ this is so for every $-1<p<1$. In particular $K=d/((d-1)!)^{1/(d-1)}$ for $d\ge2$ and the Newtonian potential $p=1-d$, a sequence that increases from $2$ (at $d=2$) to $e$. For $d\ge2$, just below the threshold, $K-1\sim \tfrac{3d}{8(d-1)}(2-d-p)^2$. The proofs are analytic. The numerical constants are certified separately by interval arithmetic in C.

**Keywords.** Anti-Wick quantization; Toeplitz operators; Bargmann-Fock space; Berezin-Lieb inequality; Pólya-type inequality; Weyl law; eigenvalue counting; ratios of Gamma functions.

**MSC 2020.** Primary 47B35; secondary 81S30, 35P20, 33B15.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25641768](https://doi.org/10.5281/zenodo.25641768). CC BY 4.0; the accompanying code is MIT-licensed.*

# Introduction {#sec.intro}

## The question {#sec.question}

A quantum state occupies one unit of phase space. This rule of thumb predicts that the number of eigenvalues of a quantized observable below an energy $\lambda$ is close to the phase-space volume, in units of $(2\pi)^d$, of the region where the classical observable is below $\lambda$. Weyl laws make this precise for large $\lambda$. A Pólya-type inequality is much stronger. It asks that the volume bound the count at *every* energy, with constant one. For the Dirichlet Laplacian this is Pólya's conjecture. Pólya proved it for tiling domains [Pol61], Laptev extended it to certain product domains [Lap97], and it was proved for Euclidean balls in [FLPS23]. For general domains the inequality is known only after averaging over the energy, with the sharp constant, and this gives a pointwise bound with a constant larger than one [LY83].

Here we ask the same question for anti-Wick quantization. On the Bargmann-Fock space $\mathcal{F}$ of entire functions on $\mathbb{C}^d$ that are square integrable for the Gaussian probability $d\mu(z)=\pi^{-d}e^{-|z|^2}dz$, let $\Pi$ be the orthogonal projection from $L^2(d\mu)$ onto $\mathcal{F}$. The anti-Wick (or Toeplitz) operator with symbol $a$ is $T_a f=\Pi(af)$. For a symbol that is only locally integrable, such as $|z|^{2p}$ with $-d<p\le-d/2$, the product $af$ need not be square integrable, and $T_a$ is understood through the sesquilinear form $\int a f\overline{g}\,d\mu$. For the radial symbols used here this form is diagonal in the monomials, and Section 2 defines $T_a$ as the resulting diagonal operator. Under the Bargmann transform and $z=(x+i\xi)/\sqrt2$ it is the usual average of coherent-state projections on $L^2(\mathbb{R}^d)$. The basic tool is the Berezin-Lieb inequality [Ber72; Lie73]: for convex $\varphi\ge0$,

$$
\mathrm{Tr}\,\varphi(T_a)\;\le\;\int_{\mathbb{C}^d}\varphi(a(z))\,\frac{dz}{\pi^d}. \tag{1}
$$

It controls convex averages of the spectrum with constant one. The counting function is not a convex average, and (1) alone does not give constant one for it (Section 6). So one may ask for which symbols the volume bounds the count at all energies and, when it does not, by how much the bound fails. We answer both questions completely for the family $|z|^{2p}$.

## Main results {#sec.results}

Let $p>-d$, which is exactly local integrability of $|z|^{2p}$. Let $T_p$ be the anti-Wick operator with symbol $|z|^{2p}$ if $p\neq0$ and $\ln|z|^2$ if $p=0$. Its eigenspaces are the spaces of homogeneous polynomials (Section 2), with eigenvalues

$$
\lambda_k=\frac{\Gamma(k+d+p)}{\Gamma(k+d)}\ (p\ne0),\quad \lambda_k=\psi(k+d)\ (p=0),\quad \text{multiplicity }\binom{k+d-1}{d-1}, \tag{2}
$$

for $k=0,1,2,\dots$, where $\psi=\Gamma'/\Gamma$ is the digamma function. The $\lambda_k$ increase if $p\ge0$ and decrease to zero if $p<0$. The energy $\lambda$ ranges over $\lambda>0$ if $p\ne0$ and over all real numbers if $p=0$; "every $\lambda$" and suprema over $\lambda$ refer to this range. Define $N(\lambda)$ as the number of eigenvalues, with multiplicity, that are $\le\lambda$ if $p\ge0$ and $\ge\lambda$ if $p<0$. Define $V(\lambda)$ as the volume, for $dz/\pi^d$, of the set where the symbol is $\le\lambda$, respectively $\ge\lambda$. In the real coordinates $(x,\xi)$ this measure is $dx\,d\xi/(2\pi)^d$. Thus $V(\lambda)=\lambda^{d/p}/d!$ if $p\neq0$ and $V(\lambda)=e^{d\lambda}/d!$ if $p=0$. Put

$$
K(d,p)=\sup_\lambda \frac{N(\lambda)}{V(\lambda)},\qquad \eta=2-d-p .
$$

Since $N/V\to1$ along the spectrum, $K(d,p)\ge1$ always.

```{=latex}
\begin{theorem}[Sharp threshold]\label{thm:A}
```

Let $d\ge1$ and $p>-d$. Then $N(\lambda)\le V(\lambda)$ for every $\lambda$ if and only if $p\ge 2-d$. In that case the inequality is strict for every $\lambda$, except when $d=p=1$, where equality holds exactly at the eigenvalues.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm.A
label: PROVED
certificate: results/cert_polya.txt
-->

The direction "if" is not special to powers.

```{=latex}
\begin{theorem}[General radial symbols]\label{thm:G}
```

Let $F$ be a monotone $C^1$ function on $(0,\infty)$ such that $r^{d-1}|F'(r)|$ is nondecreasing and $F(|z|^2)\in L^1(d\mu_k)$ for all $k$, where $d\mu_k\propto|z|^{2k}d\mu$. Let $N$ and $V$ be the counting and volume functions of the anti-Wick operator with symbol $F(|z|^2)$, for $\le\lambda$ if $F$ is nondecreasing and $\ge\lambda$ if $F$ is nonincreasing. Then $N(\lambda)\le V(\lambda)$ for every $\lambda$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm.G
label: PROVED
-->

For the power symbols $|z|^{2p}$ the hypothesis reads $p\ge2-d$, so by Theorem \ref{thm:A} the exponent $d-1$ in it cannot be increased. For $d\ge2$ the hypothesis says that $F(|z|^2)$, read as a radial function away from the origin, is subharmonic (or superharmonic, if $F$ decreases) in real dimension $2d-2$. The same property in the actual dimension $2d$ is weaker and does not suffice: for $d\ge2$ the Newtonian potential of $\mathbb{R}^{2d}$, $p=1-d$, violates the bound.

Below the threshold the constant is as follows. For $d=1$ the range $0<\eta<2$ is $-1<p<1$.

```{=latex}
\begin{theorem}[Ground-state regime]\label{thm:B}
```

Let $-d<p\le1-d$, or let $d=1$ and $-1<p<1$. Then the supremum of $N/V$ is attained at the eigenvalue $\lambda_0$ and only there, and

$$
K(d,p)=d!\left(\frac{\Gamma(d)}{\Gamma(d+p)}\right)^{d/p}\quad(p\ne0),\qquad K(1,0)=e^{\gamma}=1.78107\ldots, \tag{3}
$$

where $\gamma$ is Euler's constant. In particular, for $d\ge2$ and the Newtonian potential $p=1-d$,

$$
K(d,1-d)=\frac{d}{((d-1)!)^{1/(d-1)}}, \tag{4}
$$

which equals $2$ for $d=2$ and $3/\sqrt2$ for $d=3$, is strictly increasing in $d$, and tends to $e$. As $p\to-d$, $K(d,p)\to\infty$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm.B
label: PROVED
certificate: results/cert_staircase.txt, results/cert_endpoint.txt
-->

```{=latex}
\begin{theorem}[Staircase regime]\label{thm:C}
```

Let $d\ge2$. For each $k\ge0$ the equation

$$
\frac1p\ln\Bigl(1+\frac{p}{k+d}\Bigr)=\frac1d\ln\frac{k+d+1}{k+1} \tag{5}
$$

has exactly one root $p_k$ in $(1-d,2-d)$. The sequence $(p_k)$ is strictly increasing, $p_k\to2-d$, and $p_k=2-d-\frac{2(d-1)}{3k}(1+o(1))$. Put $p_{-1}=1-d$. For $1-d<p<2-d$ the supremum of $N/V$ is attained at $\lambda_k$ if and only if $p_{k-1}\le p\le p_k$, and then

$$
K(d,p)=\frac{(k+d)!}{k!}\left(\frac{\Gamma(k+d)}{\Gamma(k+d+p)}\right)^{d/p}. \tag{6}
$$

Moreover, as $\eta=2-d-p\downarrow0$, the maximising level is asymptotic to $\frac{2(d-1)}{3\eta}$ and

$$
K(d,p)=1+\frac{3d}{8(d-1)}\,\eta^2+O(\eta^3). \tag{7}
$$

```{=latex}
\end{theorem}
```

<!-- statement
id: thm.C
label: PROVED
certificate: results/cert_roots.txt, results/cert_staircase.txt
-->

The first root is explicit in dimension three: $p_0=-3/2$, since $\tfrac23\ln2=\tfrac13\ln4$. For the symbol $|z|^{-3}$ on $\mathbb{C}^3$ the levels $0$ and $1$ therefore tie exactly, and $K(3,-3/2)=3\pi/8=1.17809\ldots$. Figure 1 shows the count against the volume on both sides of the threshold in dimension three, Figure 2 the ratio $N/V$ along the spectrum, and Figure 3 the constant $K$ and the level where it is attained.

![Dimension $d=3$, where the threshold is $p=-1$. The eigenvalue count (steps) and the phase-space volume (curve) against $1/\lambda$. At $p=-1$ (symbol $|z|^{-2}$, left) the steps stay below the curve; at $p=-2$ (symbol $|z|^{-4}$, the Newtonian potential, right) they cross it.](figures/fig1_counting.png){width=94%}

<!-- audio-description
Two panels for dimension three, each with the count on the vertical axis and one over lambda on the horizontal axis. In the left panel, for the critical power, the blue steps of the eigenvalue count stay below the smooth orange curve of the phase-space volume. In the right panel, for the inverse fourth power of the modulus of z, the steps cross the curve and rise above it after every jump.
-->

Both panels of Figure 1 can be read off exactly. At $p=-1$ the level $k$ has eigenvalue $1/(k+2)$, and there $6V=(k+2)^3$ while $6N=(k+2)^3-(k+2)$, so the count stays below the volume by a lower-order term. At $p=-2$ the eigenvalue is $1/((k+1)(k+2))$ and $N/V=(k+3)/\sqrt{(k+1)(k+2)}$. This is larger than one at every level and decreases to one, so the bound fails at every eigenvalue and not only at the bottom of the spectrum. Figure 2 follows the same ratio for exponents between these two cases.

![The ratio $N/V$ at the eigenvalue $\lambda_k$, against the level $k$, for $d=3$. At and above the threshold $p=-1$ it stays below one. At $p=-5/4$ it has an interior maximum, at $p=-3/2$ levels $0$ and $1$ tie, and at $p=-2$ it decreases from the ground state.](figures/fig2_ratio.png){width=78%}

<!-- audio-description
Five curves show the ratio of count to volume at the levels zero to thirty in dimension three, with a dashed line at the value one. The curves at and above the critical exponent stay below the dashed line. The curves below the critical exponent rise above it, and the lowest exponent has its largest value at level zero and decreases from there.
-->

All the curves in Figure 2 tend to one, as Weyl's law requires, so the failure below the threshold is decided at finite levels. For $p=-5/4$ the maximum is at level $3$, where the ratio is $1.0388\ldots$. For $p=-3/2$ it is shared by levels $0$ and $1$, and for $p=-2$ it is $3/\sqrt2$ at the ground state. The maximum therefore moves down the spectrum while its value grows as $p$ decreases. Figure 3 records both quantities, the value and its position, as functions of the distance to the threshold.

![Left: the best constant $K$ against the distance $\eta=2-d-p$ below the threshold. Right: the level at which the supremum is attained, for $d\ge2$. It is $0$ for $\eta\ge1$ and climbs through all the integers as $\eta\to0$.](figures/fig3_constant.png){width=96%}

<!-- audio-description
Left panel: the best constant against the distance eta below the threshold, for dimensions one, two, three and six. For eta at most zero every curve is the flat segment at the value one; for positive eta each curve increases from one. Right panel: the level where the supremum is attained, for dimensions two, three and six. Each is a descending staircase that is very high near eta equal to zero and reaches level zero before eta equal to one.
-->

Figure 4 collects the three regimes.

![The three regimes by dimension. Green: $p\ge2-d$, the volume bounds the count at every energy. Yellow: $1-d<p<2-d$, the excess is largest at a finite level that depends on $p$. Red: the excess is largest at the ground state; for $d=1$ this fills the whole range $-1<p<1$.](figures/fig4_regimes.png){width=80%}

<!-- audio-description
One vertical bar for each dimension from one to seven, with the exponent p on the vertical axis. The upper part of each bar is green and marks where the volume bounds the count. Below it is a yellow part of height one, absent in dimension one, and below that a red part that reaches down to minus d.
-->

For $d\ge2$ the yellow and red bands in Figure 4 both have height one, whatever the dimension. The symbol $|z|^{2-2d}$, which is the Newtonian potential of $\mathbb{R}^{2d}$, has exponent $p=1-d$ and lies exactly on the line between them.

Every positive power lies in the green part when $d\ge2$. In dimension one the threshold is $p=1$, so the powers $0<p<1$ fail there although they grow at infinity.

## Relation to the literature {#sec.lit}

Anti-Wick symbols and the spectral asymptotics of operators with such symbols are treated in the book [Shu01], and Toeplitz operators on the Segal-Bargmann space in [BC87]. Sharp inequalities for convex functionals of coherent-state transforms, and their optimizers, are studied in [Fra23].

Isoperimetric questions for anti-Wick operators have been studied intensively since the Faber-Krahn inequality for the short-time Fourier transform [NT22]. For indicator symbols, sharp bounds for sums of the largest eigenvalues, finitely many at a time, are given for radial sets in [NRT25] and for general planar sets in [Abr26a], extremizers are studied in [NRT26], and related results on the Bloch sphere appear in [Abr26b]. These concern sums, not the comparison of a count with a volume. Wehrl-type inequalities, where Gaussian states are optimal, are treated in [DeP18]. For large energies or large dilations, Szegő-type limits are proved in [Old15; CM24], and [CG26] shows that eigenvalues of dilated localization operators follow the decreasing rearrangement of the symbol uniformly. For $p<0$ the operator $T_p$ has a symbol of power-like decay. For $d=1$ such Toeplitz operators arise on the lowest Landau level, and [RW02] contrasts the quasi-classical counting asymptotics known for power-like decay with the non-classical ones for Gaussian or faster decay. Radial symbols have been diagonalized since [Dau88]; see [EM16; DO21] for the algebras they generate and [Roz10] for lower eigenvalue estimates. Pólya-type inequalities have recently been studied on spheres and hemispheres [FMS25] and, in shifted form, on hyperbolic balls [DZ26].

We searched arXiv, Crossref, OpenAlex, zbMATH Open, Zenodo, GitHub and the web on 2026-12-25, with incomplete answers from OpenAlex and zbMATH Open; MathSciNet was not consulted. In this search we found no earlier Pólya-type counting inequality for anti-Wick operators and no earlier appearance of the exponent $2-d$ in this role. For radial symbols the question reduces to inequalities between ratios of Gamma functions, a subject with a large literature [Qi10; QG11; QL12; Ped26]. The comparison needed here, between $\Gamma(x+p)/\Gamma(x)$ and the falling factorial $x(x-1)\cdots(x-d+1)$ with the sharp range of $p$ and the location of the maximum, is proved in full below.

# Setting {#sec.setting}

Monomials are orthogonal in $L^2(|z|^{2j}d\mu)$ for every $j$, and a radial symbol preserves this orthogonality. Hence every homogeneous polynomial $f$ of degree $k$ is an eigenvector of $T_a$ with $a=F(|z|^2)$. If $z$ is distributed with density proportional to $|f|^2d\mu$, then $|z|^2$ has density proportional to $r^{k+d-1}e^{-r}$. Therefore

$$
\lambda_k=\mathbb{E}\,F(X_k),\qquad X_k\sim\mathrm{Gamma}(k+d), \tag{8}
$$

and (2) follows. We define $T_a$ as this diagonal operator, self-adjoint on its maximal domain. The space of homogeneous polynomials of degree $k$ has dimension $\binom{k+d-1}{d-1}$, and those of degree at most $k$ have total dimension $\binom{k+d}{d}$. The ball $\{|z|^2<R\}$ has volume $R^d/d!$ for $dz/\pi^d$.

We write $x=k+d$ throughout, and for real $x>d-1$ with $x+p>0$ we put

$$
g(x)=\bigl(x(x-1)\cdots(x-d+1)\bigr)^{1/d},\qquad
m_p(x)=\Bigl(\frac{\Gamma(x+p)}{\Gamma(x)}\Bigr)^{1/p},\qquad m_0(x)=e^{\psi(x)} .
$$

The number $m_p(x)$ is the power mean of order $p$ of a Gamma variable of parameter $x$, so it is strictly increasing in $p$. Between consecutive eigenvalues $N$ is constant and $V$ is strictly monotone, so the supremum of $N/V$ may be taken over eigenvalues. There $N(\lambda_k)=\binom{k+d}{d}=g(x)^d/d!$ and $V(\lambda_k)=m_p(x)^d/d!$. Hence

$$
\frac{N(\lambda_k)}{V(\lambda_k)}=e^{dD(k+d)},\qquad D(x)=\ln g(x)-\ln m_p(x). \tag{9}
$$

Stirling's formula gives $\ln g(x)=\ln x-\frac{d-1}{2x}+O(x^{-2})$ and $\ln m_p(x)=\ln x+\frac{p-1}{2x}+O(x^{-2})$, so

$$
D(x)=\frac{\eta}{2x}+O(x^{-2}),\qquad x\to\infty . \tag{10}
$$

In particular $D(x)\to0$ and $K\ge1$. Since $m_p$ increases with $p$, $K(d,p)$ is nonincreasing in $p$.

# The one-step difference {#sec.lemma}

Everything below the threshold follows from the sign of $\delta(x)=D(x+1)-D(x)$. From the definitions,

$$
\delta(x)=\frac1d\ln\frac{x+1}{x+1-d}-\frac1p\ln\Bigl(1+\frac px\Bigr), \tag{11}
$$

with $\frac1p\ln(1+\frac px)$ replaced by $\frac1x$ if $p=0$. Since $\frac1p\ln(1+\frac px)=\int_0^1\frac{ds}{x+ps}$, $\delta(x)$ is strictly increasing in $p$.

```{=latex}
\begin{lemma}\label{lem:key}
```

Let $d\ge1$, $p>-d$, and consider $\delta$ on $x>\max(d-1,-p)$.

1. If $\eta<0$, or if $\eta=0$ and $d\ge2$, then $\delta>0$. If $\eta=0$ and $d=1$, then $\delta\equiv0$.
2. If $1\le\eta<2$ and $d\ge2$, or if $0<\eta<2$ and $d=1$, then $\delta<0$.
3. If $0<\eta<1$ and $d\ge2$, then $\delta$ has at most one zero, and it changes sign there from $+$ to $-$.

```{=latex}
\end{lemma}
```

<!-- statement
id: lem.key
label: PROVED
-->

*Proof.* Put $h=d/2$, $q=|p|/2$ and $y=x+1-d/2$, so that $x+p/2=y-\eta/2$. Frullani's formula $\ln\frac ba=\int_0^\infty\frac{e^{-at}-e^{-bt}}{t}dt$ applied to both terms of (11) gives

$$
\delta(x)=\int_0^\infty e^{-yt}B(t)\,dt,\qquad
B(t)=\frac{\sinh ht}{ht}-e^{\eta t/2}\,\frac{\sinh qt}{qt}, \tag{12}
$$

where the second quotient is $1$ if $q=0$. The two pieces converge because $x+1-d>0$ and $x+p>0$.

Let $S(s)=\ln\frac{\sinh s}{s}$, $S(0)=0$. The sign of $B(t)$ is that of

$$
u(t)=S(ht)-S(qt)-\tfrac{\eta}{2}t .
$$

We have $s^2S''(s)=1-\frac{s^2}{\sinh^2s}$, which increases strictly from $0$ on $[0,\infty)$. As $t^2u''(t)=(ht)^2S''(ht)-(qt)^2S''(qt)$, the sign of $u''$ on $(0,\infty)$ is that of $h-q$. Moreover $u(0)=0$ and $u'(0)=-\eta/2$. Since $S'(s)=\coth s-1/s\to1$, the slope $u'(t)$ tends, as $t\to\infty$, to

$$
\ell=h-q-\tfrac{\eta}{2}=\begin{cases} d-1,&p\ge0,\\ 1-\eta,&p<0.\end{cases}
$$

*Part 1.* Let $\eta<0$. If $q\le h$, then $u$ is convex with $u'(0)>0$, so $u>0$. If $q>h$, then $p>d$, $u$ is strictly concave and $u'>\ell=d-1\ge0$, so $u>0$ again. Let $\eta=0$, so $p=2-d$. If $d\ge2$, then $q=(d-2)/2<h$ and $u$ is strictly convex with $u'(0)=0$, so $u>0$. If $d=1$, then $p=1$, $q=h$ and $B\equiv0$.

*Part 2.* Let $0<\eta<2$. If $d\ge2$, then $p=2-d-\eta<0$, so $h-q=(d+p)/2=1-\eta/2>0$ and $u$ is strictly convex. If $d=1$, then $|p|<1$, so again $q<h$. For $\eta\ge1$, $d\geq2$ we have $\ell=1-\eta\le0$. For $d=1$ we have $\ell=0$ if $p\ge0$, and $\ell=1-\eta=p<0$ if $p<0$. In each case $u'<\ell\le0$, so $u<0$ and $\delta<0$.

*Part 3.* Here $u$ is strictly convex, $u(0)=0$, $u'(0)<0$ and $\ell=1-\eta>0$. So there is $t_0>0$ with $B<0$ on $(0,t_0)$ and $B>0$ on $(t_0,\infty)$. As a function of $y$,

$$
\frac{d}{dy}\Bigl(e^{t_0y}\delta\Bigr)=-\int_0^\infty (t-t_0)\,e^{-y(t-t_0)}B(t)\,dt<0,
$$

because $(t-t_0)B(t)\ge0$. Thus $e^{t_0y}\delta$ is strictly decreasing, which proves the claim. $\square$

# Proof of the threshold {#sec.threshold}

*Proof of Theorem \ref{thm:A}.* If $\eta\le0$ and $(d,p)\ne(1,1)$, then $D$ is strictly increasing along $x=d,d+1,\dots$ by Lemma \ref{lem:key} and tends to $0$. So $D(k+d)<0$ for all $k$, and $N<V$ at every eigenvalue, hence at every $\lambda$. If $d=p=1$, then $\lambda_k=k+1=N(\lambda_k)=V(\lambda_k)$, and $N<V$ between eigenvalues and below the first one. If $\eta>0$, then $D(x)>0$ for large $x$ by (10), and the bound fails at all large levels. $\square$

*Proof of Theorem \ref{thm:G}.* It suffices to treat nondecreasing $F$; otherwise replace $F$ by $-F$. Let $\tau(r)=r$ if $d=1$, $\tau(r)=\ln r$ if $d=2$, and $\tau(r)=-r^{2-d}$ if $d\ge3$. Then $\tau'(r)$ is a positive multiple of $r^{1-d}$. Write $F=G\circ\tau$. The derivative of $G$ is a positive multiple of $r^{d-1}F'(r)$, so $G$ is convex and nondecreasing. The variable $\tau(X_k)$ is integrable, and by Jensen's inequality

$$
\lambda_k=\mathbb{E}\,G(\tau(X_k))\ge G(\mathbb{E}\,\tau(X_k))=F(m),\qquad m=m_{2-d}(k+d). \tag{13}
$$

We claim that $m_{2-d}(x)\ge g(x)$ for $x=k+d$. For $d=1$ both sides equal $x$. For $d\ge2$ this is Theorem \ref{thm:A} with $p=2-d$. For $d\ge3$ there is also a direct proof. We have $m^{d-2}=\prod_{j=1}^{d-2}(x-j)$ and $g^d=x(x-d+1)\,m^{d-2}$, while

$$
(x-j)(x-d+1+j)-x(x-d+1)=j(d-1-j)>0,\qquad 1\le j\le d-2 .
$$

Multiplying over $j$ gives $m^{2(d-2)}>(x(x-d+1))^{d-2}$, that is $m^2>x(x-d+1)$ and $m^d>g^d$.

The variables $X_k$ are stochastically increasing in $k$, so $\lambda_k$ is nondecreasing. Fix $\lambda$ with $N(\lambda)>0$. If there is a largest $k$ with $\lambda_k\le\lambda$, then by (13) $F\le\lambda$ on $(0,m]$, and

$$
V(\lambda)\ge\frac{m^d}{d!}\ge\frac{g(k+d)^d}{d!}=\binom{k+d}{d}=N(\lambda).
$$

If there is no largest $k$, the same argument for every $k$ gives $V(\lambda)=\infty$. $\square$

The class in Theorem \ref{thm:G} contains symbols that are not powers. For example $F(r)=1/(1+r)$ qualifies for $d\ge3$, since $r^{d-1}/(1+r)^2$ is increasing. Without the hypothesis the bound may fail. For $d=3$ and $F(r)=1/r+1/r^2$, where $r^2|F'(r)|=1+2/r$ decreases, the ratio $N/V$ at the ground state is $1.4164\ldots$.

# Below the threshold {#sec.below}

*Proof of Theorem \ref{thm:B}.* The assumption means $1\le\eta<2$ with $d\ge2$, or $0<\eta<2$ with $d=1$. By Lemma \ref{lem:key}, $D$ is strictly decreasing, so its maximum over levels is at $k=0$ only. Inserting $x=d$ in (9) gives (3), and for $d=1$, $p=0$ it gives $e^{-\psi(1)}=e^\gamma$. For $p=1-d$ we have $\Gamma(d+p)=1$ and $d!\,((d-1)!)^{-d/(d-1)}=d\,((d-1)!)^{-1/(d-1)}$. As $p\to-d$, $\Gamma(d+p)\to\infty$ while the exponent $d/p$ tends to $-1$, so $K\to\infty$.

It remains to study (4). With $n=d-1$, $\ln K=-A_n$, where $A_n=\frac1n\sum_{j=1}^n\ln\frac{j}{n+1}$. Put $\theta_j=\frac{j}{n+1}$. Then $\frac{j}{n+1}=(1-\theta_j)\frac{j}{n+2}+\theta_j\frac{j+1}{n+2}$, and strict concavity of the logarithm gives

$$
\ln\frac{j}{n+1}>(1-\theta_j)\ln\frac{j}{n+2}+\theta_j\ln\frac{j+1}{n+2}.
$$

Sum over $1\le j\le n$. On the right, the coefficient of $\ln\frac{i}{n+2}$ is $\frac{n+1-i}{n+1}+\frac{i-1}{n+1}=\frac{n}{n+1}$ for every $1\le i\le n+1$. Hence $nA_n>\frac{n}{n+1}(n+1)A_{n+1}$, that is $A_{n+1}<A_n$, and $K$ is strictly increasing. By Stirling's formula $A_n\to\int_0^1\ln s\,ds=-1$, so $K\to e$. $\square$

*Proof of Theorem \ref{thm:C}, staircase.* Fix $d\ge2$ and write $\delta_k(p)$ for $\delta(k+d)$. Equation (5) is $\delta_k(p)=0$. By Lemma \ref{lem:key}, $\delta_k(1-d)<0$ (there $\eta=1$) and $\delta_k(2-d)>0$ (there $\eta=0$). Since $\delta_k$ is continuous and strictly increasing in $p$, there is exactly one root $p_k$ in $(1-d,2-d)$, and $\delta_k(p)\le0$ if and only if $p\le p_k$. At $p=p_k$ the function $\delta$ vanishes at $x=k+d$, so by part 3 of the lemma $\delta_{k+1}(p_k)<0$, which means $p_k<p_{k+1}$. For fixed $p<2-d$, $D$ is positive for large $x$ and tends to $0$, so $\delta_k(p)<0$ for some $k$. Hence $p_k>p$ for that $k$, and $p_k\to2-d$.

For $1-d<p<2-d$ the sequence $D(k+d)$ increases and then decreases, by part 3. So level $k$ is a maximiser if and only if $\delta_{k-1}(p)\ge0$ (no condition if $k=0$) and $\delta_k(p)\le0$, that is $p_{k-1}\le p\le p_k$. The value (6) is (9) at $x=k+d$.

*Proof of Theorem \ref{thm:C}, asymptotics.* Expanding (11) in $1/x$, uniformly for $p$ near $2-d$,

$$
\delta(x)=-\frac{\eta}{2x^2}+\frac{d^2-3d+3-p^2}{3x^3}+O(x^{-4}). \tag{14}
$$

At $p=2-d$ the numerator of the second term is $d-1$. Since $p_k\to2-d$, setting $\delta(k+d)=0$ gives $2-d-p_k=\frac{2(d-1)}{3k}(1+o(1))$.

As $D\to0$, $D(x)=-\sum_{j\ge0}\delta(x+j)$, and (14) gives, uniformly for small $\eta>0$,

$$
D(x)=\frac{\eta}{2x}-\frac{d-1+O(\eta)}{6x^2}+O(x^{-3}). \tag{15}
$$

Choose $X$ so that, for $\eta$ small and $x\ge X$, $D(x)\le\frac{\eta}{2x}-\frac{d-1}{12x^2}$. At the finitely many levels with $x<X$, $D$ is negative for $\eta=0$ by Theorem \ref{thm:A}, hence for small $\eta$ by continuity. So $D(x)>0$ forces $w=1/x\le\frac{6\eta}{d-1}$. In that range (15) reads $D=\frac{\eta}{2}w-\frac{d-1}{6}w^2+O(\eta^3)$. The quadratic has its maximum $\frac{3\eta^2}{8(d-1)}$ at $w_*=\frac{3\eta}{2(d-1)}$. The levels are spaced by $O(\eta^2)$ in $w$ near $w_*$, which changes the value by $O(\eta^4)$ only. So $\max D=\frac{3\eta^2}{8(d-1)}+O(\eta^3)$, the maximiser satisfies $w=w_*(1+o(1))$, and (7) follows from $K=e^{d\max D}$. $\square$

# Consequences and comparison {#sec.consequences}

```{=latex}
\begin{corollary}[Riesz means]\label{cor:riesz}
```

Under the hypothesis of Theorem \ref{thm:G}, for every $\sigma>0$ and every $\lambda$, with eigenvalues $\lambda_j$ repeated according to multiplicity,

$$
\sum_j(\lambda-\lambda_j)_+^\sigma\le\int_{\mathbb{C}^d}\bigl(\lambda-F(|z|^2)\bigr)_+^\sigma\,\frac{dz}{\pi^d}
$$

if $F$ is nondecreasing, and the same holds with $(\lambda_j-\lambda)_+$ and $(F-\lambda)_+$ if $F$ is nonincreasing.

```{=latex}
\end{corollary}
```

<!-- statement
id: cor.riesz
label: PROVED
-->

*Proof of Corollary \ref{cor:riesz}.* Both sides have the form $\sigma\int_{-\infty}^\lambda(\lambda-\mu)^{\sigma-1}M(\mu)\,d\mu$, with $M=N$ on the left and $M=V$ on the right. Apply Theorem \ref{thm:G}. The decreasing case is the same for $-F$. $\square$

For $\sigma\ge1$ this is contained in the Berezin-Lieb inequality (1), for any symbol. The new range is $0<\sigma<1$.

It is instructive to see what (1) gives for the count itself. Let $p>0$. With $\varphi(s)=(\lambda-s)_+$ the right side of (1) is $\frac{p}{d+p}\lambda V(\lambda)$, and the left side is at least $(\lambda-\mu)N(\mu)$ for $\mu<\lambda$. Choosing $\lambda=(1+\frac pd)\mu$, which is optimal, gives

$$
N(\mu)\le\Bigl(1+\frac pd\Bigr)^{d/p}V(\mu).
$$

The constant lies between $1$ and $e$, and tends to $e$ as $p\to0$. For $d\ge2$, Theorem \ref{thm:A} replaces it by $1$ for all $p>0$; for $d=1$ it does so for $p\ge1$, and Theorem \ref{thm:B} gives the best constant $\Gamma(1+p)^{-1/p}$ for $0<p<1$.

# Certified values {#sec.cert}

The proofs above are analytic and use no computation. The numerical values were computed independently with outward-rounded interval arithmetic in C99. The program implements the logarithm and all other functions it needs from the basic operations in directed rounding, and links no mathematical library. Table 1 lists $K(d,p)$ and the maximising level.

| $\eta$ | $d=1$ | $d=2$ | $d=3$ | $d=4$ | $d=6$ |
|:--|:--|:--|:--|:--|:--|
| $1/20$ | 1.02162 [0] | 1.001878 [12] | 1.001425 [24] | 1.001272 [37] | 1.001148 [62] |
| $1/10$ | 1.04426 [0] | 1.007562 [5] | 1.005799 [11] | 1.005193 [17] | 1.004702 [29] |
| $1/4$ | 1.11911 [0] | 1.049484 [1] | 1.038817 [3] | 1.035047 [5] | 1.031945 [9] |
| $1/2$ | 1.27323 [0] | 1.233700 [0] | 1.178097 [0,1] | 1.171281 [1] | 1.157048 [2] |
| $3/4$ | 1.48154 [0] | 1.538932 [0] | 1.545026 [0] | 1.535594 [0] | 1.503446 [0] |
| $1$ | 1.78107 [0] | 2 [0] | 2.121320 [0] | 2.201284 [0] | 2.303111 [0] |

: The best constant $K(d,2-d-\eta)$, truncated, with the maximising level in brackets.

Along each row of Table 1 the maximising level does not decrease with the dimension, and down each column it falls to $0$, which it has reached by $\eta=3/4$ in every column shown. The exponents at which it changes are the roots $p_k$: the maximiser moves from level $k$ to level $k+1$ as $p$ increases through $p_k$. Table 2 lists the first of them for $d=2$, where $p=-\eta$, so the two tables can be compared directly. For instance, $\eta=1/4$ gives $p=-1/4$, which lies between $p_0$ and $p_1$, and Table 1 shows level $1$.

| $k$ | 0 | 1 | 2 | 3 | 4 | 5 |
|:--|:--|:--|:--|:--|:--|:--|
| $p_k$ | $-0.3479648$ | $-0.2262630$ | $-0.1683330$ | $-0.1341778$ | $-0.1115971$ | $-0.0955431$ |

: The first switching exponents for $d=2$, truncated. The threshold is $p=0$.

The entries of Tables 1 and 2 are truncations of enclosures, so every printed digit is certified.

Table 3 states what the program checks and in which ranges. Its third row tests the inequality of Theorem \ref{thm:A} on a grid; this is a control on the analysis and not a part of the proof.

| Computation | What is checked | Checks |
|:----------------|:-------------------------|:----|
| Switching exponents | enclosures of $p_k$, sign change, monotonicity and $1-d<p_k<2-d$, for $2\le d\le8$, $0\le k\le9$ | 350 |
| Maximiser and constant | the maximising level and the value of $K$ | 445 |
| Bound with constant one | $N<V$ at levels $0\le k\le100$ on a grid of $p\ge2-d$, $1\le d\le8$, $(d,p)\ne(1,1)$ | 40198 |
| Newtonian potential | $K(d,1-d)$ increasing and below $e$, $d\le12$ | 36 |

: The interval computations. All checks pass.

The tie at $d=3$, $p=-3/2$ is decided by an exact integer identity, since no interval of positive width can certify an equality. A separate high-precision script in Python (mpmath) recomputes the roots and constants, tests the integral formula (12), counts eigenvalues directly, and checks (7) numerically.

# Concluding remarks {#sec.concluding}

For power-type anti-Wick operators the comparison of the eigenvalue count with the phase-space volume is settled at every energy. The bound with constant one holds exactly for $p\ge2-d$. Below this exponent the best constant is explicit in Gamma functions, with the value $e^\gamma$ at $d=1$, $p=0$. For $d\ge2$ it is evaluated at the ground state for $\eta\ge1$ and at a level determined by (5) for $0<\eta<1$, and the excess is quadratic in the distance to the threshold. For $d=1$ it is evaluated at the ground state throughout, and the excess is linear. For general monotone radial symbols the condition that $r^{d-1}|F'(r)|$ be nondecreasing is sufficient, with an exponent that cannot be improved.

The radial structure is used in an essential way: it makes the operator diagonal and turns the problem into one for ratios of Gamma functions.

# Code and data {#sec.code}

The code and data are archived at https://github.com/mik-tf/anti-wick-phase-space-counting (DOI: 10.5281/zenodo.25641768). The command `bash code/run_all.sh` repeats every certificate and check; it needs an x86-64 Linux machine with `gcc`, `binutils` and Python with `mpmath`. The folder `code/` contains the interval program `cert_antiwick.c`, the script `run_all.sh`, which compiles it at two optimization levels, runs all certificates and sabotage tests and compares the outputs, the script `replay.sh`, which reruns one certificate, the cross-check `verify_mpmath.py` and the figure script `generate_figures.py`. The outputs behind Table 3 are, in order, `cert_roots.txt`, `cert_staircase.txt`, `cert_polya.txt` and `cert_endpoint.txt` in `results/`, with checksums in `results/SHA256SUMS`. The outputs at optimization levels `-O0` and `-O2` are byte-identical. Three sabotage runs, with a wrong threshold, a wrong constant and a wrong root, fail as they should. The file `code/c99_guard.log` records that the binaries contain no fused multiply-add, no x87 arithmetic, no hardware square root and no call to the mathematical library.

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for exploratory computation, derivations, code, checks, literature search and drafting.

# References {#sec.refs .unnumbered}

- **[Abr26a]** L. D. Abreu, *The isoperimetric inequality for the Ky Fan norm*, arXiv:2607.28376 (2026).
- **[Abr26b]** L. D. Abreu, *Isospectral majorization and isoperimetric inequalities for coherent states on the Bloch sphere*, arXiv:2608.12248 (2026).
- **[BC87]** C. A. Berger, L. A. Coburn, *Toeplitz operators on the Segal-Bargmann space*, Trans. Amer. Math. Soc. **301** (1987), no. 2, 813-829, doi:10.1090/S0002-9947-1987-0882716-4.
- **[Ber72]** F. A. Berezin, *Covariant and contravariant symbols of operators*, Math. USSR Izv. **6** (1972), no. 5, 1117-1151, doi:10.1070/IM1972v006n05ABEH001913.
- **[CG26]** T. Camper, S. Guan, *On Uniform Plunge Profiles for Time-Frequency Localization Operators*, arXiv:2612.09514 (2026).
- **[CM24]** T. Camper, M. Mitkovski, *A Semi-Classical Szegő-type Limit Theorem for Toeplitz Operators*, arXiv:2411.19298 (2024).
- **[Dau88]** I. Daubechies, *Time-frequency localization operators: a geometric phase space approach*, IEEE Trans. Inform. Theory **34** (1988), no. 4, 605-612, doi:10.1109/18.9761.
- **[DeP18]** G. De Palma, *The Wehrl entropy has Gaussian optimizers*, Lett. Math. Phys. **108** (2018), no. 1, 97-116, doi:10.1007/s11005-017-0994-3, arXiv:1703.02552.
- **[DO21]** V. Dewage, G. Ólafsson, *Toeplitz operators on the Fock space with quasi-radial symbols*, arXiv:2107.01465 (2021).
- **[DZ26]** G. Dai, L. Zhao, *Pólya's conjecture for hyperbolic balls and Berezin-Li-Yau type inequalities*, arXiv:2611.13910 (2026).
- **[EM16]** K. Esmeral, E. A. Maximenko, *Radial Toeplitz operators on the Fock space and square-root-slowly oscillating sequences*, Complex Anal. Oper. Theory **10** (2016), no. 7, 1655-1677, doi:10.1007/s11785-016-0557-0, arXiv:1505.07906.
- **[FLPS23]** N. Filonov, M. Levitin, I. Polterovich, D. A. Sher, *Pólya's conjecture for Euclidean balls*, Invent. Math. **234** (2023), no. 1, 129-169, doi:10.1007/s00222-023-01198-1.
- **[FMS25]** P. Freitas, J. Mao, I. Salavessa, *Pólya-type inequalities on spheres and hemispheres*, Ann. Inst. Fourier **75** (2025), no. 3, 979-1051, doi:10.5802/aif.3657.
- **[Fra23]** R. L. Frank, *Sharp inequalities for coherent states and their optimizers*, Adv. Nonlinear Stud. **23** (2023), no. 1, 20220050, doi:10.1515/ans-2022-0050, arXiv:2210.14798.
- **[Lap97]** A. Laptev, *Dirichlet and Neumann eigenvalue problems on domains in Euclidean spaces*, J. Funct. Anal. **151** (1997), no. 2, 531-545, doi:10.1006/jfan.1997.3155.
- **[Lie73]** E. H. Lieb, *The classical limit of quantum spin systems*, Commun. Math. Phys. **31** (1973), no. 4, 327-340, doi:10.1007/BF01646493.
- **[LY83]** P. Li, S. T. Yau, *On the Schrödinger equation and the eigenvalue problem*, Commun. Math. Phys. **88** (1983), no. 3, 309-318, doi:10.1007/BF01213210.
- **[NRT25]** F. Nicola, F. Riccardi, P. Tilli, *The isoperimetric inequality for partial sums of Toeplitz eigenvalues in the Fock space*, arXiv:2503.07069 (2025).
- **[NRT26]** F. Nicola, F. Riccardi, P. Tilli, *On the existence of extremizers for the sum of eigenvalues of Toeplitz operators*, arXiv:2607.20965 (2026).
- **[NT22]** F. Nicola, P. Tilli, *The Faber-Krahn inequality for the short-time Fourier transform*, Invent. Math. **230** (2022), no. 1, 1-30, doi:10.1007/s00222-022-01119-8, arXiv:2106.03423.
- **[Old15]** J. P. Oldfield, *Two-term Szegő theorem for generalised anti-Wick operators*, J. Spectr. Theory **5** (2015), no. 4, 751-781, doi:10.4171/JST/113, arXiv:1404.2256.
- **[Ped26]** H. L. Pedersen, *Inequalities for ratios of Gamma functions*, arXiv:2609.28523 (2026).
- **[Pol61]** G. Pólya, *On the eigenvalues of vibrating membranes*, Proc. London Math. Soc. (3) **11** (1961), 419-433, doi:10.1112/plms/s3-11.1.419.
- **[Qi10]** F. Qi, *Bounds for the ratio of two gamma functions*, J. Inequal. Appl. **2010** (2010), 493058, doi:10.1155/2010/493058.
- **[QG11]** B. N. Guo, F. Qi, *An extension of an inequality for ratios of gamma functions*, J. Approx. Theory **163** (2011), no. 9, 1208-1216, doi:10.1016/j.jat.2011.04.003, arXiv:0902.2513.
- **[QL12]** F. Qi, Q. M. Luo, *Bounds for the ratio of two gamma functions: from Wendel's and related inequalities to logarithmically completely monotonic functions*, Banach J. Math. Anal. **6** (2012), no. 2, 132-158, doi:10.15352/bjma/1342210165.
- **[RW02]** G. D. Raikov, S. Warzel, *Quasi-classical versus non-classical spectral asymptotics for magnetic Schrödinger operators with decreasing electric potentials*, Rev. Math. Phys. **14** (2002), 1051-1072, doi:10.1142/S0129055X02001491, arXiv:math-ph/0201006.
- **[Roz10]** G. Rozenblum, *On lower eigenvalue estimates for Toeplitz operators with radial symbols in Bergman spaces*, arXiv:1012.3528 (2010).
- **[Shu01]** M. A. Shubin, *Pseudodifferential Operators and Spectral Theory*, 2nd ed., Springer, Berlin, 2001, doi:10.1007/978-3-642-56579-3.
