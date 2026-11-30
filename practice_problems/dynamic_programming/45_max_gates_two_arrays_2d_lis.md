# P45. Maximum Gates Taken Across Two Arrays (2D LIS)

**Source:** Sheet 4 — January 19, 2026 On-Campus Assessment (SP L3 Candidate) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `N` gates where gate `i` is specified by two attributes `(a[i], b[i])`.

Determine the **maximum number of gates** that can be activated such that across the chosen sequence $(i_1, i_2, \dots, i_k)$, both attributes strictly increase:

$$a[i_1] < a[i_2] < \dots < a[i_k] \quad \text{and} \quad b[i_1] < b[i_2] < \dots < b[i_k]$$

This appears in two standard Infosys variants:
1. **Unordered Subset (Russian Doll Envelopes):** Gates may be entered in any chosen permutation (`O(N log N)` via sorting `(a asc, b desc)` + 1D Patience LIS on `b`).
2. **Ordered Subsequence (`i_1 < i_2 < ... < i_k`):** Gates must respect original index order (`O(N^2)` or `O(N log^2 N)` via 2D Fenwick / CDQ).

---

## Examples

### Example 1 (Unordered Subset / Russian Doll)
- **Input:** `a = [5, 6, 6, 2]`, `b = [4, 4, 7, 3]`
- **Output:** `3`
- **Explanation:** Select `(2, 3) -> (5, 4) -> (6, 7)` (`3` gates).

### Example 2 (Ordered Subsequence `i_1 < i_2 < ...`)
- **Input:** `a = [5, 6, 6, 2]`, `b = [4, 4, 7, 3]`
- **Output:** `2`
- **Explanation:** Respecting input indices, `(2, 3)` at index `3` cannot come before `(5, 4)`, so best strictly increasing subsequence is `(5, 4)` at `0` followed by `(6, 7)` at `2` (`2` gates).

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le a[i], b[i] \le 10^9$

---

## Optimal Approach

1. **Subset Variant (`O(N log N)`):**
   - Sort pairs `(a[i], b[i])` ascending by `a[i]` and **descending** by `b[i]` on ties (preventing two gates with identical `a` from extending each other).
   - Compute 1D Longest Increasing Subsequence (LIS) on `b` using `lower_bound` patience sorting.
2. **Subsequence Variant (`O(N^2)` / `O(N log^2 N)`):**
   - Preserve input order and compute `dp[i] = 1 + max_{j < i, a[j] < a[i], b[j] < b[i]} dp[j]` (compressible via Fenwick/CDQ for $N \le 10^5$).

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Subset (Russian Doll LIS)** | $O(N \log N)$ | $O(N)$ |
| **Subsequence (Direct / CDQ 2D LIS)** | $O(N^2)$ / $O(N \log^2 N)$ | $O(N)$ |
