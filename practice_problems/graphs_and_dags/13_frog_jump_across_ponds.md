# P13. Frog Jump Across Ponds (Height and Color Constraint)

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Hyderabad KLU & Slot 1/2) `[Reconstructed from Candidate Report]`

---

## Problem Statement

There are `N` stepping stones arranged across ponds. Each stone `i` ($0 \le i < N$) has a height `height[i]` and a color `color[i]` (plus an optional landing cost `cost[i]`).

Starting on the **highest stone** (index `0`, or stone with max height), the frog wants to reach the **lowest stone** (bottom stone) by making jumps strictly **downward** in height:
- From stone `u` to stone `v`, it is valid only if `height[v] < height[u]` **and** `color[v] != color[u]` (cannot land on two consecutive stones of the same color).

Return the **minimum number of jumps** (or minimum total cost) required to reach the bottom stone, or `-1` if unreachable.

---

## Examples

### Example 1 (Minimum Jumps Mode)
- **Input:** `height = [10, 8, 6, 4, 2]`, `color = [1, 1, 2, 1, 2]`
- **Output:** `2`
- **Explanation:**
  - Start at stone 0 `(h=10, c=1)`.
  - Cannot jump directly to stone 1 `(c=1)`. Jump to stone 2 `(h=6, c=2)` (1 jump).
  - Jump to stone 3 `(h=4, c=1)` -> stone 4 `(h=2, c=2)` (2 jumps)? Wait: from stone 0 `(c=1)`, you can jump directly to stone 4 `(h=2, c=2)` in **1 jump**! Wait: if jump distance is unlimited (DAG on height), `0 (c=1) -> 4 (c=2)` takes `1` jump!
  - Let's also check `color = [1, 2, 2, 2, 1]` where start and bottom share color `1`: `0 (c=1) -> 1 (c=2) -> 4 (c=1)` takes `2` jumps!

---

## Constraints

- $2 \le N \le 10^5$
- $1 \le \text{height}[i], \text{color}[i] \le 10^9$

---

## Optimal Approach (`O(N log N)` Time, `O(N)` Space)

Because transitions move **strictly downward in height**, the state graph is a **Directed Acyclic Graph (DAG)**!
To avoid $O(N^2)$ pair checks while respecting `color[v] != color[u]`:
1. Group and sort all stones **descending by height**.
2. Process one distinct height level at a time, maintaining only the **Best (`best1`)** and **Second-Best (`best2`)** reachable states from strictly higher levels such that **`best1.color != best2.color`**!
3. For every stone `v` at the current height level:
   - Look up `best1`: if `best1.color != color[v]`, candidate is `best1.val + stepCost(v)`.
   - Otherwise, use `best2`: `best2.val + stepCost(v)`.
4. After computing `dp[v]` for the entire current height level, update `(best1, best2)` before moving down to the next height level.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Height-Sorted Top-2 Distinct Color DP** | $O(N \log N)$ | $O(N)$ |
| **Naive DAG Edge Scan** | $O(N^2)$ | $O(N)$ |
