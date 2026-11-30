# P93. Bob's Fuzzy Grid

**Source:** Sheet 8 — January 21, 2024 On-Campus Online Assessment (13 LPA SP Drive) `[Candidate-Verified Full]`

---

## Problem Statement

Fill an `N x M` grid with integers from `1..K` such that the absolute difference between the **row maximums** of any two consecutive rows (`max(row[r])` and `max(row[r + 1])`) is **at most `X`**.

Return the total number of valid grids modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `N = 3, M = 3, K = 1, X = 0`
- **Output:** `1`
- **Explanation:** All entries must be `1`, giving `1` valid grid.

### Example 2
- **Input:** `N = 2, M = 2, K = 2, X = 0`
- **Output:** `10`
- **Explanation:**
  - `W(1) = 1^2 - 0^2 = 1` row has max `1`; `W(2) = 2^2 - 1^2 = 3` rows have max `2`.
  - Since `X = 0`, consecutive row maxes must match: `1^2 + 3^2 = 1 + 9 = 10` grids.

---

## Constraints

- $1 \le N \le 10^4$, $1 \le M \le 10^9$
- $1 \le K \le 10^3$, $0 \le X \le K - 1$

---

## Optimal Approach (`O(N * K + K log M)`)

1. The exact number of length-`M` rows over `1..K` whose row maximum equals `v` ($1 \le v \le K$) is:

   $$W(v) = \big(v^M - (v - 1)^M\big) \bmod (10^9 + 7)$$

   Precompute all `W[1..K]` in $O(K \log M)$ using binary exponentiation.
2. Run row-by-row prefix-sum-accelerated DP:
   - `dp[1][v] = W[v]`
   - Build `pref[v] = sum_{u=1..v} dp[r - 1][u] % MOD`
   - `dp[r][v] = W[v] * (pref[min(K, v + X)] - pref[max(1, v - X) - 1]) % MOD`
3. Answer is `sum_{v=1..K} dp[N][v] % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Binary Exp Row-Max Weights + Prefix-Sum DP** | $O(N \cdot K + K \log M)$ | $O(K)$ |
