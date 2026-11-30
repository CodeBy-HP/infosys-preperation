# P24. Longest Palindromic Subsequence with At Most One Mismatched Pair

**Source:** Sheet 2 — October 25, 2026 Offline In-Person Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given a string `S` of length `N`, find the length of the **longest subsequence** `T` of `S` that is an *almost-palindrome*: when comparing mirrored positions `T[k]` and `T[|T| - 1 - k]` for `0 <= k < |T| / 2`, **at most one pair** is allowed to differ (`T[k] != T[|T| - 1 - k]`).

---

## Examples

### Example 1
- **Input:** `S = "abca"`
- **Output:** `4`
- **Explanation:** The entire string `"abca"` has mirrored pairs `('a', 'a')` and `('b', 'c')` — only one mismatched pair.

### Example 2
- **Input:** `S = "abcd"`
- **Output:** `3`
- **Explanation:** Take `"abd"` (pairs `('a', 'd')` mismatch, middle `'b'` matches itself).

---

## Constraints

- $1 \le |S| \le 1000$
- `S` consists of lowercase English letters.

---

## Optimal Approach (`O(N^2)` Time & Space)

Use interval DP `dp[l][r][m]` = longest valid subsequence inside `S[l..r]` using **at most `m`** (`0` or `1`) mismatched mirrored pairs:

- Base cases: `l > r => 0`, `l == r => 1`.
- Transitions for `l < r`:
  - Skip an endpoint: `max(dp[l + 1][r][m], dp[l][r - 1][m])`.
  - If `S[l] == S[r]`: `2 + dp[l + 1][r - 1][m]`.
  - If `S[l] != S[r]` and `m == 1`: pair them using our 1 allowed mismatch $\to 2 + dp[l + 1][r - 1][0]$.

Since `l` decreases and `r` increases, this fills bottom-up over length `len = 1..N` in `O(N^2)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **3D Interval DP (`N x N x 2`)** | $O(N^2)$ | $O(N^2)$ |
