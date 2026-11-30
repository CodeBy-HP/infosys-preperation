# P87. Kingdom of Eldoria — Induced Tree Subgraphs with Prime Connected Realms

**Source:** Sheet 7 — July 13, 2025 Online Assessment (Hard Q3) `[Candidate-Verified Full — Verbatim & Sample-Verified]`

---

## Problem Statement

You are given a rooted tree of `N` cities (`1..N`, rooted at `1`) described by a `1`-indexed parent array `Cities[1..N]` (`Cities[1] = -1`, `1 <= Cities[i] < i` for `i >= 2`).

For every **prime integer `p`** ($2 \le p \le N$), count the number of non-empty city subsets `S` whose **induced subgraph** in the tree contains **exact `p` connected components** ("realms").

Return the **sum of these counts across all prime `p`** modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `N = 3`, `Cities = [-1, 1, 1]` (star `1-2`, `1-3`)
- **Output:** `1`
- **Explanation:** Primes `<= 3`: `{2}`. Removing root `1` and selecting `{2, 3}` produces `2` disconnected nodes (`2` realms). No other subset gives `2` realms.

### Example 2
- **Input:** `N = 4`, `Cities = [-1, 1, 1, 1]`
- **Output:** `4`
- **Explanation:** Primes `<= 4`: `{2, 3}`.
  - `2` realms: pairs `{2,3}, {2,4}, {3,4}` (`3` ways).
  - `3` realms: `{2, 3, 4}` (`1` way).
  Total = `4`.

### Example 3
- **Input:** `N = 4`, `Cities = [-1, 1, 2, 1]` (`1-2`, `2-3`, `1-4`)
- **Output:** `5`

---

## Constraints

- $1 \le N \le 5000$
- `Cities[1] = -1`, `1 <= Cities[i] < i`

---

## Optimal Approach (`O(N^2)` Tree Knapsack DP)

Run a post-order Tree Knapsack DP `dp[u][c][taken]` = number of city subsets in subtree `u` forming `c` connected components (`0 <= c <= sz[u]`), with `taken = 0` (`u` excluded) or `taken = 1` (`u` included):

- Initialize `u`: `dp[u][0][0] = 1`, `dp[u][1][1] = 1`.
- Merge child `v` into `u` over `(c_u, c_v)`:
  - If `tu == 1` and `tv == 1`: edge `(u, v)` connects two chosen components, reducing component count to **`c_u + c_v - 1`**!
  - Otherwise: total components equals **`c_u + c_v`**.
- Using subtree-size bounds (`sz[u]`), every unordered pair of nodes merges at its LCA exactly once across the entire tree, giving strict **$O(N^2)$** time complexity!
- Sieve primes `p <= N` and sum `(dp[1][p][0] + dp[1][p][1]) % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Subtree-Size-Bounded Tree Knapsack DP** | $O(N^2)$ | $O(N^2)$ |
