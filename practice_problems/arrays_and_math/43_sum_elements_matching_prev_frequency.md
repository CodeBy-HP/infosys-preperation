# P43. Sum of Elements Matching Previous Frequency

**Source:** Sheet 4 — February 8, 2026 Offline In-Person Assessment (Delhi Off-Campus Drive) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of length `N`, compute the global frequency `freq[x]` of each value `x` across the entire array.

Return the **sum of all elements `A[i]`** (`1 <= i < N`) whose global frequency equals the global frequency of the preceding element `A[i - 1]`:

$$\sum_{1 \le i < N,\; \text{freq}[A[i]] = \text{freq}[A[i - 1]]} A[i]$$

*(Companion Q3 in this Delhi drive: Minimum Cost Array Partitioning via Partition DP.)*

---

## Examples

### Example 1
- **Input:** `A = [1, 2, 1, 3, 2]`
- **Output:** `2`
- **Explanation:** Global frequencies are `freq[1] = 2`, `freq[2] = 2`, `freq[3] = 1`.
  - `i = 1`: `freq[2] == freq[1]` (`2 == 2`) $\implies +2$.
  - `i = 2`: `freq[1] == freq[2]` (`2 == 2`) $\implies +1$.
  - `i = 3`: `freq[3] != freq[1]` (`1 != 2`).
  - `i = 4`: `freq[2] != freq[3]` (`2 != 1`).
  Total = `2 + 1 = 3`!

### Example 2
- **Input:** `A = [5, 5, 5]`
- **Output:** `10`
- **Explanation:** `i = 1` (`+5`) and `i = 2` (`+5`) match `freq[5] = 3`. Sum = `10`.

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N)` Time & Space)

1. **Pass 1:** Populate a hash map `freq[x]` counting occurrences of every element in `A`.
2. **Pass 2:** Loop `i = 1..N-1`; whenever `freq[A[i]] == freq[A[i - 1]]`, add `A[i]` to the 64-bit accumulator.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Two-Pass Hash Map** | $O(N)$ | $O(N)$ |
