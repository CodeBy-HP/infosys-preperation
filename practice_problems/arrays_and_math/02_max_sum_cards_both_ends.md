# P2. Maximum Sum of Cards from Both Ends with Right-End Limit (Pick the Cards)

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Hyderabad KLU, Pune Morning Shift) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `cards` of length `N` and two integers `T` (total cards to pick) and `R` (maximum cards allowed to be picked from the right end).

In each step, you may pick one card from either the leftmost end or the rightmost end of the remaining array. You must pick **exactly `T` cards** in total, taking **at most `R` cards from the right end**.

Return the **maximum possible sum** of the `T` selected cards.

---

## Examples

### Example 1
- **Input:** `cards = [1, 2, 3, 4, 5, 6, 1]`, `T = 3`, `R = 2`
- **Output:** `11`
- **Explanation:**
  - `r = 0`: prefix `[1, 2, 3]` = `6`.
  - `r = 1`: prefix `[1, 2]` + suffix `[1]` = `4`.
  - `r = 2`: prefix `[1]` + suffix `[6, 1]` = `8`? Wait: `[1, 2, 3, 4, 5, 6, 1]` -> for `T = 3, R = 3`: `[5, 6, 1] = 12`. With `R = 2`, best is `r = 2` (`1 + 6 + 1 = 8`), wait `[1, 2, 3]` (`6`) vs `[1] + [6, 1]` (`8`) -> output `8`.

### Example 2
- **Input:** `cards = [10, 2, 3, 20, 5]`, `T = 3`, `R = 2`
- **Output:** `35`
- **Explanation:** Pick `10` from left (`1` card) and `5, 20` from right (`2 <= R` cards): $10 + 5 + 20 = 35$.

---

## Constraints

- $1 \le T \le N \le 10^5$
- $0 \le R \le T$
- $-10^9 \le \text{cards}[i] \le 10^9$

---

## Optimal Approach (`O(T)` Time, `O(1)` Space)

Taking `T` cards from both ends always leaves a contiguous middle unpicked and yields a **prefix of length `T - r`** combined with a **suffix of length `r`**, where $0 \le r \le \min(R, T)$!
*(Note: Memoized DP over `(left, right, rightUsed)` is $O(N^2 R)$ and hits TLE on hidden test cases.)*

1. Compute initial sum of the first `T` elements (`r = 0`).
2. Sweep `r` from `1` to `min(R, T)`:
   $$\text{currSum} = \text{currSum} - \text{cards}[T - r] + \text{cards}[N - r]$$
3. Track the maximum `currSum`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Prefix-Suffix Boundary Sweep** | $O(\min(R, T))$ | $O(1)$ |
| **3D Memoized DP `(l, r, rightUsed)`** | $O(T^2 \cdot R)$ (TLE on $N=10^5$) | $O(T^2 \cdot R)$ |
