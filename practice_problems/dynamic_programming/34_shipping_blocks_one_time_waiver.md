# P34. Shipping Blocks with One-Time Waiver (Modified House Robber)

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `val[0..N-1]` representing the values of `N` shipping blocks arranged in a line, select a subset of blocks to **maximize** the total value.

Normally, **two adjacent blocks cannot both be chosen**. However, you have a **one-time waiver** allowing you to select one pair of adjacent blocks (`i - 1` and `i`), provided **three consecutive blocks (`i - 2`, `i - 1`, `i`) are never all selected**.

---

## Examples

### Example 1
- **Input:** `val = [10, 9, 8, 5]`
- **Output:** `24`
- **Explanation:** Select indices `0, 1, 3` $\implies 10 + 9 + 5 = 24$ (waiver used on `(0, 1)`, skip index `2`).

### Example 2
- **Input:** `val = [4, 1, 4]`
- **Output:** `8`
- **Explanation:** Selecting non-adjacent `{0, 2}` already gives `8`, without even needing the waiver (`4 + 1 = 5`).

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le \text{val}[i] \le 10^9$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Maintain `dp[consec][waiverUsed]` where `consec` in `{0, 1, 2}` is the current trailing streak of chosen blocks and `waiverUsed` in `{0, 1}` records whether the one-time waiver has been consumed:

- Skipping block `i`: transitions all valid states into `next[0][waiver]`.
- Taking block `i`:
  - `consec == 0` $\to$ `consec = 1` (same `waiver` status).
  - `consec == 1` and `waiver == 0` $\to$ `consec = 2, waiver = 1` (consumes the waiver!).
  - `consec == 2` cannot take block `i` (no 3 consecutive blocks allowed).

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **6-State Linear DP** | $O(N)$ | $O(1)$ |
