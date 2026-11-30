# P65. Frog Jump Fatigue (±1 Step) & Opposite-Parity Stock Trading with Fee

**Source:** Sheet 6 — August 2, 2026 Virtual Online Assessment (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

Two problems documented from the same August 2 (Slot 2) exam:

### Part A — Frog Jump Fatigue
A frog starts on `stones[0] = 0` and wants to reach the last stone `stones[N - 1]`. From stone `stones[i]` after arriving with previous jump length `k` (initially `k = 0` or first jump `k = 1` onto `stones[1] == 1`), its next jump must have length `nextK` in `{k - 1, k, k + 1}` (`nextK > 0`) landing on an existing stone. Whenever `nextK == k + 1` (increasing jump length), the frog incurs `+1` fatigue (while `k` and `k - 1` cost `0`). Minimize total fatigue to reach `stones[N - 1]`, or return `-1` if unreachable.

### Part B — Opposite-Parity Stock Trading with Transaction Fee
Given daily stock prices `prices[0..N-1]` and transaction `fee`. You may hold at most one share at a time and complete arbitrarily many transactions, **subject to opposite-parity trading**: a share bought on a day with an **even** price can only be sold on a day with an **odd** price (and vice versa), paying `fee` on each completed sale. Return the **maximum total profit**.

---

## Examples

### Example 1 (Part A: Frog Jump Fatigue)
- **Input:** `stones = [0, 1, 3, 5, 6, 8, 12, 17]`
- **Output:** `5`
- **Explanation:** Sequence of jumps `[1, 2, 2, 3, 4, 5]` has 4 increases (`1->2`, `2->3`, `3->4`, `4->5`) plus initial `0->1` (`+1`) = `5` increases.

### Example 2 (Part B: Opposite-Parity Stock Trading)
- **Input:** `prices = [2, 7, 3, 8]`, `fee = 1`
- **Output:** `9`
- **Explanation:** Buy at `2` (even), sell at `7` (odd, profit `7 - 2 - 1 = 4`); then buy at `3` (odd), sell at `8` (even, profit `8 - 3 - 1 = 4`) $\implies 8$! (Buying `2` and selling `8` is forbidden because both `2` and `8` are even!) Wait with `prices = [2, 8, 1, 9]`: buy `2` even, wait `8` same parity -> buy `1` odd -> sell `9` even invalid -> only odd+even pairs allowed (`2 -> 8` invalid). Notice `[2, 7, 3, 8]` gives `(7-2-1) + (8-3-1) = 4 + 4 = 8`.

---

## Optimal Approach

1. **Part A (`O(N * sqrt(maxPos))` Memoized / State Map DP):** Maintain `minFatigue[i][k]` (earliest state reaching stone `i` via jump `k`). Wait: actually Dijkstra / BFS over `(idx, k)` minimizes total `+1` increases directly!
2. **Part B (`O(N)` Time, `O(1)` Space):** Maintain three scalars: `cash`, `holdEven` (holding share bought at even price), `holdOdd` (holding share bought at odd price):
   - Even day `p`: `cash = max(cash, holdOdd + p - fee)`, `holdEven = max(holdEven, cash - p)`.
   - Odd day `p`: `cash = max(cash, holdEven + p - fee)`, `holdOdd = max(holdOdd, cash - p)`.

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Part A (0-1 BFS / Dijkstra on `(stone, k)`)** | $O(N \sqrt{N})$ | $O(N \sqrt{N})$ |
| **Part B (3-State Parity Stock DP)** | $O(N)$ | $O(1)$ |
