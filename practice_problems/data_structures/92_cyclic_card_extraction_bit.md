# P92. Cyclic Card Extraction in Increasing Order (1..n)

**Source:** Sheet 8 — February 23, 2024 Online Assessment (SP) `[Candidate-Verified Full]`

---

## Problem Statement

You are given a deck of `N` cards arranged in a permutation of `{1, 2, ..., N}`. You must extract cards in exact increasing order `1, 2, ..., N` using three operations:
1. **Rotate front to back:** move the current front card `c` to the back of the deck at cost `c`.
2. **Rotate back to front:** move the current back card `c` to the front of the deck at cost `c`.
3. **Discard:** remove the front card if it equals the next required card `1, 2, ..., N` at cost `0`.

Return the **minimum total cost** modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `deck = [3, 5, 1, 4, 2]`
- **Output:** `15`
- **Explanation:**
  - Extract `1`: rotate `[3, 5]` front-to-back (`8`) or `[2, 4, 1]` back-to-front (`7`) $\implies$ cost `7`. Deck `[4, 2, 3, 5]`.
  - Extract `2`: clockwise `[4]` (`4`) vs ccw `[5, 3, 2]` (`10`) $\implies$ cost `4`. Deck `[3, 5, 4]`.
  - Extract `3`: already at front $\implies$ cost `0`. Deck `[5, 4]`.
  - Extract `4`: clockwise `[5]` (`5`) vs ccw `[4]` (`4`) $\implies$ cost `4`. Deck `[5]`.
  - Extract `5`: already at front $\implies$ cost `0`.
  Total = `7 + 4 + 0 + 4 + 0 = 15`.

---

## Constraints

- $1 \le N \le 10^5$
- `deck` is a permutation of `1..N`.

---

## Optimal Approach (`O(N log N)` Fenwick Tree Cyclic Sum)

Track active card values at their original `1`-based positions in a **Fenwick Tree (BIT)** storing `activeSum` (initially `totalSum = N * (N + 1) / 2`), plus current head pointer `cur` (starting at `1`):

For each required card `x = 1..N` located at `target = pos[x]`:
1. Compute the sum of active cards strictly ahead of `cur` clockwise up to (excluding) `target`:
   - If `cur <= target`: `cwCost = rangeSum(cur, target - 1)`.
   - If `cur > target`: `cwCost = rangeSum(cur, N) + rangeSum(1, target - 1)`.
2. Moving counter-clockwise (Op 2) brings `target` and every remaining element outside that arc to the front, which costs exact `totalSum - cwCost`!
3. Add `min(cwCost, totalSum - cwCost)` to `ans`, subtract `x` from `BIT[target]` and `totalSum`, and update `cur = target`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Fenwick Tree Cyclic Sum Simulation** | $O(N \log N)$ | $O(N)$ |
