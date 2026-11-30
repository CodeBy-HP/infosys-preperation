# P61. Minimum Energy Transfer Across Bounded Channels

**Source:** Sheet 6 — August 1–2, 2026 Virtual Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

You must transfer **exact `N` units of energy** across `K` available transmission channels. Channel `i` (`0 <= i < K`) has:
- Unit capacity `d[i]`: each transfer through channel `i` transmits `d[i]` units of energy.
- Usage limit `cnt[i]`: channel `i` may be used **at most `cnt[i]` times**.
- Per-transfer energy cost `d[i] + 1` (`d[i]` base energy plus `+1` overhead energy per transfer).

Return the **minimum total energy** required to transmit exact `N` units, or `-1` if `N` cannot be formed.

*(Companion Q1 in this August 1–2 slot: **Rotated Array Shift** — given a right-rotated array of size `N` shifted by `K`, find the maximum index displacement of any element relative to its sorted position via HashMap.)*

---

## Examples

### Example 1
- **Input:** `N = 10`, `d = [2, 5, 3]`, `cnt = [2, 2, 1]`
- **Output:** `12`
- **Explanation:** Using channel `1` (`5`) twice transfers `5 + 5 = 10` units in `2` transfers, costing `10 + 2 * 1 = 12` (whereas `5 + 3 + 2` uses `3` transfers costing `13`).

### Example 2
- **Input:** `N = 7`, `d = [2, 4]`, `cnt = [3, 3]`
- **Output:** `-1`
- **Explanation:** Only even energy sums are achievable.

---

## Constraints

- $1 \le N \le 10^4$, $1 \le K \le 1000$
- $1 \le d[i] \le N$, $1 \le \text{cnt}[i] \le 10^4$

---

## Optimal Approach (`O(N * sum(log cnt[i]))` Binary Splitting Bounded Knapsack)

1. For each channel `i`, decompose `cnt[i]` into powers of two bundles `(1, 2, 4, ..., remainder)` in $O(\log \text{cnt}[i])$ items.
2. Each bundle of size `mult` transfers `weight = mult * d[i]` energy units at cost `energyCost = mult * (d[i] + 1)`.
3. Run standard `0/1` knapsack minimization over `dp[0..N]` in reverse capacity order `w = N..weight`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Binary-Split Bounded Knapsack** | $O\big(N \cdot \sum \log(\text{cnt}[i])\big)$ | $O(N)$ |
