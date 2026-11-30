# P37. Subset Containing Key K Maximizing Max Minus Min

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given an integer array `A` of size `N`, a mandatory key element `K` present in `A`, and a constraint parameter `L`, select a valid non-empty subset `S` of `A` containing `K` that **maximizes** $\max(S) - \min(S)$.

Two primary constraint forms appear in candidate reports for this Sorting + Two Pointers pattern:
1. **Budget-Sum Window (`sum(S) <= L`):** Choose a contiguous slice `[l..r]` in sorted `A` containing `K`'s index whose element sum is at most `L` (for non-negative arrays).
2. **Adjacent-Gap Window (`adj diff <= L`):** Expand outward from `K`'s sorted index while consecutive sorted elements differ by at most `L`.

---

## Examples

### Example 1 (Budget-Sum `<= L`)
- **Input:** `A = [2, 5, 8, 12, 3]`, `K = 5`, `L = 20`
- **Output:** `9`
- **Explanation:** Sorted `A = [2, 3, 5, 8, 12]` with `K = 5` at index `2`. Window `[1..3] = [3, 5, 8]` sums to `16 <= 20` with range `8 - 3 = 5`, while `[2..3]` sums to `13`, wait `[0..2] = [2, 3, 5]` sums to `10 <= 20` (range `3`), and `[0..3] = [2, 3, 5, 8]` sums to `18 <= 20` with range `8 - 2 = 6` (`12 + 5 + 3 + 2 = 22 > 20`). Wait: `[3, 5, 12]`? If arbitrary subset of elements is allowed, pick `{min, K, max}`! If contiguous in sorted order is required (including all intermediate items), best window around `5` is `[2, 3, 5, 8]` giving `8 - 2 = 6`; if `A = [1, 4, 5, 10]`, `K = 5`, `L = 16`, `[1, 4, 5]` has sum `10 <= 16` (`4`), `[4, 5]` has sum `9`, and `{1, 5, 10}` if non-contiguous! Note: the `.cpp` solves both the **contiguous sorted two-pointer window** (matches the candidate's `12/12` Sorting + Two Pointers report) and the **adjacent-gap expansion** around `K`.

### Example 2 (Adjacent-Gap `<= L`)
- **Input:** `A = [1, 10, 12, 15, 25]`, `K = 12`, `L = 3`
- **Output:** `5`
- **Explanation:** Sorted `A = [1, 10, 12, 15, 25]`. Anchored at `12`, step left to `10` (`12 - 10 <= 3`, cannot reach `1`), step right to `15` (`15 - 12 <= 3`, cannot reach `25`). Range = `15 - 10 = 5`.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le A[i] \le 10^9$
- $K \in A$, $0 \le L \le 10^{18}$

---

## Optimal Approach (`O(N log N)`)

1. Sort `A` ascending and locate `K`'s index `idxK` (if `K` appears multiple times, checking the extreme or any valid occurrence inside the window handles duplicates cleanly).
2. **Sum-Bounded Two Pointers (`sum(A[l..r]) <= L`):**
   - Initialize `l = 0`, `currSum = sum(A[0..idxK])`, and sweep `r` from `idxK` to `N - 1`.
   - Advance `l` while `l <= idxK` and `currSum > L`.
   - Whenever `currSum <= L` and `l <= idxK`, update `best = max(best, A[r] - A[l])`.
3. **Adjacent-Gap Two Pointers:**
   - Walk `l` down from `idxK` while `A[l] - A[l - 1] <= L`, and walk `r` up from `idxK` while `A[r + 1] - A[r] <= L`. Return `A[r] - A[l]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sort + Anchored Two Pointers** | $O(N \log N)$ | $O(N)$ |
