# P71. Longest Alternating-Sign Subarray from Two Arrays A and B

**Source:** Sheet 6 — July 2026 On-Campus OA `[Candidate-Verified Full]`

---

## Problem Statement

Given two non-zero integer arrays `A` and `B` of equal length `N`, form array `C[0..N-1]` by independently choosing either `C[i] = A[i]` or `C[i] = B[i]` at each index `i`.

Return the **maximum possible length of a contiguous subarray** of `C` whose consecutive elements **strictly alternate in sign** (`positive, negative, positive, ...` or `negative, positive, negative, ...`).

---

## Examples

### Example 1
- **Input:** `A = [1, 2, -3, 4]`, `B = [-5, -1, 2, -6]`
- **Output:** `4`
- **Explanation:** Pick `C = [1, -1, 2, -6]` (signs `+ - + -`), length `4`.

### Example 2
- **Input:** `A = [1, 2, 3]`, `B = [4, 5, 6]`
- **Output:** `1`
- **Explanation:** Both arrays are strictly positive, so no alternating pair exists.

---

## Constraints

- $1 \le N \le 10^5$
- $A[i], B[i] \ne 0$ (if `0` ever appears, it cannot be part of a strictly positive/negative alternating run and resets both counters)

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Maintain two counters ending at the previous position `i - 1`:
- `posLen`: longest alternating-sign contiguous subarray ending with a positive number (`> 0`).
- `negLen`: longest alternating-sign contiguous subarray ending with a negative number (`< 0`).

At index `i`:
- `nextPos = (A[i] > 0 || B[i] > 0) ? (negLen + 1) : 0`
- `nextNeg = (A[i] < 0 || B[i] < 0) ? (posLen + 1) : 0`
- Update `ans = max({ans, nextPos, nextNeg})`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sign-Parity Linear DP** | $O(N)$ | $O(1)$ |
