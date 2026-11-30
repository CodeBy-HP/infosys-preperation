# P75. Modified House Robber with Minimum Profit Difference D

**Source:** Sheet 6 — July 2026 Online / On-Campus OA `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `profit[0..N-1]` representing the profit of each house along a street, along with a threshold `D >= 0`.

Select a subset of houses to **maximize total profit** subject to **both** constraints:
1. No two adjacent houses (`i - 1` and `i`) can both be chosen.
2. For any two **consecutively chosen** houses (`i` followed later by `j`, with `j >= i + 2`), their profits must differ by at least `D`:

$$|\text{profit}[i] - \text{profit}[j]| \ge D$$

---

## Examples

### Example 1
- **Input:** `profit = [5, 10, 6, 12]`, `D = 5`
- **Output:** `17`
- **Explanation:**
  - Choosing `0 (5)` then `2 (6)` violates `|5 - 6| < 5`.
  - Choosing `0 (5)` then `3 (12)` satisfies `3 - 0 >= 2` and `|5 - 12| = 7 >= 5`, total = `5 + 12 = 17` (`{1, 3}` violates adjacency).

### Example 2
- **Input:** `profit = [10, 1, 10, 100]`, `D = 20`
- **Output:** `110`
- **Explanation:** Pick `0 (10)` and `3 (100)` (`|10 - 100| = 90 >= 20`) $\implies 110$.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le \text{profit}[i], D \le 10^9$

---

## Optimal Approach (`O(N log N)` Coordinate-Compressed Max Segment Tree)

Let `dp[i]` be the maximum profit of a valid sequence ending at house `i`:
1. Coordinate-compress all unique `profit[i]` values into ranks `0..M - 1` in sorted vector `vals`.
2. Build a **Max Segment Tree** over `0..M - 1` storing maximum `dp` values seen at each profit rank.
3. Iterate `i = 0..N-1`:
   - First (when `i >= 2`), commit `dp[i - 2]` into the segment tree at rank `rank(profit[i - 2])`! Delaying insertion by `2` steps automatically guarantees **no adjacent house (`i - 1`)** can be queried!
   - Query `lowBest` over profit ranks `vals <= profit[i] - D` (`upper_bound(vals, profit[i] - D) - 1`).
   - Query `highBest` over profit ranks `vals >= profit[i] + D` (`lower_bound(vals, profit[i] + D)` to `M - 1`).
   - Set `dp[i] = max({0LL, lowBest, highBest}) + profit[i]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Delayed-Insert Max Segment Tree** | $O(N \log N)$ | $O(N)$ |
