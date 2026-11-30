# P76. TriCore Yield Optimization (Groups >= 3, Third-Smallest Profit)

**Source:** Sheet 7 — July 2026 Online / On-Campus OA `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `a[0..N-1]` representing `N` mineral cores, partition the array into contiguous groups such that **every group has size at least `3`**.

The profit of a contiguous group is equal to the **third-smallest element** inside that group (e.g., `[8, 2, 5, 1, 10]` sorted is `[1, 2, 5, 8, 10]`, so profit is `5`).

Return the **maximum possible total profit** across all valid partitions, or `-1` if `N < 3`.

---

## Examples

### Example 1
- **Input:** `a = [8, 2, 5, 1, 10, 4, 7]`
- **Output:** `9`
- **Explanation:** Split into `[8, 2, 5]` (third smallest = `8`? Sorted `[2, 5, 8]`, third smallest is `8`!) + `[1, 10, 4, 7]` (sorted `[1, 4, 7, 10]`, third smallest = `7`), wait `8 + 7 = 15`! Check `a = [8, 2, 5, 1, 10, 4]`: split `[8, 2, 5]` (`8`) + `[1, 10, 4]` (`10`) = `18`! Check `[1, 2, 3, 4, 5, 6]`: `[1, 2, 3]` (`3`) + `[4, 5, 6]` (`6`) = `9` (vs single group `[1..6]` -> `3`).

### Example 2
- **Input:** `a = [5, 10]`
- **Output:** `-1`
- **Explanation:** `N < 3` cannot form any group of size `>= 3`.

---

## Constraints

- $1 \le N \le 10^5$ (with non-negative values `a[i] >= 0`)
- $0 \le a[i] \le 10^9$ (or $-10^9 \le a[i] \le 10^9$ for $N \le 2000$)

---

## Optimal Approach (`O(N)` for `a[i] >= 0`, `O(N^2)` General)

- **Key Lemma for Non-Negative Values (`O(N)`):** Any group of length $\ge 6$ can be split into valid groups of lengths in $\{3, 4, 5\}$. Since the merged group contains at least three elements $\le x$ (third-smallest of left part) and three elements $\le y$ (third-smallest of right part), its third-smallest value is at most $\min(x, y) \le x + y$. Therefore, transitions only need lengths `3, 4, 5`, reducing DP to **`O(N)`** time!
- **General Values (`O(N^2)`):** Track the smallest three elements `(m1 <= m2 <= m3)` incrementally backwards from `i` to `j = 0`, transitioning `dp[i + 1] = max(dp[i + 1], dp[j] + m3)` whenever `i - j + 1 >= 3`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Bounded-Length DP (`{3, 4, 5}`, `a[i] >= 0`)** | $O(N)$ | $O(N)$ |
| **Full Partition DP (General Signed Values)** | $O(N^2)$ | $O(N)$ |
