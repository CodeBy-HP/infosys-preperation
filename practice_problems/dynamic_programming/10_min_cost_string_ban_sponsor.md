# P10. Minimum Cost String with Ban Pairs and Sponsor Character

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Slot 2) `[Reconstructed from Candidate Report — Sample-Verified]`

---

## Problem Statement

Given an integer `N`, an $N \times 4$ cost matrix where `cost[i][c]` is the cost of placing character $c \in \{\text{'a'}, \text{'b'}, \text{'c'}, \text{'d'}\}$ at index `i`, a comma-separated list `ban` of forbidden adjacent 2-character substrings (e.g., `"ba,cc,dd"`), and a **sponsor character** `sponsor` (e.g., `'a'`), find the **minimum total cost** to build a valid string of length `N` such that:
1. No adjacent pair `(s[i - 1], s[i])` appears in `ban`.
2. The `sponsor` character occurs **at least once** in the string.

Return `-1` if no valid string exists.

---

## Examples

### Example 1
- **Input:** `N = 2`, `cost = [[5, 1, 1, 1], [5, 1, 1, 1]]`, `ban = "ba,cc,dd"`, `sponsor = 'a'`
- **Output:** `6`
- **Explanation:** Strings `"ab"` and `"ca"` contain `'a'`, avoid `"ba"`, `"cc"`, `"dd"`, and each costs $5 + 1 = 6$.

### Example 2
- **Input:** `N = 2`, `cost = [[10, 1, 1, 1], [2, 1, 1, 1]]`, `ban = "aa,ab,ba,ac,ca,ad,da"`, `sponsor = 'a'`
- **Output:** `-1`
- **Explanation:** Any valid string of length 2 containing `'a'` must form one of the banned adjacent pairs.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le \text{cost}[i][c] \le 10^9$
- Characters are strictly from `{'a', 'b', 'c', 'd'}` (or small alphabet size $\Sigma = 4$).

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Define a rolling DP state `dp[c][hasSponsor]` (`4 x 2` = 8 integers):
- Base case (`i = 0`): for $c \in \{0..3\}$, `dp[c][c == sIdx] = cost[0][c]`.
- Transition (`i = 1 .. N - 1`):
  For each `prev` and `curr`:
  - Skip if `isBanned[prev][curr]` is true.
  - Update:
    $$\text{next\_dp}[curr][hasS \mid (curr == sIdx)] = \min\big(\text{next\_dp}[\dots], \ dp[prev][hasS] + \text{cost}[i][curr]\big)$$
- Final answer: $\min_{0 \le c < 4} dp[c][1]$ (or `-1` if `>= INF`).

*(Note: Easily extends to multiple required sponsor characters by turning `hasSponsor` into a bitmask `0..(1 << K)-1`.)*

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **State-Machine DP `dp[4][2]`** | $O(N \cdot \Sigma^2) = O(16 N) = O(N)$ | $O(1)$ |
