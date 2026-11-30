# P14. Metro Card Recharge Count Across Stations

**Source:** Sheet 1 — November 22, 2026 Offline Assessment `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are riding a metro across `N` sequential stations with required fares `fare[0..N-1]`, starting with an initial metro card balance `initBalance`, a maximum allowed card balance `cap`, and an available external budget `funds` (or station-specific recharge limits `recharge[0..N-1]`).

At station `i`:
- You must pay `fare[i]` to pass (impossible if `fare[i] > cap`).
- Whenever your current balance is strictly less than `fare[i]`, you must recharge your card before passing station `i`:
  - **Variant A (Fixed Card Cap Top-up — `O(N)` Greedy):** Each recharge adds `min(cap - balance, fixedTopUp)` (or tops up to `cap`), consuming from `funds`.
  - **Variant B (Station Variable Recharge — `O(N log N)` Max-Heap Greedy):** Station `i` offers an optional top-up amount `topUp[i]`; pick the largest previously visited station's top-up whenever `balance < fare[i]` (LeetCode 871 pattern).

Return the **minimum number of recharges** required to pass all `N` stations, or `-1` if impossible.

---

## Examples

### Example 1 (Variant A — Fixed Card Cap Top-Up)
- **Input:** `fare = [3, 4, 3]`, `initBalance = 4`, `cap = 6`, `funds = 10`
- **Output:** `2`
- **Explanation:**
  - Station 0 (`fare = 3`): pass, `balance = 1`.
  - Station 1 (`fare = 4 > 1`): recharge `+5` up to `cap = 6` (`recharges = 1`, `funds = 5`, `balance = 6 - 4 = 2`).
  - Station 2 (`fare = 3 > 2`): recharge `+4` up to `cap = 6` (`recharges = 2`, `funds = 1`, `balance = 6 - 3 = 3`).
  - Total = `2` recharges.

### Example 2 (Variant B — Variable Top-Up Stations)
- **Input:** `fare = [5, 5, 5]`, `topUp = [4, 2, 10]`, `initBalance = 6`, `cap = 20`
- **Output:** `2`

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le \text{fare}[i], \text{cap}, \text{funds} \le 10^9$

---

## Optimal Approach

1. **Variant A (`O(N)` Greedy Top-Up):** Only recharge when `balance < fare[i]`, recharging to `min(cap, balance + funds)`. Since recharging maximally up to `cap` delays future recharges as long as possible, greedy lazy top-ups minimize total recharge count!
2. **Variant B (`O(N log N)` Max-Heap):** Maintain a max-heap of available top-up amounts from stations passed so far; whenever `balance < fare[i]`, pop the largest available top-up (clamped by `cap - balance`) until `balance >= fare[i]`.

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Fixed Card Cap Lazy Top-Up** | $O(N)$ | $O(1)$ |
| **Variable Station Max-Heap Top-Up** | $O(N \log N)$ | $O(N)$ |
