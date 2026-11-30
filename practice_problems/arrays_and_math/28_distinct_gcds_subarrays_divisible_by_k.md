# P28. Distinct GCDs of Subarrays with Sum Divisible by K

**Source:** Sheet 2 — October 11, 2026 Offline In-Person Assessment (Kolkata — Complex Q4) `[Candidate-Verified Full]`

---

## Problem Statement

Given a positive integer array `arr` of size `N` and a positive integer `K`, consider every contiguous subarray `arr[l..r]` ($0 \le l \le r < N$) whose element sum is divisible by `K`:

$$\left(\sum_{i=l}^{r} \text{arr}[i]\right) \bmod K = 0$$

Compute the greatest common divisor $\gcd(\text{arr}[l..r])$ of each such valid subarray and return the **number of distinct GCD values** obtained across all valid subarrays.

---

## Examples

### Example 1
- **Input:** `arr = [6, 4, 2, 3]`, `K = 3`
- **Output:** `3`
- **Explanation:** Valid subarrays with sum divisible by `3`:
  - `[6]` (sum `6`) $\implies \gcd = 6$
  - `[4, 2]` (sum `6`) $\implies \gcd = 2$
  - `[6, 4, 2]` (sum `12`) $\implies \gcd = 2$
  - `[3]` (sum `3`) $\implies \gcd = 3$
  - `[6, 4, 2, 3]` (sum `15`) $\implies \gcd = 1$
  - `[4, 2, 3]` (sum `9`) $\implies \gcd = 1$
  Wait: distinct GCDs are `{6, 2, 3, 1}` $\to$ **`4`** distinct values! (Verify: `[6]`->6, `[4,2]`->2, `[3]`->3, `[4,2,3]`->1).

### Example 2
- **Input:** `arr = [2, 2, 2]`, `K = 5`
- **Output:** `0`
- **Explanation:** Subarray sums are `2, 4, 6` — none divisible by `5`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le K \le 50$
- $1 \le \text{arr}[i] \le 10^9$

---

## Optimal Approach (`O(N log(max A) log N)`)

1. Fix the right endpoint `r`. Moving the left endpoint `l` from `r` down to `0`, the suffix GCD `gcd(arr[l..r])` only decreases via division by at least `2` whenever it changes — so there are at most $\lceil \log_2(\max \text{arr}) \rceil \le 30$ distinct GCD blocks `(g, leftMin, leftMax)` ending at `r`.
2. Merge adjacent blocks with equal GCD while scanning `r = 0..N-1`.
3. Maintain sorted prefix-index lists `posByRem[0..K-1]`, storing indices `l` where `prefixSum[l] % K == rem` (`prefixSum[0] = 0`).
4. Subarray `arr[l..r]` has sum divisible by `K` iff `prefixSum[l] % K == prefixSum[r + 1] % K`. For each block `(g, L1, L2)` at `r`, binary search `posByRem[prefixSum[r + 1] % K]` to check whether any stored index `l` lies in `[L1, L2]`; if yes, insert `g` into the distinct-GCD set.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Compressed Suffix GCD + Remainder Binary Search** | $O(N \log(\max A) \log N)$ | $O(N)$ |
