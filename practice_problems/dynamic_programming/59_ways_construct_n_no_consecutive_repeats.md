# P59. Ways to Construct N from {1, 3, 4} Without Consecutive Repeats

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Morning Batch) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer `N >= 0`, count the number of ordered sequences formed using elements from `{1, 3, 4}` (unlimited use) whose sum equals `N`, such that **no two adjacent elements in the sequence are equal**, modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `N = 5`
- **Output:** `3`
- **Explanation:** Valid ordered sums of `5` with no consecutive identical terms:
  - `[1, 4]`
  - `[4, 1]`
  - `[1, 3, 1]`
  (`3` ways; notice `[1, 1, 3]` and `[3, 1, 1]` are invalid because `1, 1` repeats!)

### Example 2
- **Input:** `N = 4`
- **Output:** `3`
- **Explanation:** `[4]`, `[1, 3]`, `[3, 1]`.

---

## Constraints

- $1 \le N \le 10^9$

---

## Optimal Approach (`O(log N)` 12×12 Matrix Exponentiation / `O(N)` DP)

Maintain states `dp[s][0/1/2]` = ways to sum to `s` ending in `{1, 3, 4}` respectively:
- `dp[s][0] = dp[s - 1][1] + dp[s - 1][2]` (+ `1` when `s == 1`)
- `dp[s][1] = dp[s - 3][0] + dp[s - 3][2]` (+ `1` when `s == 3`)
- `dp[s][2] = dp[s - 4][0] + dp[s - 4][1]` (+ `1` when `s == 4`)

Because the lookback depth is at most `4` (`s - 1, s - 3, s - 4`) across `3` trailing-choice types, packing `(dp[s], dp[s - 1], dp[s - 2], dp[s - 3])` into a `12`-dimensional vector turns step transitions into a constant **`12 x 12` matrix** raised to power `N - 4` in $O(12^3 \log N)$ time — handling even $N = 10^{18}$ instantaneously!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **12×12 Matrix Exponentiation** | $O(\log N)$ | $O(1)$ |
| **Bottom-Up Linear DP** | $O(N)$ | $O(N)$ (or $O(1)$ ring buffer) |
