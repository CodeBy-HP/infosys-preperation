# P35. Three Non-Overlapping Length-L Blocks (Left Minus Middle Plus Right)

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` ($N \ge 3L$) and an integer block length `L`, choose **three non-overlapping contiguous subarrays** each of exact length `L` — Left (`LB`), Middle (`MB`), and Right (`RB`) — strictly in left-to-right order (arbitrary gaps are allowed between them).

Maximize the score:

$$\text{sum}(LB) - \text{sum}(MB) + \text{sum}(RB)$$

---

## Examples

### Example 1
- **Input:** `A = [5, 1, -4, 2, 6]`, `L = 1`
- **Output:** `15`
- **Explanation:** Pick `LB = [5]`, `MB = [-4]`, `RB = [6]`. Score = `5 - (-4) + 6 = 15`.

### Example 2
- **Input:** `A = [2, 3, -1, -2, 4, 5]`, `L = 2`
- **Output:** `17`
- **Explanation:** Length-`2` window sums are `[5, 2, -3, 2, 9]`. Pick `LB = [2, 3]` (`5`), `MB = [-1, -2]` (`-3`), `RB = [4, 5]` (`9`) $\implies 5 - (-3) + 9 = 17$.

---

## Constraints

- $3 \le N \le 10^5$
- $1 \le L \le N / 3$
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N)` Time & Space)

1. Compute every length-`L` window sum `W[i] = sum(A[i..i+L-1])` for `0 <= i <= N - L` using a sliding window.
2. Build prefix maximums `prefMax[i] = max(W[0..i])` and suffix maximums `suffMax[i] = max(W[i..N-L])`.
3. Sweep every valid starting index `m` of the middle block (`L <= m <= N - 2L`):
   - Left block can start anywhere in `[0..m - L]`, best sum is `prefMax[m - L]`.
   - Right block can start anywhere in `[m + L..N - L]`, best sum is `suffMax[m + L]`.
   - Maximize `prefMax[m - L] - W[m] + suffMax[m + L]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sliding Window + Prefix/Suffix Max** | $O(N)$ | $O(N)$ |
