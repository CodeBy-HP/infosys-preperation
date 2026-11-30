# P86. Array Partitioning with Subsegment Product Having >= X Factors

**Source:** Sheet 7 — July 13, 2025 Online Assessment `[Candidate-Verified Full — Verbatim]`

---

## Problem Statement

Given an integer array `A` of size `N` and an integer `X`, count the number of ways modulo $10^9 + 7$ to partition `A` into contiguous subsegments such that **every subsegment** has a product containing **at least `X` positive divisors**.

---

## Examples

### Example 1
- **Input:** `N = 2`, `X = 2`, `A = [2, 2]`
- **Output:** `2`
- **Explanation:** Partitions `[2] | [2]` (`2` divisors each) and `[2, 2]` (`4` divisors) are both valid.

### Example 2
- **Input:** `N = 3`, `X = 5`, `A = [2, 6, 8]`
- **Output:** `1`
- **Explanation:** Product of whole `[2, 6, 8] = 96` (`12` divisors >= 5). `[2, 6] = 12` (`6` divisors >= 5), leaving `[8]` (`4` divisors < 5). Only full array `[2, 6, 8]` is valid!

### Example 3
- **Input:** `N = 5`, `X = 3`, `A = [2, 2, 3, 2, 2]`
- **Output:** `3`

---

## Constraints

- $1 \le N, A[i] \le 10^5$
- $2 \le X \le 10^5$

---

## Optimal Approach (`O(N log(max A))` SPF Sieve + Two Pointers + Prefix DP)

Notice the divisor count of a subsegment product is $\prod_{p} (e_p + 1)$, which is **monotonically non-decreasing** as the subsegment expands!

1. Precompute Smallest Prime Factor (`spf`) up to `10^5`.
2. Maintain a two-pointer window `[l..r]` storing prime exponents `exp[p]` and exact current divisor count `divCount` (`<= 128 * X` so it fits comfortably in 64-bit `long long`!).
3. For each `r = 0..N-1`:
   - Multiply `A[r]`'s prime factors into `exp` and update `divCount`.
   - Advance `l` as long as `l <= r` and removing `A[l]` STILL leaves `divCount >= X`.
   - Wait: if `[l..r]` already achieves `divCount >= X`, then ANY cut before `l' <= l` (`0 <= l' <= l`) is valid! Thus `dp[r + 1] = prefDP[l]`!
   - Update `prefDP[r + 1] = (prefDP[r] + dp[r + 1]) % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **SPF Sieve + Monotonic Two Pointers + Prefix DP** | $O(V \log \log V + N \log V)$ | $O(V + N)$ |
