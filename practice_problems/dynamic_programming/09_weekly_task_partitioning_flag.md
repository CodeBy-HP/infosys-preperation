# P9. Weekly Task Partitioning with End-of-Week Flag

**Source:** Sheet 1 — November 22, 2026 Offline Assessment `[Candidate-Verified Full]`

---

## Problem Statement

You are given a maximum weekly hour limit `H` and a sequence of `N` ordered tasks where `tasks[i] = [hours_i, flag_i]` with `flag_i` $\in \{0, 1\}$.

You must partition the tasks **sequentially** into contiguous weeks such that:
1. The sum of task hours in each week does not exceed `H`.
2. The **last task of every week** must have **`flag == 0`**.

Solve both reported variants:
- **Variant A (Minimize Weeks Required):** Return the minimum number of weeks needed, or `-1` if impossible.
- **Variant B (Count Valid Partitions):** Return the total number of valid weekly partitions modulo $10^9 + 7$, or `0` if impossible.

---

## Examples

### Example 1
- **Input:** `tasks = [[3, 1], [4, 0], [5, 0]]`, `H = 8`
- **Output:** Min Weeks = `2`, Count Ways = `1`
- **Explanation:**
  - Task 0 has `flag == 1`, so Week 1 cannot stop at task 0!
  - Task `0 + 1` takes `3 + 4 = 7 <= 8` hours and ends at `flag == 0`.
  - Task `2` takes `5 <= 8` hours and ends at `flag == 0`.
  - Cannot put all 3 in one week ($3 + 4 + 5 = 12 > 8$).

### Example 2 (Impossible)
- **Input:** `tasks = [[3, 0], [2, 1]]`, `H = 10`
- **Output:** Min Weeks = `-1`, Count Ways = `0`
- **Explanation:** The final task has `flag == 1`, so no final week can legally end!

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le \text{hours}_i \le H \le 10^9$
- $\text{flag}_i \in \{0, 1\}$

---

## Optimal Approach (`O(N)` Time)

Precompute prefix sums `P[0..N]`:
1. **Minimize Weeks (Greedy Farthest Valid Cut — `O(N)`):**
   From start index `i`, scan to find the **farthest** index `j >= i` where `P[j + 1] - P[i] <= H` **and** `flag[j] == 0`. If no such `j` exists, return `-1`. Advance `i = j + 1`.
2. **Count Valid Partitions (Sliding Window + Prefix Sum DP — `O(N)`):**
   - `dp[0] = 1`, `prefDp[0] = 1`.
   - Maintain left pointer `L` so `P[j] - P[L] <= H` for current prefix length `j` (`1..N`, ending at task `j - 1`).
   - If `flag[j - 1] == 1`, `dp[j] = 0`.
   - Else `dp[j] = sum_{k=L}^{j-1} dp[k]` using `prefDp` in $O(1)$ time!

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Minimize Weeks (Greedy)** | $O(N)$ | $O(N)$ |
| **Count Valid Partitions (Sliding Prefix DP)** | $O(N)$ | $O(N)$ |
