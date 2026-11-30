# P54. Minimum Cost K-Partition with Range Plus Endpoint Difference

**Source:** Sheet 5 — August 1, 2026 Virtual Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` and an integer `K` ($1 \le K \le N$), partition `A` into **exact `K` non-empty contiguous subarrays**.

The cost of a contiguous segment `A[l..r]` is defined as:

$$\text{cost}(l, r) = \Big(\max(A[l..r]) - \min(A[l..r])\Big) + |A[l] - A[r]|$$

Find the **minimum possible total cost** summed over all `K` segments.

---

## Examples

### Example 1
- **Input:** `A = [1, 5, 2, 8]`, `K = 2`
- **Output:** `8`
- **Explanation:** Split `[1, 5]` and `[2, 8]`:
  - `cost([1, 5]) = (5 - 1) + |1 - 5| = 4 + 4 = 8`.
  - `cost([2, 8]) = (8 - 2) + |2 - 8| = 6 + 6 = 12`, total `20`.
  - Better split `[1]` (`0 + 0 = 0`) + `[5, 2, 8]` (`(8 - 2) + |5 - 8| = 6 + 3 = 9`) $\implies 0 + 9 = 9$.
  - Check split `[1, 5, 2]` + `[8]`: `((5 - 1) + |1 - 2|) + (0 + 0) = (4 + 1) + 0 = 5`! Minimum cost is **`5`**.

### Example 2
- **Input:** `A = [3, 3, 3]`, `K = 2`
- **Output:** `0`
- **Explanation:** All segments cost `0`.

---

## Constraints

- $1 \le K \le N \le 400$
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N^2 * K)` Partition DP)

1. Precompute `segCost[l][r]` for all `0 <= l <= r < N` in `O(N^2)` by fixing `l` and scanning `r` while maintaining running `curMin` and `curMax`.
2. Run 1-indexed Partition DP `dp[k][i]` = minimum cost partitioning the first `i` elements (`A[0..i-1]`) into `k` contiguous segments:

   $$\text{dp}[k][i] = \min_{k - 1 \le j < i} \Big(\text{dp}[k - 1][j] + \text{segCost}[j][i - 1]\Big)$$

3. Return `dp[K][N]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Precomputed Segment Cost + Partition DP** | $O(N^2 \cdot K)$ | $O(N^2)$ |
