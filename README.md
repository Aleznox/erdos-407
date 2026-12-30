# Erdős Problem #407: exact representation census to N = 10^18

## Claim (finite partial advance; #407 itself is already settled)

For `n = 2^a + 3^b + 2^c·3^d` with `a,b,c,d >= 0`, let `w(n)` be the
number of ordered quadruples `(a,b,c,d)` giving `n`, and `v(n)` the
number of distinct unordered value triples `{x,y,z}` (x a power of 2,
y a power of 3, z of the form `2^c·3^d`) with `x+y+z = n`.

For `n <= 10^18` there are exactly **2,678,115** ordered quadruples
over **2,492,546** distinct values of `n`. The largest `w` is **12**,
attained only at `n = 37`; the largest `v` is **9**, attained at 8
values of `n`. Distributions:

| k | #{n : w(n)=k} | #{n : v(n)=k} |
|---|---|---|
| 1 | 2,329,867 | 2,430,344 |
| 2 | 145,994 | 51,084 |
| 3 | 11,371 | 8,645 |
| 4 | 4,810 | 2,243 |
| 5 | 310 | 113 |
| 6 | 93 | 61 |
| 7 | 46 | 34 |
| 8 | 31 | 14 |
| 9 | 15 | 8 |
| 10 | 6 | 0 |
| 11 | 2 | 0 |
| 12 | 1 | 0 |

Largest `n <= 10^18` with `w(n) >= t`:
t=2: 999502313552216323; t=3: 986628153899958401;
t=4: 870670575676278481; t=5: 576460752303423497; t=6: 262403;
t=7: 2563; t=8: 2267; t=9: 515; t=10: 299; t=11: 161; t=12: 37.
In particular no `n` up to `10^18` above 262403 has `w(n) >= 6`,
and no `n` up to `10^18` above 131081 has `v(n) >= 5` (largest such
`n` in range is 131081), consistent
with the Bajpai–Bennett effective bound quoted below.

Checkpoints (quadruples / distinct n): 10^12: 549,620 / 482,970;
10^13: 760,315 / 677,730; 10^14: 1,008,477 / 909,730;
10^15: 1,312,645 / 1,195,975; 10^16: 1,705,583 / 1,566,588;
10^17: 2,151,108 / 1,989,740; 10^18: 2,678,115 / 2,492,546.
Full output in `results.txt`.

This extends the verified census to `10^12` (see Prior work) by a
factor of 10^6. It is an exact finite census only; #407 was settled
by Evertse–Győry–Stewart–Tijdeman, with effective bounds by
Bajpai–Bennett (at most 4 distinct solutions for n >= 131,082, at
most 9 for all n, as quoted in the upenrg review), and nothing here
claims anything beyond the finite range computed.

## Prior work and credit

- David Balsa, Erdős Problem a Day submission **upenrg** (VERIFIED
  2026-12-26), repository
  `davidbp87-droid/erdos-407-representations-census-1e12`: census to
  `10^12` with 549,620 quadruples, 482,970 distinct n, largest
  w = 12 only at n = 37, and largest n with w >= 5 equal to
  847,288,609,460. Our program reproduces all of these exactly as a
  positive control (see `verify407.py`).
- Evertse–Győry–Stewart–Tijdeman answered Newman's question;
  Bajpai–Bennett made it effective (bounds above, as quoted in the
  upenrg review; not re-derived here).

No code from prior work was used; the implementation here is our own.

## Novelty check (2026-12-29)

Checked before computing: Erdős Problem a Day submission upenrg (the
only #407 census submission located); web/GitHub search for an
Erdős #407 representations census beyond `10^12` (nothing located).
Absence of a located source is not proof none exists; no priority
claim is made. Re-check before submission.

## Method and exactness

`census407.c` enumerates every term triple with sum `<= N`: each term
is `>= 1`, so each term is `<= N-2` and the term lists (60 powers of
2, 38 powers of 3, 1,178 values `2^c·3^d` at N = 10^18) are complete.
It sorts the 2,678,115 sums to read off `w`, and sorts the sorted
value triples by `(n,x,y)` and deduplicates to read off `v`. Integer
arithmetic only, with `__int128` overflow checks. Runtime ~1 s.

`verify407.py` (Python 3, stdlib only, ~11 s) recomputes everything
by a different grouping, checks the Balsa `10^12` control, all
headline numbers and distributions at `10^18`, internal consistency,
and a negative control that re-runs the whole census from scratch
with the bound tightened to `10^12` (fresh term lists; it must give
Balsa's 549,620 quadruples, not the `10^18` headline) and with the
bound tightened to 262402 (the largest `n` with `w(n) >= 6` must
then drop below 262403, while at bound 262403 it is exactly 262403):
**ALL PASS**.

## Reproduce

```
gcc -O3 -march=native -Wall -Wextra -o census407 census407.c
./census407 1000000000000000000
python3 verify407.py
```

## Disclosure

Prepared by Aleznox with AI assistance (Muse, Meta); all computations
were executed and verified as described above.
