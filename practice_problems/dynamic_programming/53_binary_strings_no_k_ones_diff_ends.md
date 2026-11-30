# P53. Count Binary Strings of Length N with No K Consecutive 1s and Different End Bits

**Source:** Sheet 5 — August 1, 2026 Virtual Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given positive integers `N` and `K`, count the number of binary strings `S` of length `N` (modulo $10^9 + 7$) satisfying **both** conditions:

1. `S` does **not** contain `K` consecutive `'1'` characters (`"11...1"` of length `K`).
2. The first and last characters differ: `S[0] != S[N - 1]`.

---

## Examples

### Example 1
- **Input:** `N = 3`, `K = 2`
- **Output:** `2`
- **Explanation:** Valid length-3 binary strings with different ends are `"001"`, `"011"`, `"100"`, `"110"`. Only `"001"` and `"100"` avoid `"11"`.

### Example 2
- **Input:** `N = 3`, `K = 3`
- **Output:** `4`
- **Explanation:** All four strings `"001"`, `"011"`, `"100"`, `"110"` avoid `"111"`.

---

## Constraints

- $1 \le N \le 10^6$
- $1 \le K \le N + 1$

---

## Optimal Approach (`O(N)` Time, `O(N)` Space — Prefix-Sum DP)

If `N < 2` or `K <= 1`, return `0`.

Notice by **string reversal symmetry**, reversing any valid string starting with `'1'` and ending with `'0'` creates a unique valid string starting with `'0'` and ending with `'1'` (preserving no `K` consecutive `'1'`s). Therefore, both `(0...1)` and `(1...0)` counts are equal!

Compute the count for prefix starting at `'0'` (`dp0[1] = 1`, `dp1[1] = 0`):
- `dp0[i] = (dp0[i - 1] + dp1[i - 1]) % MOD` (strings ending in `'0'`).
- `dp1[i] = sum_{j = max(1, i - (K - 1))}^{i - 1} dp0[j]` via running prefix sum `pref0`, representing a `'0'` at index `j` followed by `1..K-1` consecutive `'1'`s up to `i`.

Return `(2 * dp1[N]) % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Prefix-Sum Accelerated DP + Symmetry** | $O(N)$ | $O(N)$ (or $O(K)$ circular buffer) |
