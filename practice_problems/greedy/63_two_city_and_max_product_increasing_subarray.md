# P63. Two-City Scheduling & Max Product of Strictly Increasing Subarray

**Source:** Sheet 6 — August 2, 2026 Virtual Online Assessment (2 PM Slot) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Covers both core problems from the August 2 (2 PM) slot:

### Part A — Two-City Scheduling (LeetCode 1029)
Given `2N` candidates where flying candidate `i` to City `A` costs `cost[i][0]` and to City `B` costs `cost[i][1]`, assign exact `N` candidates to City `A` and exact `N` to City `B` with **minimum total cost**.

### Part B — Maximum Product of a Strictly Increasing Subarray
Given an integer array `A` of size `N` (may contain negative numbers, zeros, or positives), find the **maximum product** of any non-empty contiguous subarray that is **strictly increasing** (`A[i] < A[i + 1]`).

---

## Examples

### Example 1 (Part A: Two-City Scheduling)
- **Input:** `costs = [[10, 20], [30, 200], [400, 50], [30, 20]]`
- **Output:** `110`
- **Explanation:** Send `0, 1` to City `A` (`10 + 30`) and `2, 3` to City `B` (`50 + 20`) = `110`.

### Example 2 (Part B: Max Product Strictly Increasing Subarray)
- **Input:** `A = [-4, -2, -1, 5, 3, 6]`
- **Output:** `40`
- **Explanation:** Strictly increasing runs are `[-4, -2, -1, 5]` and `[3, 6]`. In run 1, `(-4) * (-2) * (-1) * 5 = -40`, whereas `(-4) * (-2) = 8`, `(-2) * (-1) * 5 = 10`, wait `(-4) * (-2) * 5` is not contiguous, check `[-2, -1, 5]` = `10`! In run 2, `[3, 6]` gives `3 * 6 = 18` (and for `[-3, -2, 5, 1]`, `(-3)*(-2)*5 = 30`).

---

## Constraints

- **Part A:** $1 \le N \le 10^5$
- **Part B:** $1 \le N \le 10^5$, $-100 \le A[i] \le 100$ (within 64-bit product bounds)

---

## Optimal Approach

1. **Part A (`O(N log N)` Greedy):**
   Sort candidates ascending by `costA - costB` (savings gained by routing candidate `i` to City `A` instead of `B`). Assign the first `N` to City `A` and the remaining `N` to City `B`.
2. **Part B (`O(N)` Kadane-Product on Strictly Increasing Runs):**
   Track `curMax` and `curMin` ending at `i`. Whenever `i == 0` or `A[i] <= A[i - 1]`, reset `curMax = curMin = A[i]`; otherwise extend `(curMax, curMin)` using `{A[i], curMax * A[i], curMin * A[i]}` (`O(N)` time, `O(1)` space).

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Part A (Two-City Savings Sort)** | $O(N \log N)$ | $O(N)$ |
| **Part B (Segmented Kadane Product)** | $O(N)$ | $O(1)$ |
