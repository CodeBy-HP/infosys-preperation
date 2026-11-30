# P56. Digit String Decoding with Even 2-Digit Rule

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Slot 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given a digit string `S` of length `N`, count the number of valid ways to decode `S` into letters (modulo $10^9 + 7$) under the following modified decoding rules:
1. A **single digit** `c` is valid if `'1' <= c <= '9'` (`'0'` cannot stand alone).
2. Two consecutive digits `S[i - 2..i - 1]` may be grouped together **if and only if** the 2-digit integer `val` satisfies $10 \le \text{val} \le 26$ **and `val` is even** (`val % 2 == 0`).

---

## Examples

### Example 1
- **Input:** `S = "12"`
- **Output:** `2`
- **Explanation:** `"1"` + `"2"` is valid, and `"12"` is even in `[10, 26]` $\implies 2$ ways.

### Example 2
- **Input:** `S = "23"`
- **Output:** `1`
- **Explanation:** Only `"2"` + `"3"` is valid; `"23"` is odd so 2-digit grouping is forbidden!

### Example 3
- **Input:** `S = "206"`
- **Output:** `1`
- **Explanation:** `"20"` (`<= 26` and even) followed by `"6"` (`1` way).

---

## Constraints

- $1 \le N \le 10^5$
- `S` contains only `'0'..'9'`.

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Modified LeetCode 91 DP maintaining `prev2` (`dp[i - 2]`) and `prev1` (`dp[i - 1]`):
- If `S[i - 1] != '0'`, add `prev1` to `curr`.
- Compute `two = (S[i - 2] - '0') * 10 + (S[i - 1] - '0')`; if `10 <= two && two <= 26 && (two % 2 == 0)`, add `prev2` to `curr`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **1D Rolling DP** | $O(N)$ | $O(1)$ |
