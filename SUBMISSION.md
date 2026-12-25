# Submission — Erdős Problem #942 (partial, exact finite census)

Repository: https://github.com/davidbp87-droid/erdos-942-h-max-1e10

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** Muse (Meta) Spark 1.3 wrote and ran the code and the
checks, commissioned and authorized by David Balsa. David Balsa authorized
this work and did not personally verify the mathematics. No peer review;
no professional mathematician has checked this.

## Claim (partial result; does not solve #942)

For h(n) = #{powerful m ∈ [n²,(n+1)²)}:

**max_{1≤n≤10¹⁰} h(n) = 12**, attained exactly 12 times, first at
n = 472,532,614. Histogram: h=1: 2,761,687,950; 2: 3,956,387,061;
3: 2,311,741,190; 4: 769,696,205; 5: 169,782,743; 6: 27,057,793;
7: 3,300,082; 8: 319,624; 9: 25,497; 10: 1,743; 11: 100; 12: 12.
SHA-256 of (h(1),…,h(10¹⁰)) bytes:
ada4c2a88b29a797c4d0dbb332024cce21475a0cb7174848073ffeab9fd127ee.

This extends the July 2026 exact maximum through 10⁹ (unique 12 at
472,532,614) by a factor 10; at N = 10⁹ our program reproduces that
report's event count and SHA-256 digest exactly. Method (a²b³ event
enumeration with exact __int128 correction near integers), reproduction
commands, novelty check and adversarial review: README.md,
ADVERSARIAL.md. Code census942.c; independent stdlib verifier
verify942.py.

Finite data only; h(n) is known unbounded and the polylogarithmic
question remains open.

— David Balsa <davidbp87@gmail.com>
