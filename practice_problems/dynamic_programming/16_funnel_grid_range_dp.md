# P16. Funnel Grid (Row DP with Range Queries)

**Source:** Sheet 1 — Late November 2026 Offline Assessment (Hard Slot) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given an $R \times C$ integer grid `grid`, you start at any cell in row `0` and must move downward one row at a time until reaching row `R - 1`.

When entering cell `(r, c)` ($r \ge 1$), you may transition from **any cell `(r - 1, pc)`** in row `r - 1` whose column `pc` lies inside a **funnel-shaped interval `[L(c), R(c)]`**:
- **Uniform Funnel Window:** `L(c) = max(0, c - W)`, `R(c) = min(C - 1, c + W)` for width `W`.
- **Arbitrary Column Funnel:** Given pre-specified column bounds `leftBound[c]` and `rightBound[c]`.

Find the **minimum total path cost** (or maximum score) from top row to bottom row.

---

## Examples

### Example 1 (Uniform Window `W = 1`, Minimize Cost)
- **Input:**
  ```text
  grid = [
    [1, 10, 2],
    [5,  3, 8],
    [2,  9, 1]
  ], W = 1
  ```
- **Output:** `5`
- **Explanation:**
  - `(0, 0)[1] -> (1, 1)[3] -> (2, 2)[1]` = $1 + 3 + 1 = 5$.

### Example 2 (Custom Funnel Ranges `W = 2` vs Restricted)
- **Input:** `grid = [[10, 1, 10], [100, 100, 1]]`, `L = [0, 0, 1]`, `R = [1, 2, 2]`
- **Output:** `2`
- **Explanation:** Cell `(1, 2)` queries `[1, 2]` in row 0 ($\min(1, 10) = 1$) + `1` = `2`.

---

## Constraints

- $1 \le R, C \le 1000$ ($R \cdot C \le 2 \times 10^5$)
- $0 \le L(c) \le R(c) < C$
- $-10^9 \le \text{grid}[r][c] \le 10^9$

---

## Optimal Approach (`O(R * C * log C)` or `O(R * C)`)

1. **Arbitrary Funnel `[L(c), R(c)]` — Sparse Table RMQ (`O(R * C log C)`):**
   Before computing row `r`, build a 1D Sparse Table over `dp[r - 1][0 .. C - 1]`. Each column `c` queries `[L(c), R(c)]` in **$O(1)$ time**! (Note: Sparse Table RMQ uses idempotency of `min`/`max` for $O(1)$ overlap-safe range queries.)
2. **Uniform Funnel `[c - W, c + W]` — Monotonic Deque (`O(R * C)`):**
   When all columns use `[max(0, c - W), min(C - 1, c + W)]`, slide a single **monotonic increasing deque** across `dp[r - 1]`, eliminating even the $\log C$ build overhead for strictly **$O(R \cdot C)$ time**!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sparse Table RMQ per Row (Arbitrary Funnel)** | $O(R \cdot C \log C)$ | $O(C \log C)$ |
| **Monotonic Deque (Uniform Width `W`)** | $O(R \cdot C)$ | $O(C)$ |
