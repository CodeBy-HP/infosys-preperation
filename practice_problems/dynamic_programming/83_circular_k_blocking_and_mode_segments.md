# P83. Circular Array K-Elements with D-Blocking & Prime-Factor Mode K-Segments

**Source:** Sheet 7 — Late 2025 On-Campus OA (Slot 1) `[Candidate-Verified Full]`

---

## Problem Statement

This entry covers the Medium and Hard problems from Slot 1:

### Part A — Circular Array K-Elements with D-Blocking
Given a circular array `A` of size `N` and integers `K`, `D`: choose **exact `K` elements** such that selecting index `i` blocks the next `D` indices cyclically (i.e., the minimum circular distance between any two chosen indices is at least `D + 1`). Return the **maximum possible sum**, or `-1` if selecting `K` elements is impossible.

### Part B — Prime-Factor Count Mode K-Segments
Given integer array `A` (`1 <= A[i] <= 10^6`) and integer `K`: replace each element `A[i]` with $\Omega(A[i])$ (its prime factor count with multiplicity). Partition or choose **at most `K` non-overlapping contiguous segments** maximizing the sum of segment scores, where each segment's score is the **maximum frequency (mode count)** of any value inside that segment.

---

## Examples

### Example 1 (Part A: Circular D-Blocking)
- **Input:** `A = [5, 1, 8, 2, 10, 3]`, `K = 2`, `D = 1`
- **Output:** `18`
- **Explanation:** Choose `{8, 10}` at indices `2` and `4` (cyclic distance `min(2, 4) = 2 >= D + 1`).

### Example 2 (Part B: Mode Frequency Segments)
- **Input:** `A = [4, 9, 2, 6, 4]`, `K = 2`
- **Output:** `4`
- **Explanation:** Prime factor counts `Omega(A) = [2 (4=2*2), 2 (9=3*3), 1 (2), 2 (6=2*3), 2 (4=2*2)]`. Split into `[2, 2, 1, 2, 2]` (`1` segment already has mode frequency `4`!).

---

## Optimal Approach

1. **Part A (Circular D-Blocking — `O(D * N * K)` DP):**
   Case-split completely over circular subsets:
   - Either at least one index `s` in `{0..D}` is the *earliest* chosen index (blocking indices `[s + 1 .. s + D]` and wrap-around `[N + s - D .. N - 1]`), solved via linear `dp[pos][k]` on `[s + D + 1 .. N + s - D - 1]`, **or**
   - Zero indices in `{0..D}` are chosen, solved via unconstrained linear `dp[pos][k]` over `[D + 1 .. N - 1]`.
2. **Part B (Mode K-Segments — `O(N^2 * K)`):**
   Compute $\Omega(x) \le 20$ via SPF sieve, precompute `segScore[l][r]` in $O(N^2)$ by maintaining frequency table and running `maxFreq` as `r` expands, then run Partition DP `dp[k][i]`.

---

## Complexity Analysis

| Part | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Part A (Circular Branching DP)** | $O(D \cdot N \cdot K)$ | $O(N \cdot K)$ |
| **Part B (SPF + Precompute Mode + Partition DP)** | $O(N^2 \cdot K + V \log \log V)$ | $O(N^2)$ |
