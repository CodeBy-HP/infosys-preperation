# P36. Alternating-Type Non-Overlapping Ticket Bookings

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Candidate-Verified Full]`

---

## Problem Statement

You are given `N` show ticket bookings, where booking `i` has time interval `[start[i], end[i]]` and binary category `type[i]` in `{0, 1}`.

Two bookings `p` and `i` do not overlap if `end[p] <= start[i]` (when ordered chronologically). Select the **maximum number of non-overlapping bookings** such that consecutive selected bookings **strictly alternate types** (`0 -> 1 -> 0 -> ...` or `1 -> 0 -> 1 -> ...`).

*(Note: If the prompt asks for minimum removals to achieve an alternating non-overlapping schedule, return `N - maxKept`.)*

---

## Examples

### Example 1
- **Input:** `bookings = [[1, 3, 0], [2, 4, 1], [3, 5, 1], [5, 7, 0]]`
- **Output:** `3`
- **Explanation:** Pick `[1, 3, 0] -> [3, 5, 1] -> [5, 7, 0]` (`3` bookings). Notice `[2, 4, 1]` overlaps `[1, 3, 0]` and shares type `1` with `[3, 5, 1]`.

### Example 2
- **Input:** `bookings = [[1, 2, 0], [2, 3, 0], [3, 4, 0]]`
- **Output:** `1`
- **Explanation:** All bookings share type `0`, so at most one booking can be kept without two consecutive `0`s.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le \text{start}[i] < \text{end}[i] \le 10^9$
- $\text{type}[i] \in \{0, 1\}$

---

## Optimal Approach (`O(N log N)` Time, `O(N)` Space)

1. Sort all bookings ascending by `end[i]` (breaking ties by `start[i]`).
2. Maintain 1-indexed DP table `dp[k][t]` = maximum alternating non-overlapping bookings among the first `k` sorted intervals whose last selected booking has type `t` (`0` or `1`).
3. For the `i`-th booking (`0`-indexed, corresponding to `k = i + 1`):
   - Copy previous bests: `dp[i + 1][0] = dp[i][0]`, `dp[i + 1][1] = dp[i][1]`.
   - Binary search (`upper_bound`) on sorted end times `ends[0..i-1]` for the count `p` of intervals ending `<= start[i]`.
   - Transition with alternating type `opp = 1 - type[i]`:

     $$\text{dp}[i + 1][\text{type}[i]] = \max(\text{dp}[i + 1][\text{type}[i]],\; 1 + \text{dp}[p][\text{opp}])$$

4. Answer is `max(dp[N][0], dp[N][1])`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **End-Time Sort + Binary Search DP** | $O(N \log N)$ | $O(N)$ |
