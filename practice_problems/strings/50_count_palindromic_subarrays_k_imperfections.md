# P50. Count Palindromic Subarrays with At Most K Imperfections

**Source:** Sheet 5 — August 31, 2026 On-Campus OA (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

Given a string (or integer array) `S` of length `N` and an integer `K >= 0`, count the total number of non-empty contiguous subarrays `S[l..r]` ($0 \le l \le r < N$) that can be transformed into a palindrome by changing at most `K` mismatched mirrored pairs (`S[l + i] != S[r - i]`).

---

## Examples

### Example 1
- **Input:** `S = "abcd"`, `K = 1`
- **Output:** `9`
- **Explanation:**
  - Length `1` (`4`): `"a"`, `"b"`, `"c"`, `"d"` (`0` mismatches).
  - Length `2` (`3`): `"ab"`, `"bc"`, `"cd"` (`1` mismatch each <= `1`).
  - Length `3` (`2`): `"abc"` (`('a','c')` = 1 mismatch), `"bcd"` (`1` mismatch).
  - Length `4` (`0`): `"abcd"` has `2` mismatches `> 1`.
  Total = `4 + 3 + 2 = 9`.

### Example 2
- **Input:** `S = "abca"`, `K = 1`
- **Output:** `10`
- **Explanation:** Every substring of length `4` has at most `1` mismatched pair (`'b' != 'c'`), so all `4 * 5 / 2 = 10` substrings qualify.

---

## Constraints

- $1 \le N \le 5000$
- $0 \le K \le N$

---

## Optimal Approach (`O(N^2)` Time, `O(1)` Space)

Expand outward from all `N` odd-length centers `(i, i)` and `N - 1` even-length centers `(i, i + 1)`:
- Initialize `mismatches = 0`, `l = centerLeft`, `r = centerRight`.
- While `l >= 0 && r < N`:
  - If `S[l] != S[r]`, increment `mismatches`.
  - If `mismatches > K`, break early.
  - Increment `ans`, set `l--`, `r++`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Center Expansion** | $O(N^2)$ | $O(1)$ |
