"""Erdős #128: enumerate maximal triangle-free circulants Cay(Z_n, S), up to multiplier equivalence.

A circulant is triangle-free iff S (symmetric) has no s1+s2 = s3 with s_i in S.
If a triangle-free circulant were a counterexample, so is any triangle-free circulant
containing it (adding edges never lowers e(T)), so only S maximal under adding a pair {x,-x} matter.
Output, per line: n d S   (S given as the representatives x <= n/2)
"""
import sys
from math import gcd


def enum(n):
    reps = list(range(1, n // 2 + 1))
    full = (1 << n) - 1

    def sym(x):
        return (1 << x) | (1 << ((n - x) % n))

    def rot(mask, s):  # mask shifted by s mod n
        s %= n
        return ((mask << s) | (mask >> (n - s))) & full

    def ok_add(mask, x):
        # adding {x,-x} to sum-free symmetric mask keeps it sum-free?
        new = mask | sym(x)
        # need: no a,b in new with a+b in new. check sums involving x or -x
        for y in (x, (n - x) % n):
            # y + a in new for a in new  <=> new & rot(new, y) != 0
            if new & rot(new, y):
                return False
        return True

    units = [u for u in range(1, n) if gcd(u, n) == 1]
    seen = set()
    out = []

    def canon(rs):
        best = None
        for u in units:
            t = tuple(sorted(min((u * x) % n, n - (u * x) % n) for x in rs))
            if best is None or t < best:
                best = t
        return best

    def rec(i, mask, chosen):
        if i == len(reps):
            # maximality: no rep outside can be added
            for x in reps:
                if not (mask >> x) & 1 and ok_add(mask, x):
                    return
            c = canon(chosen)
            if c not in seen:
                seen.add(c)
                out.append(c)
            return
        x = reps[i]
        if ok_add(mask, x):
            rec(i + 1, mask | sym(x), chosen + [x])
        # skip x: only worthwhile if x could still be blocked later or already blocked
        rec(i + 1, mask, chosen)

    rec(0, 0, [])
    return out


if __name__ == "__main__":
    lo, hi = int(sys.argv[1]), int(sys.argv[2])
    for n in range(lo, hi + 1):
        res = enum(n)
        for S in res:
            d = sum(1 if 2 * x == n else 2 for x in S)
            print(n, d, " ".join(map(str, S)))
        print(f"# n={n} maximal={len(res)}", file=sys.stderr, flush=True)
