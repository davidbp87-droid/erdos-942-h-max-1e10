#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #942.
(1) Recomputes h(n) for n<=NLIM by direct enumeration of a^2*b^3 (b squarefree)
    in pure Python; prints MAX/HIST/FNV/SHA to compare with census942.c.
(2) Witness check: exact list of powerful numbers in [n^2,(n+1)^2) for given n.
(3) Negative control: claimed h(n)+1 must be rejected.
Usage: verify942.py NLIM [witness_n claimed_h]
"""
import sys, hashlib, math
from collections import Counter

def squarefree_upto(B):
    sqf = bytearray(b"\x01") * (B + 1); sqf[0] = 0
    p = 2
    while p * p <= B:
        for m in range(p*p, B+1, p*p): sqf[m] = 0
        p += 1
    return sqf

def h_array(N):
    h = [1] * (N + 1)  # the square n^2 itself
    B = int(round((N + 1) ** (2/3))) + 2
    sqf = squarefree_upto(B)
    for b in range(2, B + 1):
        if not sqf[b]: continue
        b3 = b**3
        a = 1
        while a * a * b3 < (N + 1) ** 2:
            n = math.isqrt(a * a * b3)
            if n <= N: h[n] += 1
            a += 1
    return h

def powerful_in_interval(n):
    out = [(n*n, n, 1)]
    B = int(round((n + 1) ** (2/3))) + 2
    sqf = squarefree_upto(B)
    for b in range(2, B + 1):
        if not sqf[b]: continue
        b3 = b**3
        # a^2 in [n^2/b3, ((n+1)^2-1)/b3]
        lo = math.isqrt((n*n) // b3)
        hi = math.isqrt(((n+1)**2 - 1) // b3) + 1
        for a in range(max(1, lo - 1), hi + 2):
            v = a * a * b3
            if n*n <= v < (n+1)**2:
                out.append((v, a, b))
    return sorted(out)

def main():
    N = int(sys.argv[1])
    h = h_array(N)[1:]
    fnv = 1469598103934665603
    for v in h:
        fnv ^= v; fnv = (fnv * 1099511628211) % (1 << 64)
    print(f"N={N} MAXH={max(h)} ARGMAX={h.index(max(h))+1} "
          f"NMAX={h.count(max(h))} FNV1A64={fnv:016x} "
          f"SHA256_H={hashlib.sha256(bytes(h)).hexdigest()}")
    print("HIST", " ".join(f"{k}:{v}" for k, v in sorted(Counter(h).items())))
    if len(sys.argv) > 3:
        n, claimed = int(sys.argv[2]), int(sys.argv[3])
        lst = powerful_in_interval(n)
        print(f"witness n={n} h={len(lst)} claimed={claimed}")
        for v, a, b in lst:
            print(f"  {v} = {a}^2*{b}^3")
        ok = len(lst) == claimed
        print("witness check", "PASS" if ok else "FAIL")
        bad = powerful_in_interval(n)
        print("negative control claimed+1 rejected:", len(bad) != claimed + 1)
        sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
