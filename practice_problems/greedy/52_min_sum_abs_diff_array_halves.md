# P52. Minimum Sum of Pairwise Absolute Differences Across Array Halves

**Source:** Sheet 5 — August 1, 2026 Virtual Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of even length `N = 2M`, partition the elements into `M` disjoint pairs `(a_k, b_k)` such that each pair contains **exact one element from the first half** `A[0..M-1]` and **exact one element from the second half** `A[M..2M-1]`.

The cost of pair `(a_k, b_k)` is `|a_k - b_k|`. Return the **minimum possible total cost** across all `M` pairs.

---

## Examples

### Example 1
- **Input:** `A = [4, 1, 2, 3]`
- **Output:** `2`
- **Explanation:** First half `[4, 1]` sorts to `[1, 4]`; second half `[2, 3]` sorts to `[2, 3]`. Matching `|1 - 2| + |4 - 3| = 1 + 1 = 2`.

### Example 2
- **Input:** `A = [10, 20, 5, 15]`
- **Output:** `10`
- **Explanation:** `[10, 20]` paired with `[5, 15]` $\implies |10 - 5| + |20 - 15| = 5 + 5 = 10`.

---

## Constraints

- $2 \le N \le 2 \cdot 10^5$, `N` is even
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N log N)` Time, `O(N)` Space)

By the rearrangement inequality / sorting matching argument, any crossing pair `(a_1 < a_2)` matched with `(b_2 < b_1)` never achieves a smaller sum of absolute differences than matching in non-decreasing order:

1. Sort `H1 = A[0..N/2 - 1]` ascending.
2. Sort `H2 = A[N/2..N - 1]` ascending.
3. Sum `|H1[i] - H2[i]|` for `0 <= i < N / 2`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sort Both Halves Independently** | $O(N \log N)$ | $O(N)$ |
