# P78. Alternating GCD (> g) and LCM (< l) Array Counting

**Source:** Sheet 7 — February 9–10, 2026 Online / SP OA `[Candidate-Verified Full]`

---

## Problem Statement

Given positive integers `n`, `m`, `g`, and `l`, count the number of `1`-indexed arrays `arr[1..n]` modulo $10^9 + 7$ with elements in `[1..m]` satisfying:
- For every **odd** index `i` ($1 \le i < n$): $\gcd(\text{arr}[i], \text{arr}[i + 1]) > g$.
- For every **even** index `i` ($2 \le i < n$): $\text{lcm}(\text{arr}[i], \text{arr}[i + 1]) < l$.

---

## Examples

### Example 1
- **Input:** `n = 2`, `m = 4`, `g = 1`, `l = 5`
- **Output:** `6`
- **Explanation:** Index `1` is odd, so valid pairs `(u, v)` in `1..4` have `gcd(u, v) > 1`:
  `(2,2), (2,4), (3,3), (4,2), (4,4)` $\to$ `5` pairs (`(1,1)` has `gcd=1`!). Output is **`5`**.

### Example 2
- **Input:** `n = 3`, `m = 4`, `g = 1`, `l = 5`
- **Output:** `9`
- **Explanation:**
  - Pairs for `(1 -> 2)` (`gcd > 1`): `{(2,2), (2,4), (3,3), (4,2), (4,4)}` (`2` appears `2` times, `3` once, `4` twice).
  - Step `(2 -> 3)` (`lcm(u, v) < 5`, i.e., `<= 4`):
    - From `u = 2`: `v in {1, 2, 4}` (`3` ways $\implies 2 \times 3 = 6$).
    - From `u = 3`: `v in {1, 3}` (`2` ways $\implies 1 \times 2 = 2$).
    - From `u = 4`: `v in {1, 2, 4}` (`3` ways $\implies 2 \times 3 = 6$).
    Total = `6 + 2 + 6 = 14`.

---

## Constraints

- $1 \le n \le 10^4$
- $1 \le m \le 200$, $0 \le g \le m$, $1 \le l \le 10^9$

---

## Optimal Approach (`O(m^2 log m + n * E)`)

1. Precompute directed adjacency lists over `u, v in 1..m`:
   - `oddAdj[u]`: all `v` with `gcd(u, v) > g`.
   - `evenAdj[u]`: all `v` with `lcm(u, v) < l` (computed safely in 64-bit `u / gcd(u, v) * v`).
2. Run 1D DP `dp[u]` initialized to `1` for `u = 1..m`.
3. For each step `pos = 1..n - 1`: iterate over `oddAdj` when `pos % 2 == 1` and `evenAdj` when `pos % 2 == 0` to compute `nextDp[v]`.
4. Return `sum_{v=1..m} dp[v] % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Precomputed Directed Graph DP** | $O(m^2 \log m + n \cdot E)$ | $O(m^2)$ |
