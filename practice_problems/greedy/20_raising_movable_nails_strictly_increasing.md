# P20. Raising Movable Nails to Strictly Increasing Heights

**Source:** Sheet 2 — November 1, 2026 Offline In-Person Assessment (Pune, KIET, Chennai) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `height[0..N-1]` representing the initial heights of `N` nails and a binary array `fixed[0..N-1]`, where `fixed[i] == 1` means nail `i` cannot be modified, and `fixed[i] == 0` means nail `i` can be raised upward by any non-negative integer amount (never lowered).

Find the **minimum total height increase (work)** required to make all nail heights **strictly increasing**:

$$h[0] < h[1] < \dots < h[N - 1]$$

Return `-1` if it is impossible.

---

## Examples

### Example 1
- **Input:** `height = [4, 3]`, `fixed = [1, 0]`
- **Output:** `2`
- **Explanation:** Index `0` is fixed at `4`. Raise index `1` from `3` to `5` (`work = 5 - 3 = 2`).

### Example 2
- **Input:** `height = [5, 4]`, `fixed = [1, 1]`
- **Output:** `-1`
- **Explanation:** Both nails are fixed with `5 >= 4`, so strict increase is impossible.

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le \text{height}[i] \le 10^9$
- $\text{fixed}[i] \in \{0, 1\}$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Scan left-to-right while maintaining `prev = height[0]` (the minimum valid final height of the previous nail — never raise `height[0]` since lowering is forbidden and raising it only tightens constraints on subsequent nails).

For `i = 1..N-1`:
- If `fixed[i] == 1`: check `height[i] > prev`. If false, return `-1`. Otherwise set `prev = height[i]`.
- If `fixed[i] == 0`: raise nail `i` only as little as necessary: `target = max(height[i], prev + 1)`, add `target - height[i]` to total work, and set `prev = target`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Greedy Left-to-Right Scan** | $O(N)$ | $O(1)$ |
