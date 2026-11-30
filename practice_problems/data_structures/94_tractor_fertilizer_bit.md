# P94. Tree Heights and Smart Tractor Fertilizer Operations

**Source:** Sheet 8 — January 21, 2024 On-Campus Online Assessment (13 LPA SP Drive) `[Candidate-Verified Full]`

---

## Problem Statement

There are `N` trees (`1`-indexed `1..N`). Initially tree `i` has height `A[i]` and per-unit fertilizer growth factor `B[i]`.

Over `M` days, you process queries `(T, L, R, K)`:
- **`T == 1` (Fertilize range `[L..R]`):** Apply `K` units of fertilizer to every tree `i` in `L..R`, increasing tree `i`'s height by `K * B[i]`.
- **`T == 2` (Trim tree `j = R - L + 1` or tree `j`):** Inspect tree `j = R - L + 1`; if its current height strictly exceeds `K`, trim it down to exact height `K`.

After all `M` operations complete, return the **total height sum of all `N` trees** modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `A = [2, 3, 4]`, `B = [1, 2, 3]`, queries = `[(1, 1, 3, 2), (2, 1, 2, 5)]` (`j = 2 - 1 + 1 = 2`, cap `5`)
- **Output:** `19`
- **Explanation:**
  - Initially `[2, 3, 4]`.
  - Query 1 (`T=1, 1..3, K=2`): heights become `[2 + 2*1, 3 + 2*2, 4 + 2*3] = [4, 7, 10]`.
  - Query 2 (`T=2, j=2, K=5`): tree `2` has height `7 > 5`, trimmed to `5` $\implies [4, 5, 10]$.
  - Final sum = `4 + 5 + 10 = 19`.

---

## Constraints

- $1 \le N, M \le 10^5$
- $0 \le A[i], B[i], K \le 10^9$

---

## Optimal Approach (`O((N + M) log N)` Fenwick Tree + `__int128` Offset Tracking)

Maintain cumulative range fertilizer units `fert[i]` in a **Difference Fenwick Tree (BIT)**:
- **`T == 1 (L, R, K)`:** `bit.add(L, K); bit.add(R + 1, -K);` in $O(\log N)$.
- **Current height of tree `j`:** `currHeight(j) = baseOffset[j] + (__int128)B[j] * bit.prefix(j)` (initialized with `baseOffset[j] = A[j]`).
- **`T == 2 (trim tree j to <= K)`:** Query exact height `h = currHeight(j)` using `__int128` (never compare modulo $10^9 + 7$!). If `h > K`, update `baseOffset[j] = (__int128)K - (__int128)B[j] * bit.prefix(j)`!
- **Final Sum:** For `j = 1..N`, evaluate exact `currHeight(j)` via `bit.prefix(j)` and accumulate modulo $10^9 + 7$.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Range-Add Fenwick Tree + Offset Rebase** | $O((N + M) \log N)$ | $O(N)$ |
