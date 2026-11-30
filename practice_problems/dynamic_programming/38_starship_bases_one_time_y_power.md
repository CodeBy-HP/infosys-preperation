# P38. Starship Base Coordinates with One-Time Y-Constraint Power

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `N` starship bases indexed `0..N-1`. Base `i` has coordinates `(x[i], y[i])` and jump parameters `(e[i], r[i])`.

You start at base `0` (with initial cost `0`) and want to reach base `N - 1`. Jumping directly from base `i` to base `j` (`i < j`) requires:
- $x[i] \le x[j]$, and
- $y[i] \ge y[j]$,

and incurs transition cost:

$$e[j] \cdot x[i] + r[j]$$

You also possess a **one-time special power** that allows you to waive the $y[i] \ge y[j]$ requirement on **at most one jump** (you must still satisfy $i < j$ and $x[i] \le x[j]$).

Return the **minimum total cost** to reach base `N - 1`, or `-1` if base `N - 1` is unreachable.

---

## Examples

### Example 1
- **Input:** `x = [1, 2, 4]`, `y = [5, 8, 3]`, `e = [0, 3, 2]`, `r = [0, 1, 5]`
- **Output:** `7`
- **Explanation:**
  - Direct `0 -> 2` obeys `x[0] <= x[2]` (`1 <= 4`) and `y[0] >= y[2]` (`5 >= 3`), costing `e[2] * x[0] + r[2] = 2 * 1 + 5 = 7`.
  - Going `0 -> 1 -> 2` uses special power at `0 -> 1` (`y[0] < y[1]`): `(3 * 1 + 1) + (2 * 2 + 5) = 4 + 9 = 13`. Minimum is `7`.

### Example 2
- **Input:** `x = [1, 3, 5]`, `y = [2, 6, 4]`, `e = [0, 2, 1]`, `r = [0, 1, 2]`
- **Output:** `7`
- **Explanation:** Direct `0 -> 2` violates `y[0] >= y[2]` (`2 < 4`), costing `1 * 1 + 2 = 3` ONLY IF using the one-time power! With the one-time power, jumping directly `0 -> 2` gives `1 * 1 + 2 = 3`! (Check `0 -> 1 -> 2`: `(2*1+1) + (1*3+2) = 8`, direct `0 -> 2` using power = `3`!).

---

## Constraints

- $1 \le N \le 2000$ (for $O(N^2)$ DP) / $N \le 10^5$ (with CDQ Divide & Conquer + Li Chao Tree)
- $|x[i]|, |y[i]|, |e[i]|, |r[i]| \le 10^6$

---

## Optimal Approach (`O(N^2)` DP / `O(N log^2 N)` CDQ + Li Chao Tree)

Define `dp[i][p]` = minimum cost to reach base `i` having used `p` in `{0, 1}` special powers (`dp[0][0] = 0`).

For each `j` from `1` to `N - 1` and predecessor `i` from `0` to `j - 1`:
- Require `x[i] <= x[j]`.
- Let `cost = e[j] * x[i] + r[j]`.
- If `y[i] >= y[j]`:
  - `dp[j][0] = min(dp[j][0], dp[i][0] + cost)`
  - `dp[j][1] = min(dp[j][1], dp[i][1] + cost)`
- Else (`y[i] < y[j]`, needs power):
  - `dp[j][1] = min(dp[j][1], dp[i][0] + cost)`

Answer is `min(dp[N - 1][0], dp[N - 1][1])` (or `-1` if infinite).

*(Note: For $N \le 10^5$, note `cost = x[i] * e[j] + r[j]` is a linear function of query `e[j]` with slope `x[i]` and intercept `dp[i][p]`. Sorting by `x` and `y` via CDQ Divide & Conquer or a Fenwick Tree of Li Chao Trees evaluates all transitions in $O(N \log^2 N)$.)*

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **2-State Sequence DP** | $O(N^2)$ | $O(N)$ |
| **CDQ D&C + Li Chao Tree** | $O(N \log^2 N)$ | $O(N \log N)$ |
