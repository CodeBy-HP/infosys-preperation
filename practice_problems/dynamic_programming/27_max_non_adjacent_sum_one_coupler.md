# P27. Maximum Non-Adjacent Sum with One-Time Adjacent Coupler

**Source:** Sheet 2 — October 11, 2026 Offline In-Person Assessment (Kolkata) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `arr` (values may be positive, zero, or negative) and an integer bonus `X`.

Select a **non-empty** subset of indices such that normally **no two adjacent elements** may both be chosen. However, you possess a **one-time adjacent coupler**: at most once, you may pick two adjacent elements `(i - 1, i)` together, earning an extra bonus `X` in addition to `arr[i - 1] + arr[i]`.

Note: Picking three consecutive elements `(i - 2, i - 1, i)` is forbidden even with the coupler, because that requires two adjacent pairs.

Return the **maximum possible total sum**.

---

## Examples

### Example 1
- **Input:** `arr = [5, 4, 5]`, `X = 10`
- **Output:** `19`
- **Explanation:** Using the coupler on indices `(0, 1)` gives `5 + 4 + 10 = 19`, beating non-adjacent `{0, 2}` (`5 + 5 = 10`).

### Example 2
- **Input:** `arr = [-5, -2, -10]`, `X = 10`
- **Output:** `3`
- **Explanation:** Pairing `(-5, -2)` with the coupler yields `-5 + (-2) + 10 = 3`.

### Example 3
- **Input:** `arr = [-5, -2, -10]`, `X = 0`
- **Output:** `-2`
- **Explanation:** Picking single element `-2` outperforms pairing any two negatives with `X = 0`.

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le \text{arr}[i], X \le 10^9$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Track four DP states for the best **non-empty** selection in prefix `0..i`:
- `skip0` / `skip1`: `arr[i]` not picked, coupler `used == 0` / `1`.
- `take0` / `take1`: `arr[i]` picked, coupler `used == 0` / `1`.

Transitions from `i - 1` to `i`:
- `nextSkip0 = max(skip0, take0)`
- `nextSkip1 = max(skip1, take1)`
- `nextTake0 = max(0LL, skip0) + arr[i]` (start fresh at `i` or extend a non-adjacent skip without coupler)
- `nextTake1`:
  - `if (skip1 > -INF)`: extend earlier coupler selection via `skip1 + arr[i]`
  - `if (take0 > -INF)`: activate the one-time coupler on `(i - 1, i)` via `take0 + arr[i] + X`

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **4-State Linear DP** | $O(N)$ | $O(1)$ |
