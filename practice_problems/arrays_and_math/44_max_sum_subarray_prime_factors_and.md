# P44. Max-Sum Subarray with Exact Prime-Factor Count M and Bitwise AND <= X

**Source:** Sheet 4 — January 19, 2026 On-Campus Assessment (SP L3 Candidate) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given a positive integer array `A` of size `N` (`1 <= A[i] <= 10^6`), an integer `M`, and an integer `X`.

Consider every contiguous subarray `A[l..r]` satisfying both conditions:
1. The product $\prod_{i=l}^{r} A[i]$ has **exact `M` prime factors** (with multiplicity, i.e., $\sum_{i=l}^{r} \Omega(A[i]) = M$; swapping to distinct prime factors uses a single prime-presence counter).
2. The bitwise AND across the subarray satisfies:

$$(A[l] \,\&\, A[l+1] \,\&\, \dots \,\&\, A[r]) \le X$$

Return the **maximum sum** $\sum_{i=l}^{r} A[i]$ over all valid subarrays, or `-1` if no valid subarray exists.

---

## Examples

### Example 1
- **Input:** `A = [6, 3, 2, 5]`, `M = 3`, `X = 2`
- **Output:** `11`
- **Explanation:** Prime factor counts with multiplicity `Omega(A[i])` are `[2 (6=2*3), 1 (3), 1 (2), 1 (5)]`.
  - `[6, 3]` has `2 + 1 = 3 == M`, `6 & 3 = 2 <= 2`, sum = `9`.
  - `[3, 2, 5]` has `1 + 1 + 1 = 3 == M`, `3 & 2 & 5 = 0 <= 2`, sum = **`10`**!
  - Compare with `A = [6, 5, 1]`, `M = 3`, `X = 4`: `[6, 5, 1]` has `Omega = 2+1+0 = 3`, `6 & 5 & 1 = 0 <= 4`, sum = `12`.

### Example 2
- **Input:** `A = [7, 7]`, `M = 2`, `X = 6`
- **Output:** `-1`
- **Explanation:** Only `[7, 7]` has `Omega = 2`, but `7 & 7 = 7 > 6`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le A[i] \le 10^6$
- $0 \le M \le 10^6$, $0 \le X \le 10^9$

---

## Optimal Approach (`O(N log(max A))`)

1. Precompute prime factor counts $\Omega(v)$ using a **Smallest Prime Factor (SPF)** sieve up to `max(A)`.
2. For each fixed right endpoint `r`:
   - `Omega(A[l..r])` increases monotonically as `l` moves left, so indices `l` where `Omega == M` form a contiguous interval **`[lMin, lMax]`**:
     - `lMin`: smallest `l` with `Omega(l..r) <= M`.
     - `lMax`: largest `l` with `Omega(l..r) >= M`.
   - Maintain a third pointer `lAnd` for the bitwise AND condition (`zeroCount[bit]` over `[lAnd..r]`). As `l` moves left, bitwise AND monotonically **decreases**, so `AND(l..r) <= X` holds for all `l <= lAnd` (`-1` if `A[r]` already fails even a 1-element AND? No, shrinking `l` *increases* AND so `AND(l..r) <= X` requires a **wider** suffix, i.e., `l <= lAnd`!).
   - Valid `l` values lie in `[lMin, min(lMax, lAnd)]`. Since `A[i] >= 1`, the prefix sum `pref[l]` is smallest at `l = lMin`, which immediately maximizes `pref[r + 1] - pref[l]`!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **SPF Sieve + 3-Pointer Bitwise Window** | $O(V \log \log V + 30 \cdot N)$ | $O(V + N)$ |
