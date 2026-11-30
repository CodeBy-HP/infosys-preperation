# P60. Minimum Interleaving Cost with K Magic Separators

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Morning Batch) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given two integer sequences `A` (length `N`) and `B` (length `M`), interleave all elements of `A` and `B` into a merged sequence of length `N + M` while preserving the internal relative order of `A` and of `B`.

Whenever two consecutive elements `prev` and `curr` are adjacent in the merged sequence, you normally pay transition cost `|prev - curr|`. However, you are given **up to `K` magic separators**: placing a separator between `prev` and `curr` waives the transition cost (`0` cost for that step).

Return the **minimum possible total interleaving cost**.

---

## Examples

### Example 1
- **Input:** `A = [1, 100]`, `B = [2, 101]`, `K = 1`
- **Output:** `2`
- **Explanation:** Interleave as `[1, 2 | 100, 101]` placing `1` magic separator between `2` and `100`. Transition costs: `|1 - 2| + 0 (separator) + |100 - 101| = 1 + 0 + 1 = 2`.

### Example 2
- **Input:** `A = [10, 20]`, `B = [5, 15]`, `K = 0`
- **Output:** `15`
- **Explanation:** Order `[5, 10, 15, 20]` incurs `|5-10| + |10-15| + |15-20| = 15`.

---

## Constraints

- $1 \le N, M \le 100$
- $0 \le K \le N + M$
- $-10^9 \le A[i], B[j] \le 10^9$

---

## Optimal Approach (`O(N * M * K)` 4D DP)

Maintain `dp[i][j][k][last]`:
- `i` elements consumed from `A` (`0 <= i <= N`),
- `j` elements consumed from `B` (`0 <= j <= M`),
- `k` magic separators spent (`0 <= k <= K`),
- `last` in `{0, 1}` indicating whether the most recent appended element was `A[i - 1]` (`0`) or `B[j - 1]` (`1`).

From any reachable state `(i, j, k, last)` with trailing value `prevVal = (last == 0 ? A[i - 1] : B[j - 1])`:
- Append `A[i]` (if `i < N`):
  - Without separator: transition to `(i + 1, j, k, 0)` adding `|prevVal - A[i]|`.
  - With separator (if `k < K`): transition to `(i + 1, j, k + 1, 0)` adding `0`.
- Symmetrically append `B[j]` (if `j < M`).

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **4D Interleaving DP** | $O(N \cdot M \cdot K)$ | $O(N \cdot M \cdot K)$ |
