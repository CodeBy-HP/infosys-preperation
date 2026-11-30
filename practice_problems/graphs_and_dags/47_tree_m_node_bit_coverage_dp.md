# P47. Tree M-Node Bit-Coverage Score Maximization

**Source:** Sheet 4 — January 19, 2026 On-Campus Assessment (SP L3 Candidate — Complex Q4) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given a rooted tree of `N` nodes (`0..N-1`, rooted at `0`). Node `u` has base reward `val[u]` and a bitmask `nodeMask[u]` over `B` capability bits (`0 <= nodeMask[u] < 2^B`).

You must select a subset `S` of **exact `M` nodes**. The score of `S` consists of:
1. **Node rewards:** $\sum_{u \in S} \text{val}[u]$.
2. **Parent-child pair bonuses:** For every edge `(parent, child)` where **both** `parent` and `child` belong to `S`, add `pairBonus`.
3. **Bit-coverage bonus:** Let $C = \bigvee_{u \in S} \text{nodeMask}[u]$ be the bitwise OR of masks of selected nodes:
   - Add `perBitBonus * popcount(C)`.
   - If `C == (1 << B) - 1` (all `B` bits covered), additionally add `fullBonus`.

Return the **maximum possible score** over any `M`-node subset.

---

## Examples

### Example 1
- **Input:** `N = 4`, tree edges `[(0, 1), (0, 2), (1, 3)]`, `M = 2`, `B = 2`, `val = [5, 4, 6, 3]`, `nodeMask = [1 (01), 2 (10), 1 (01), 3 (11)]`, `pairBonus = 10`, `perBitBonus = 2`, `fullBonus = 5`
- **Output:** `28`
- **Explanation:** Select `{0, 1}`:
  - Base values: `5 + 4 = 9`.
  - Parent-child edge `(0, 1)` selected $\implies +10$.
  - Bitwise OR: `01 | 10 = 11` (all 2 bits covered!) $\implies +2 \times 2 + 5 = +9$.
  - Total = `9 + 10 + 9 = 28`!

---

## Constraints

- $1 \le M \le N \le 50$
- $1 \le B \le 6$ ($2^B \le 64$)

---

## Optimal Approach (Tree Knapsack DP `dp[u][picked][covMask][taken_u]`)

Run a post-order DFS computing:

$$\text{dp}[u][k][\text{mask}][t]$$

representing the maximum node + parent-child bonus score in subtree `u` when choosing `k` nodes (`0 <= k <= min(M, sz[u])`), achieving bitwise OR `mask`, with root `u` taken (`t = 1`) or skipped (`t = 0`).

1. **Initialize leaf state for `u`:**
   - `t = 0`: `k = 0, mask = 0 -> 0`.
   - `t = 1`: `k = 1, mask = nodeMask[u] -> val[u]`.
2. **Merge child `v` into `u`:** Combine `(k1, m1, t1)` of `u` and `(k2, m2, t2)` of `v` into `(k1 + k2, m1 | m2, t1)`, adding `+pairBonus` whenever `t1 == 1 && t2 == 1`. Using `sz[u]` subtree bounds keeps knapsack merging tight.
3. **Final Answer:** Over all `mask in [0..(1<<B)-1]` and `t in {0, 1}`, maximize `dp[0][M][mask][t] + bitCoverageScore(mask)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Tree Knapsack + Bitmask OR DP** | $O(N \cdot M^2 \cdot 4^B)$ (with tight `sz[u]` bounds) | $O(N \cdot M \cdot 2^B)$ |
