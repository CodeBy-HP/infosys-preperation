# P22. Make Array Elements Distinct Within Increment Budget M

**Source:** Sheet 2 — October 25, 2026 Offline In-Person Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of size `N` and a maximum increment budget `M`, each operation increases any element `A[i]` by `1` at cost `1`.

Find the **minimum number of increment operations** needed to make all elements of `A` **strictly distinct**, or return `-1` if the required operations exceed `M`.

---

## Examples

### Example 1
- **Input:** `A = [1, 1, 1]`, `M = 5`
- **Output:** `3`
- **Explanation:** Transform `[1, 1, 1]` to `[1, 2, 3]` using `0 + 1 + 2 = 3 <= 5` increments.

### Example 2
- **Input:** `A = [3, 3]`, `M = 5`
- **Output:** `1`
- **Explanation:** Transform `[3, 3]` to `[3, 4]` using `1 <= 5` increment.

### Example 3
- **Input:** `A = [2, 2, 2]`, `M = 2`
- **Output:** `-1`
- **Explanation:** Minimum required increments is `3 > 2`.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le A[i] \le 10^9$
- $0 \le M \le 10^{18}$

---

## Optimal Approach (`O(N log N)`)

1. Sort `A` ascending.
2. Scan `i = 1..N-1`:
   - If `A[i] <= A[i - 1]`, we must bump `A[i]` up to at least `A[i - 1] + 1`.
   - Add `(A[i - 1] + 1 - A[i])` to `cost`, and update `A[i] = A[i - 1] + 1`.
3. Return `cost` if `cost <= M`, otherwise `-1`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sort + Greedy Sweep** | $O(N \log N)$ | $O(1)$ auxiliary (or $O(N)$ copy) |
