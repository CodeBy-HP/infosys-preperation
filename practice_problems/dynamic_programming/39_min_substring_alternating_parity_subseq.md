# P39. Minimum Substring Containing Alternating-Parity Subsequence

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given a text string `S` and a pattern string `P`, find the **minimum length of a contiguous substring** of `S` from which `P` can be extracted as a subsequence whose selected indices `i_0 < i_1 < ... < i_{|P|-1}` in `S` **strictly alternate parity**:

$$\text{for all } 1 \le j < |P|, \quad (i_j \bmod 2) \ne (i_{j-1} \bmod 2)$$

(i.e., `even -> odd -> even -> ...` or `odd -> even -> odd -> ...`). Return `-1` if no such subsequence exists.

---

## Examples

### Example 1
- **Input:** `S = "abcbac"`, `P = "ac"`
- **Output:** `2`
- **Explanation:**
  - Using index `0 ('a', even)` and `'c'` at index `2` (even) or index `5` (odd): `S[0..5]` has length `6`.
  - Using index `4 ('a', even)` and index `5 ('c', odd)`: `S[4..5] = "ac"` has alternating parities `(4, 5)` and length **`2`**.

### Example 2
- **Input:** `S = "aab"`, `P = "ab"`
- **Output:** `2`
- **Explanation:** Index `1 ('a', odd)` and index `2 ('b', even)` give substring `"ab"` of length `2`.

---

## Constraints

- $1 \le |S| \le 10^5$
- $1 \le |P| \le 100$

---

## Optimal Approach (`O(|S| * |P|)` Time, `O(|P|)` Space)

Maintain `bestStart[j][p]` = largest starting index `i_0` in `S` of any alternating-parity subsequence matching `P[0..j]` whose last matched character in `S` lies at an index of parity `p` in `{0, 1}` (`-1` if impossible).

Scan `i = 0..|S|-1` with `parity = i % 2`:
- Iterate `j` **backwards** from `|P| - 1` down to `1`:
  - If `S[i] == P[j]` and `bestStart[j - 1][1 - parity] != -1`:
    `bestStart[j][parity] = max(bestStart[j][parity], bestStart[j - 1][1 - parity])`
- If `S[i] == P[0]`:
  `bestStart[0][parity] = i` (a subsequence starting right at `i` is always tightest).
- Whenever `bestStart[|P| - 1][parity] != -1`, update `ans = min(ans, i - bestStart[|P| - 1][parity] + 1)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Streaming Parity DP** | $O(\|S\| \cdot \|P\|)$ | $O(\|P\|)$ |
