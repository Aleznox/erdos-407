#!/usr/bin/env python3
"""Independent verifier for the Erdos #407 census (stdlib only).

Recomputes w(n) and v(n) for n <= 10^18 by a different grouping than
census407.c (iterate the smooth term first, sort in Python), and
checks the headline numbers, the distributions at 10^18, the
positive control against David Balsa's verified census to 10^12
(submission upenrg), and a negative control that re-runs the census
from scratch with tightened bounds (10^12, and 262402 vs 262403).
"""
from collections import Counter

N = 10**18

def census(limit=N):
    pow2, v = [], 1
    while v <= limit - 2:
        pow2.append(v); v *= 2
    pow3, v = [], 1
    while v <= limit - 2:
        pow3.append(v); v *= 3
    smooth, p3 = [], 1
    while p3 <= limit - 2:
        v = p3
        while v <= limit - 2:
            smooth.append(v); v *= 2
        p3 *= 3
    sums, trips = [], []
    for z in smooth:
        for y in pow3:
            yz = y + z
            if yz + 1 > limit:
                continue
            for x in pow2:
                n = yz + x
                if n > limit:
                    continue
                sums.append(n)
                a, b, c = sorted((x, y, z))
                trips.append((n, a, b))
    sums.sort()
    trips.sort()
    w, v = {}, {}
    i = 0
    while i < len(sums):
        j = i
        while j < len(sums) and sums[j] == sums[i]:
            j += 1
        w[sums[i]] = j - i
        i = j
    i = 0
    while i < len(trips):
        n, cnt, j = trips[i][0], 0, i
        while j < len(trips) and trips[j][0] == n:
            if j == i or trips[j][1:] != trips[j - 1][1:]:
                cnt += 1
            j += 1
        v[n] = cnt
        i = j
    return w, v

def stats(w, v, C):
    quad = distinct = maxw = nargmax = maxv = nargmaxv = 0
    argmax = None
    wdist, vdist = Counter(), Counter()
    largest_w, largest_v = {}, {}
    for n in sorted(w):
        if n > C:
            break
        c, d = w[n], v[n]
        quad += c; distinct += 1
        wdist[c] += 1; vdist[d] += 1
        if c > maxw:
            maxw, argmax, nargmax = c, n, 1
        elif c == maxw:
            nargmax += 1
        if d > maxv:
            maxv, nargmaxv = d, 1
        elif d == maxv:
            nargmaxv += 1
        for t in range(2, c + 1):
            largest_w[t] = n
        for t in range(2, d + 1):
            largest_v[t] = n
    return (quad, distinct, maxw, argmax, nargmax, maxv, nargmaxv,
            wdist, vdist, largest_w, largest_v)

def main():
    w, v = census()

    # Positive control: Balsa upenrg (VERIFIED 2026-12-26) to 10^12.
    quad, distinct, maxw, argmax, nargmax, maxv, nargmaxv, \
        wdist, vdist, lw, lv = stats(w, v, 10**12)
    assert quad == 549620, quad
    assert distinct == 482970, distinct
    assert maxw == 12 and argmax == 37 and nargmax == 1
    assert lw[5] == 847288609460, lw[5]
    print("control 10^12 (Balsa upenrg): PASS")

    # Headline census to 10^18.
    quad, distinct, maxw, argmax, nargmax, maxv, nargmaxv, \
        wdist, vdist, lw, lv = stats(w, v, N)
    assert quad == 2678115, quad
    assert distinct == 2492546, distinct
    assert maxw == 12 and argmax == 37 and nargmax == 1
    assert maxv == 9 and nargmaxv == 8, (maxv, nargmaxv)
    assert dict(wdist) == {1: 2329867, 2: 145994, 3: 11371, 4: 4810,
                           5: 310, 6: 93, 7: 46, 8: 31, 9: 15, 10: 6,
                           11: 2, 12: 1}, dict(wdist)
    assert dict(vdist) == {1: 2430344, 2: 51084, 3: 8645, 4: 2243,
                           5: 113, 6: 61, 7: 34, 8: 14, 9: 8}, dict(vdist)
    assert lw == {2: 999502313552216323, 3: 986628153899958401,
                  4: 870670575676278481, 5: 576460752303423497,
                  6: 262403, 7: 2563, 8: 2267, 9: 515, 10: 299,
                  11: 161, 12: 37}, lw
    assert lv == {2: 999502313552216323, 3: 986628153899958401,
                  4: 738514282042709107, 5: 131081, 6: 19699,
                  7: 2315, 8: 785, 9: 299}, lv
    assert sum(wdist.values()) == distinct
    assert sum(k * c for k, c in wdist.items()) == quad
    assert sum(vdist.values()) == distinct
    print("census 10^18: PASS")

    # Negative control: re-run the census from scratch with the bound
    # tightened.  A fresh enumeration to 10^12 (fresh term lists, not
    # a filter of the 10^18 result) must reproduce Balsa's 549,620
    # quadruples and must NOT give the 10^18 headline; likewise the
    # largest n with w(n) >= 6 must drop below 262403 when the bound
    # is tightened to 262402, and be exactly 262403 at bound 262403.
    # Either assertion fails if the enumeration ignores its bound or
    # the headline numbers are hard-coded rather than computed.
    w_t, v_t = census(10**12)
    quad_t = stats(w_t, v_t, 10**12)[0]
    assert quad_t == 549620, quad_t
    assert quad_t != 2678115
    w_b, v_b = census(262402)
    lw_b = stats(w_b, v_b, 262402)[9]
    assert lw_b.get(6, 0) < 262403, lw_b.get(6)
    w_a, v_a = census(262403)
    lw_a = stats(w_a, v_a, 262403)[9]
    assert lw_a[6] == 262403, lw_a.get(6)
    assert w[37] == 12 and w.get(38, 0) != 12
    print("negative control (tightened-bound re-runs): PASS")
    print("ALL PASS")

if __name__ == "__main__":
    main()
