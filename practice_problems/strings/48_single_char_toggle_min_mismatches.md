# P48. Single Character Toggle to Minimize Adjacent Mismatches

**Source:** Sheet 5 — August 31, 2026 On-Campus OA (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

Given a string `S` of length `N` consisting only of `'A'` and `'C'` characters, you must toggle **exact one** character (`'A' <-> 'C'`).

Find the **minimum number of adjacent mismatch pairs** (`S[i] != S[i + 1]`, for `0 <= i < N - 1`) in the resulting string.

---

## Examples

### Example 1
- **Input:** `S = "ACA"`
- **Output:** `0`
- **Explanation:** Initial mismatches = `2` (`A!=C`, `C!=A`). Toggling index `1` (`'C' -> 'A'`) makes `"AAA"`, yielding `0` mismatches (delta = `-2`).

### Example 2
- **Input:** `S = "AAA"`
- **Output:** `1`
- **Explanation:** Toggling an endpoint gives `"CAA"` or `"AAC"` (`1` mismatch, delta = `+1`), better than toggling the middle (`"ACA"`, `+2`).

---

## Constraints

- $1 \le N \le 10^5$
- $S[i] \in \{'A', 'C'\}$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

1. If `N <= 1`, return `0`.
2. Count baseline adjacent mismatches `base`.
3. For each index `i` (`0 <= i < N`), evaluate the `O(1)` change in mismatches (`delta`) from flipping `S[i]`:
   - Left edge `(i - 1, i)` (if `i > 0`): changes by `-1` if `S[i - 1] != S[i]`, else `+1`.
   - Right edge `(i, i + 1)` (if `i + 1 < N`): changes by `-1` if `S[i] != S[i + 1]`, else `+1`.
4. Track `minDelta` across all `i` and return `base + minDelta`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **O(1) Local Edge Delta Sweep** | $O(N)$ | $O(1)$ |
