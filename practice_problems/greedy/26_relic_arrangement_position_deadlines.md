# P26. Relic Arrangement Under Position Deadlines

**Source:** Sheet 2 — October 11, 2026 Offline In-Person Assessment (Kolkata) `[Candidate-Verified Full]`

---

## Problem Statement

Given `N` relics where relic `i` has display value `value[i]` and maximum allowed position `c[i]` (`1`-indexed slots `1, 2, ...`).

You want to select a subset of relics and place each chosen relic into a distinct slot `pos` (`1 <= pos <= c[i]`). Return the **maximum total value** of placed relics.

---

## Examples

### Example 1
- **Input:** `value = [20, 15, 10, 5, 1]`, `c = [2, 2, 1, 3, 3]`
- **Output:** `40`
- **Explanation:** Place relic `0` (`20`) at slot `1`, relic `1` (`15`) at slot `2`, and relic `3` (`5`) at slot `3`. Total = `20 + 15 + 5 = 40`.

### Example 2
- **Input:** `value = [100, 19, 27, 25, 15]`, `c = [2, 1, 2, 1, 3]`
- **Output:** `142`
- **Explanation:** Select `{100, 27, 15}` at slots `2, 1, 3` $\implies 100 + 27 + 15 = 142$.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le \text{value}[i] \le 10^9$
- $1 \le c[i] \le N$ (if $c[i] > N$, capping at $N$ is safe)

---

## Optimal Approach (`O(N log N)` Time, `O(N)` Space)

This is the classic **Job Sequencing with Deadlines** optimization problem, solvable cleanly with a **Min-Heap**:

1. Pair `(c[i], value[i])` (ignoring negative values if any) and sort ascending by deadline `c[i]`.
2. Iterate through pairs while maintaining a min-heap of selected `value`s:
   - Push `value[i]` onto the min-heap and add to `totalValue`.
   - If `minHeap.size() > c[i]`, pop the smallest value from `minHeap` and subtract it from `totalValue`.
3. Every item remaining in the min-heap can be validly scheduled into slots `1..heap.size()` in deadline order without violating any `c[i]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sort by Deadline + Min-Heap** | $O(N \log N)$ | $O(N)$ |
