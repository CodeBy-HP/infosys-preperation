# P15. Snake Draft Alternating Pair Selection

**Source:** Sheet 1 — Late November 2026 `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `arr` of length `N`, two players **A** and **B** pick elements greedily in descending order using a **snake-draft** turn pattern:
- Turn `0` (index `0` in descending sorted order): **Player A** picks 1 element.
- Next 2 turns (indices `1, 2`): **Player B** picks 2 elements.
- Next 2 turns (indices `3, 4`): **Player A** picks 2 elements.
- Next 2 turns (indices `5, 6`): **Player B** picks 2 elements, continuing `1, 2, 2, 2, ...`.

Boolean formula for whether sorted index `i` ($0 \le i < N$) belongs to Player A:
$$\text{toA}(i) = (i == 0) \ \lor \ \left(\left\lfloor \frac{i - 1}{2} \right\rfloor \pmod 2 == 1\right)$$

Compute Player A's total score, Player B's total score, and the score difference `scoreA - scoreB`.

---

## Examples

### Example 1
- **Input:** `arr = [1, 2, 3, 4, 5]`
- **Output:** `scoreA = 7`, `scoreB = 8`, `diff = -1`
- **Explanation:** Sorted descending: `[5, 4, 3, 2, 1]`.
  - `i = 0` (`5`) $\to$ **A**
  - `i = 1, 2` (`4, 3`) $\to$ **B**
  - `i = 3, 4` (`2, 1`) $\to$ **A**
  - `scoreA = 5 + 2 + 1 = 8`, `scoreB = 4 + 3 = 7`, `diff = 8 - 7 = 1`!

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le \text{arr}[i] \le 10^9$

---

## Optimal Approach (`O(N log N)` Time, `O(1)` Space)

1. Sort `arr` in descending order.
2. Sweep `i` from `0` to `N - 1`:
   - If `i == 0 || (((i - 1) / 2) % 2 == 1)`: add `arr[i]` to `scoreA`.
   - Else: add `arr[i]` to `scoreB`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Descending Sort + Parity Block Formula** | $O(N \log N)$ | $O(1)$ auxiliary |
