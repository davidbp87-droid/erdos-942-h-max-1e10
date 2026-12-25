# Adversarial review — Erdős #942 census to 10¹⁰

## Objections considered

1. **Off-by-one in h.** The live definition includes n² itself, so
   h(n) = g(n)+1 where g counts powerful m in (n²,(n+1)²) (OEIS A119241).
   Our h(524827) = 10 matches the July report's normalization discussion
   (their g = 9 there). Histogram density of h = 1 is 0.27617, consistent
   with the known density ≈ 0.275–0.277.
2. **Floating-point misassignment.** Long double (64-bit mantissa)
   product a·(b√b) with a·b√b ≤ 10¹⁰ has absolute error ≪ 10⁻⁹.
   Events with fractional part within 10⁻⁷ of an integer are rechecked
   exactly with __int128 (2,255 corrections). An event could only be
   misassigned if the true fractional part were within 10⁻⁹ of an
   integer while the computed one were ≥ 10⁻⁷ away — impossible given
   the error bound. Also |ab√b − n| ≥ 1/(ab√b + n) ≥ 5·10⁻¹¹, so the
   exact check is decisive.
3. **Squarefree sieve.** b marked non-squarefree iff divisible by p² for
   some p ≥ 2 (marking multiples of p² for all p, prime or not, is
   correct: if p composite, p² multiple implies a prime square divides).
   B = max b with b³ < (N+1)² computed and adjusted by exact __int128
   comparisons.
4. **Chunk boundaries.** a_start per (block, b) is adjusted by exact
   long-double comparisons while a·b√b < L / (a−1)·b√b ≥ L; events with
   corrected n outside [L,R) are skipped, and every event's n is
   recomputed from a, so no double counting across blocks. The N = 10⁹
   SHA-256 match with the independent July computation over the full
   byte sequence is strong evidence against boundary errors.
5. **Independent implementation.** verify942.py recomputes h(n),
   n ≤ 200,000, in pure Python by direct a²b³ enumeration with
   math.isqrt; MAX/HIST/FNV/SHA must match census942.c at the same N
   (checked in clean-copy test). It also lists the 12 powerful integers
   in [472532614², 472532615²) exactly; negative control (claiming 13)
   is rejected.
6. **Overclaim.** A maximum over a finite range does not bound h(n)
   asymptotically; h is known unbounded. Stated in README/SUBMISSION.

## Verdict

Finite claim stands: max_{n≤10¹⁰} h(n) = 12, attained 12 times, first at
472,532,614, with the stated histogram and digests.
Class: **partial (exact finite census)**. No solver-trusted component.

## Witness at n = 472,532,614 (h = 12), independently listed by verify942.py

```
223287071293672996 = 472532614^2*1^3
223287071342645376 = 881284^2*66^3
223287071467548672 = 90938944^2*3^3
223287071475926808 = 23379^2*742^3
223287071631836544 = 32151772^2*6^3
223287071706384512 = 167065508^2*2^3
223287071735772833 = 6741529^2*17^3
223287071840761600 = 22960^2*751^3
223287071887095003 = 346397^2*123^3
223287072008175000 = 806835^2*70^3
223287072152787808 = 4579286^2*22^3
223287072165783500 = 2282074^2*35^3
```

Clean-copy test (2026-12-24): census942.c and verify942.py at N=200,000
agree exactly (MAXH=8, FNV d5f79a3e257dc88c, same SHA-256 and histogram);
witness check PASS, negative control rejected.
