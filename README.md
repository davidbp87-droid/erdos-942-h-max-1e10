# Erdős Problem #942 — exact maximum of h(n) for n ≤ 10¹⁰

## Correction / follow-up (2026-12-25)

Correction / follow-up (2026-12-25, review): the list of locations with h(n)=12 below matches submission zktpyu, which already covered the range up to 10^12. This census to 10^10 is therefore already covered by that earlier work; it stands only as an independent reproduction on the smaller range, and the novelty claim in the text below is withdrawn.

**Partial result only.** This does not solve Erdős Problem #942 and is not
a prize claim.

## Problem

Let h(n) count the powerful integers (p | m ⇒ p² | m) in [n², (n+1)²).
Estimate h(n); in particular is there c > 0 with h(n) < (log n)^{c+o(1)}
for all large n and h(n) > (log n)^{c−o(1)} infinitely often?
(erdosproblems.com/942, checked 2026-12-24; open. The limsup variant
h(n) → ∞ along a subsequence was formalized in Lean in December 2026;
the polylogarithmic question remains open.)

## Result

**max_{1≤n≤10¹⁰} h(n) = 12**, attained exactly **12 times**, first at
n = 472,532,614. Full histogram over 1 ≤ n ≤ 10¹⁰:

```
1:2761687950 2:3956387061 3:2311741190 4:769696205 5:169782743
6:27057793 7:3300082 8:319624 9:25497 10:1743 11:100 12:12
```

- Non-square powerful integers enumerated: 11,725,636,648 events.
- SHA-256 of the byte sequence (h(1), …, h(10¹⁰)):
  `ada4c2a88b29a797c4d0dbb332024cce21475a0cb7174848073ffeab9fd127ee`
- FNV-1a64 of the same bytes: `6b9151e18648cf5f`.
- Locations with h(n) = 12 (all 12, from the identical rerun in
  `results.log`): 472532614, 2015400032, 2136293282, 2771315252,
  3232204084, 3274951320, 3470258553, 4785314012, 5105889373,
  6111065433, 8036398537, 8384868992. The rerun reproduced the same
  event count, histogram, FNV and SHA-256 digests exactly.
  ADVERSARIAL.md lists the 12 powerful integers at n = 472,532,614,
  independently checked.

This extends the July 2026 exact computation (erdosproblemaday report
942: max h(n) = 12 uniquely at n = 472,532,614 for n ≤ 10⁹) by a factor
10 in range; the maximum does not increase, and h(n) = 11 occurs only
100 times up to 10¹⁰.

## Method and exactness

Every powerful m has a unique form a²b³ with b squarefree, and
h(n) = 1 + #{(a,b) : b ≥ 2 squarefree, ⌊ab√b⌋ = n}. The program
enumerates these events segmented over n-blocks. Floating point
(long double) only proposes ⌊ab√b⌋; whenever the fractional part is
within 10⁻⁷ of an integer (2,255 times in the full run), the value is
corrected by exact unsigned __int128 comparison of a²b³ against n² and
(n+1)². The long-double error in ab√b ≤ 10¹⁰ is below 10⁻⁹, far under
the 10⁻⁷ correction threshold, so no event can be misassigned.

Validation: at N = 10⁹ the program reproduces the July 2026 report
exactly — 1,171,766,332 events, unique maximum 12 at n = 472,532,614,
and SHA-256 `d04a9b29d9b1d18d62aeae6a78be5c5d029039f1f2b12f0f52b935dc2fb9e865`
of (h(1),…,h(10⁹)), identical to the published digest. At N = 10⁸,
max h = 10 first at n = 524,827, matching the report's discussion.
verify942.py (stdlib) recomputes h(n) independently in pure Python for
n ≤ 200,000 (same MAX/HIST/FNV/SHA) and lists the powerful integers in
[n²,(n+1)²) for any given n by exact integer arithmetic, with a
negative control.

## Reproduce

```
gcc -O2 -o census942 census942.c -lm
nice -n 10 ./census942 10000000000 50000000 records.csv
python3 verify942.py 200000 472532614 12
```

## Novelty check (2026-12-24)

erdosproblems.com/942 open; Formal Conjectures research-open for the main
statement. December 2026 activity is the Lean limsup variant only.
OEIS A119241 (g(n) = h(n)−1) b-file ends at n = 10,000. No exact maximum
beyond 10⁹ was found in OEIS, Zenodo/DataCite, or December 2026 claims.
Search report, not a proof of priority.

## Disclosure

Computed with AI assistance: Muse (Meta) Spark 1.3 wrote and ran the code
and checks, commissioned and authorized by David Balsa, who did not
personally verify the mathematics. No peer review. See SUBMISSION.md.
