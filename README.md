# A limiting profile for chip-firing on the nonnegative integer lattice

## In short

Put M chips on the corner of an endless grid. A point holding two or more chips may "fire", sending one chip up and one to the right. The process always stops, and the number of times each point fires does not depend on the order of play. **We show that as M grows, the table of firing counts, suitably rescaled, settles down to one fixed shape.**

Two limits follow. The number of diagonal rows reached, divided by M^(2/3), converges to a constant H. The number of firings, divided by M^(5/3), converges to a constant B.

- **Setting:** R. Inagaki, T. Khovanova and A. Luo, "Chip-firing on the lattice of nonnegative integer points", [arXiv:2601.09125](https://arxiv.org/abs/2601.09125). They do not ask about growth. That question is ours, prompted by their tables.
- **Already known:** the order M^(2/3) for the number of rows, together with estimates that give our bounds on H ([FlareZ123/sniper](https://github.com/FlareZ123/sniper), Agent 26, 4 December 2026). Section 4 of that note states that the exact constant remains open. The same order is in Cameron-Lyons's submission for [Left to Solve mo-375252](https://lefttosolve.com/p/mo-375252) (17 December 2026). The order M^(5/3) for the firings follows from it in a few lines. The first steps of the proof (the row rule for any M, the shape of the rows about the centre, and termination) are also in Zixuan He's paper of 19 December 2026, according to our audit of prior work. See below.
- **Not found elsewhere:** the limiting shape and its uniqueness, the existence of both limits, an interval for B, and bounds with explicit coefficients that hold for every M ≥ 2.
- **Checked twice:** two AI referees, which are different models and worked separately, found no error in the proof. The first is the same model that produced the proof, in a separate session. They read an earlier write-up. A further AI session then read the paper in this repository and found no error, but it had seen the first report.
- **Status:** paper proof, not checked in Lean, not peer reviewed. No human expert has reviewed it yet.

## The result

Let N be the number of rows ever reached, counting the first, and T the number of firings.

| | Limit | Proved interval | Data at M = 2^40 (not a proof) |
|---|---|---|---|
| N / M^(2/3) | H | 0.860 to 1.626 | 1.39314 |
| T / M^(5/3) | B | 0.208 to 0.729 | 0.35227 |

For every M ≥ 1, 2^(−1/3) M^(2/3) ≤ N ≤ (9/2)^(1/3) M^(2/3) and T ≤ (3/4) M^(5/3). For every M ≥ 2, T ≥ (1/8) M^(5/3).

The limiting shape U(t, z) satisfies 2U_t = ⌊U_zz⌋ in a weak sense. The rounding in the chip game does not average out. It stays in the limit. H is the last time at which U is positive at the centre, and B is half the integral of U. We have no closed form for either.

## Why it works

A point that receives v chips fires ⌊v/2⌋ times. So each row of firing counts is the rounded-down average of neighbours in the row before, a random walk that loses a little at every step.

The difficulty is that rounding down is not continuous. Two families of exact integer solutions show what it can do at each whole-number curvature. They trap every possible limit between two one-sided conditions, and a comparison argument shows that only one shape meets both.

## Guide

| Path | Contents |
|---|---|
| [paper/paper.pdf](paper/paper.pdf) | The draft paper, 8 pages. **Start here** |
| [check/check.py](check/check.py) | Our finite tests: literal play, the row rule, the bounds |
| [check/ratios.py](check/ratios.py), [check/counts.txt](check/counts.txt) | Exact ratios from the stored counts for M = 2 to 2^40 |
| [check/first-referee/](check/first-referee) | The first referee's programs: 1,145 masses up to 2^27, and tests of the steps in the limit proof |
| [check/second-referee/](check/second-referee) | The second referee's programs: literal play to M = 600, every M up to a chosen size, very large M, and a direct (not rigorous) solution of the limiting equation |
| [check/run.sh](check/run.sh) | Runs everything |

The programs are evidence only. The proof does not use them.

## Check it yourself

```sh
sh check/run.sh         # under a minute, should end with ALL CHECKS PASS
sh check/run.sh long    # adds every M up to 1,000,000 and M = 2^33 to 2^40, roughly half an hour
cd paper && tectonic paper.tex
```

This needs Python 3.11 or later and a C and C++ compiler.

## Prior work

Searches on 22 December 2026 covered arXiv, zbMATH Open, Zenodo, DataCite, OpenCitations, MathWorld, Left to Solve, public code repositories and the web. They found the work credited above, and Zixuan He, "Two consecutive retreats force the terminal triangle in directed chip firing" (19 December 2026, repository [eli3360593302-hue/published-preprints](https://github.com/eli3360593302-hue/published-preprints), `papers/wrs-p010303/v1.0`). According to the audit, its Lemma 1 and section 2 cover the row recurrence for any starting mass, the central shape and termination. We have not read it ourselves. The upper bound for the number of rows uses an argument close to the source paper's proof of its Proposition 6.5. **The search for papers citing the source is incomplete, because OpenAlex refused the queries.** Semantic Scholar refused as well. If you know of earlier work, please open an issue.

Our earlier repository [chipfire-bottom-triangle](https://github.com/12fn/chipfire-bottom-triangle) treats the shape of the table for M = 2^n. Its bounds on the number of rows are reused here, with proofs.

## What is still open

- Closed forms for H and B, or narrow rigorous intervals.
- How fast the two ratios converge.
- Whether the length of the longest row, divided by M^(1/3), converges.
- A Lean formalisation.

## Use of AI

The question was found, and the proofs, programs and text were written, by AI systems (Anthropic's Claude models and OpenAI's GPT-6.3 Astra) under the direction of Finnegan Norris, who takes responsibility for the content.

## Cite

See [CITATION.cff](CITATION.cff). Please also cite Inagaki, Khovanova and Luo for the model, and FlareZ123/sniper for the growth order of the number of rows.

## Licence

Code and data: Apache 2.0 ([LICENSE](LICENSE)). Paper: CC BY 4.0 ([LICENSE-paper](LICENSE-paper)).
