# P55. Strictly Increasing Array Divisible by 1-Based Position

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Slot 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` (`1`-indexed conceptually as `A[1..N]`), you may increment any element by `1` per operation (decreasing elements is forbidden).

Transform `A` so that:
1. $A[1] < A[2] < \dots < A[N]$ (strictly increasing), and
2. Every element `A[i]` is divisible by its `1`-based index `i` ($A[i] \bmod i = 0$, for $1 \le i \le N$).

Return the **minimum total number of `+1` increments** required.

---

## Examples

### Example 1
- **Input:** `A = [2, 1, 4]`
- **Output:** `4`
- **Explanation:**
  - `i = 1`: `2` is already divisible by `1` (`prev = 2`, `+0`).
  - `i = 2`: must be `>= max(1, 2 + 1) = 3` and divisible by `2` $\implies 4$ (`prev = 4`, `+3`).
  - `i = 3`: must be `>= max(4, 4 + 1) = 5` and divisible by `3` $\implies 6$ (`prev = 6`, `+2`). Wait check `+3 + +2 = 5`!
  - Check `A = [3, 4, 5]`: `i=1` -> `3` (`+0`), `i=2` -> `4` (`+0`), `i=3` -> `6` (`+1`). Total = `1`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Scan `i = 1..N` left to right maintaining `prev` (initialized to `0` so `A[1] >= 1` for positive arrays, or `A[1] - 1` if non-positive allowed):
1. `minValid = max(A[i - 1], prev + 1)`
2. Round `minValid` up to the next multiple of `i`:

   $$\text{val} = \left\lceil \frac{\text{minValid}}{i} \right\rceil \cdot i = \frac{\text{minValid} + i - 1}{i} \cdot i$$

3. Add `val - A[i - 1]` to total increments and set `prev = val`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Greedy Ceiling Sweep** | $O(N)$ | $O(1)$ |
