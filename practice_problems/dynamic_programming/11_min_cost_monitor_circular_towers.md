# P11. Minimum Cost to Monitor Circular Towers

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

`N` towers stand arranged in a circle (indexed `0` to `N - 1`). Tower `i` has a guard placement cost `cost[i]` and an `indicator[i]` $\in \{0, 1\}$.

Placing a guard at tower `i` covers:
- **3 towers** `(i - 1, i, i + 1) mod N` when `indicator[i] == 0` (radius = `1`), or
- **5 towers** `(i - 2, i - 1, i, i + 1, i + 2) mod N` when `indicator[i] == 1` (radius = `2`).

Find the **minimum total cost** required to monitor **all `N` towers**.

---

## Examples

### Example 1
- **Input:** `N = 5`, `cost = [1, 1, 1, 1, 1]`, `indicator = [0, 0, 0, 0, 0]`
- **Output:** `2`
- **Explanation:** Place guards at towers `0` (covers `4, 0, 1`) and `2` (covers `1, 2, 3`). Total cost = `2`.

### Example 2
- **Input:** `N = 5`, `cost = [1, 1, 1, 1, 1]`, `indicator = [1, 0, 0, 0, 0]`
- **Output:** `1`
- **Explanation:** Guard at tower `0` has `indicator = 1`, covering all 5 towers alone for cost `1`.

### Example 3
- **Input:** `N = 5`, `cost = [3, 4, 4, 4, 4]`, `indicator = [1, 0, 0, 0, 0]`
- **Output:** `3`
- **Explanation:** Guard at tower `0` covers all 5 towers for cost `3`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le \text{cost}[i] \le 10^9$
- $\text{indicator}[i] \in \{0, 1\}$

---

## Optimal Approach (`O(N)` Time, `O(N)` Space)

To break the circular dependency:
1. Tower `0` **must** be monitored by at least one guard `g` within its radius (`0, 1, 2, N - 2, N - 1` — at most **5 candidates**).
2. Fix a candidate guard `g` covering tower `0`:
   - If `1 + 2 * rad(g) >= N`: `g` alone monitors all `N` towers (`cost[g]`).
   - Otherwise, `g` monitors a contiguous block around `0`, leaving a **contiguous linear uncovered arc** `[L, R]` of length `M = N - (1 + 2 * rad(g))`.
3. Map every remaining guard `j != g` onto its linear coverage interval `[l_j, r_j]` inside `[0 .. M - 1]` (bucketed by right endpoint `r_j`).
4. Run linear weighted interval-covering DP over `[0 .. M - 1]`:
   $$dp[r + 1] = \min\big(dp[r + 1], \ \min_{l_j \le x \le r_j} dp[x] + \text{cost}[j]\big)$$
   Because each guard covers $\le 5$ towers, computing the inner minimum over `[l_j .. r_j]` takes at most 5 lookups ($O(1)$ per guard), yielding strictly **$O(N)$ total time**!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Cycle Breaking + Linear Interval DP** | $O(N)$ | $O(N)$ |
