# P31. Sum of Subarray Ranges (LeetCode 2104 — DSU Narrative)

**Source:** Sheet 3 — September 5, 2026 Offline In-Person Assessment `[Candidate-Verified Full]`

---

## Problem Statement

*(Exam disguise: The problem statement framed nodes/ranks via a DSU relative-level story, whose sample outputs reduce identically to Sum of Subarray Ranges.)*

Given an integer array `A` of length `N`, the **range** of a contiguous subarray `A[l..r]` is `max(A[l..r]) - min(A[l..r])`.

Return the sum of ranges across **all** contiguous subarrays `0 <= l <= r < N`:

$$\sum_{0 \le l \le r < N} (\max(A[l..r]) - \min(A[l..r]))$$

---

## Examples

### Example 1
- **Input:** `A = [1, 2, 3]`
- **Output:** `4`
- **Explanation:** Subarrays with non-zero range: `[1,2]` (`1`), `[2,3]` (`1`), `[1,2,3]` (`2`). Total = `4`.

### Example 2
- **Input:** `A = [4, -2, -3, 4, 1]`
- **Output:** `59`

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N)` Monotonic Stack)

Rewrite the total as:

$$\sum_{l \le r} \max(A[l..r]) - \sum_{l \le r} \min(A[l..r])$$

For each element `A[i]`:
1. Using a monotonic decreasing stack, find `prevGreater[i]` (nearest index `< i` with `A[p] > A[i]`) and `nextGreater[i]` (nearest index `> i` with `A[q] >= A[i]`) to count subarrays where `A[i]` is the canonical maximum without double-counting equal values: `(i - prevGreater[i]) * (nextGreater[i] - i)`.
2. Symmetrically, using a monotonic increasing stack, find `prevSmaller[i]` (`<`) and `nextSmaller[i]` (`<=`) for subarrays where `A[i]` is the canonical minimum.
3. Accumulate `A[i] * (maxCount - minCount)` using 64-bit arithmetic.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **4-Pass / 2-Pass Monotonic Stack** | $O(N)$ | $O(N)$ |
