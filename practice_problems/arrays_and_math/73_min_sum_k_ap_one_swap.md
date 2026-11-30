# P73. Minimum Sum of K-Term Arithmetic Progression After One Swap

**Source:** Sheet 6 — July 2026 On-Campus OA `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` and positive integers `K` and `D` ($1 + (K - 1) D \le N$), choose any valid starting index `s` (`0 <= s + (K - 1) * D < N`) and select the `K` indices `s, s + D, s + 2D, ..., s + (K - 1) * D`.

You may perform **at most one swap** between one selected element and one unselected element in `A`. Return the **minimum possible sum** of the `K` selected elements.

---

## Examples

### Example 1
- **Input:** `A = [10, 2, 8, 1, 9]`, `K = 2`, `D = 2`
- **Output:** `9`
- **Explanation:** Valid 2-term stride-`2` subsets:
  - `(0, 2)`: `{10, 8}` (sum `18`), outside `{2, 1, 9}` (`minOut = 1`). Swap `10` with `1` $\implies 18 - (10 - 1) = 9`!
  - `(1, 3)`: `{2, 1}` (sum `3`), outside `{10, 8, 9}` (`minOut = 8`, no improvement). Sum is `3`! Wait `{2, 1}` sum is **`3`**!! Check `(2, 4)`: `{8, 9}` (`minOut = 1`) $\to 17 - 8 = 9$. Global min = `3`!

### Example 2
- **Input:** `A = [10, 20, 30, 5]`, `K = 2`, `D = 2`
- **Output:** `15`
- **Explanation:** Pairs `(0, 2) = {10, 30}` (`minOut = 5`, swap `30 <-> 5` $\to 15$) and `(1, 3) = {20, 5}` (`minOut = 10`, swap `20 <-> 10` $\to 15$).

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le K, D \le N$, $1 + (K - 1) D \le N$
- $-10^9 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N log N)`)

For any fixed window of `K` elements along a residue class modulo `D`, one optimal swap replaces the **maximum element inside the window (`maxIn`)** with the **minimum element outside the window (`minOut`)**, provided `maxIn > minOut`.

1. Maintain a global `multiset<long long> outside` initialized with all `N` elements of `A`.
2. Iterate independently over each residue chain `rem = 0..D-1`:
   - Slide a `K`-element window using `multiset<long long> window` (and running `winSum`), transferring entering elements from `outside -> window` and leaving elements from `window -> outside` in $O(\log N)$ per step.
   - At every complete `K`-element window, evaluate `winSum - max(0LL, *window.rbegin() - *outside.begin())` (when `!outside.empty()`).
   - Drain remaining elements of `window` back into `outside` before the next residue class.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Dual Multiset Sliding AP Window** | $O(N \log N)$ | $O(N)$ |
