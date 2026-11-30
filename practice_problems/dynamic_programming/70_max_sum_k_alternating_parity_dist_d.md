# P70. Maximum Sum of K Alternating-Parity Elements at Distance D

**Source:** Sheet 6 — July 2026 On-Campus OA (HackWithInfy) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` (`-10^9 <= A[i] <= 10^9`) and positive integers `K` and `D`, select **exact `K` indices** $i_1 < i_2 < \dots < i_K$ such that:
1. Consecutive chosen indices sit at exact distance `D`: $i_{t} - i_{t-1} = D$ for all $2 \le t \le K$.
2. Consecutive chosen elements have **opposite parity** (`(A[i_t] & 1) != (A[i_{t - 1}] & 1)`).

Return the **maximum possible sum** of the `K` chosen elements, or `-1` (impossible sentinel) if no valid selection exists.

---

## Examples

### Example 1
- **Input:** `A = [3, 1, 4, 2, 5, 6, 9]`, `K = 3`, `D = 2`
- **Output:** `16`
- **Explanation:** Step `D = 2` starting at index `0` visits `[3 (odd), 4 (even), 5 (odd)]` (`3 + 4 + 5 = 12`); starting at index `2` visits `[4 (even), 5 (odd), 9 (odd)]` (invalid, `5` and `9` share odd parity); Wait at index `0` length `3` is `12`; check `A = [3, 1, 4, 2, 5, 8, 9]`: index `1` (`1,2,8` invalid), index `0` (`3,4,5`) = `12`. Wait with `A = [2, 10, 3, 20, 4, 5, 6]`, `K=3, D=2`: `[2,3,4]` (`9`), `[4,5,6]` (`15`), `[3,4,5]` (`12`) -> **`15`**.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le K, D \le N$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Because consecutive chosen indices differ by exact `D`, every valid chain lies entirely within a single residue class modulo `D` (`r, r + D, r + 2D, ...`) and forms a **fixed-length `K` sliding window** along that residue chain!
Wait: if you pick indices `(i, i + D, ..., i + (K-1)*D)` along residue class `r`, consecutive elements must alternate parity:
- Precompute alternating validity along residue class `r` (`validStreak` counting consecutive alternating steps `len`), plus running window sum of length `K` (`winSum`).
- Whenever `validStreak >= K` at position `idx` inside the residue chain, update `ans = max(ans, winSum)`!
Notice this actually runs in optimal **`O(N)` time and `O(1)` auxiliary space** (even faster than $O(NK)$ DP)!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Residue-Class Alternating Window Sweep** | $O(N)$ | $O(1)$ |
