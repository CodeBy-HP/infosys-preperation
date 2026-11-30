# P5. Watching TV Shows with Minimum Cool-Down Gap

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Hyderabad KLU) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given `N` sequential TV shows with enjoyment scores `arr[0..N-1]`, an optional maximum limit of at most `K` shows (`-1` or `N` if unlimited), and a mandatory cool-down gap `D`.

Watching show `i` forces you to skip the next `D` shows — the earliest next show you can watch is **`i + D + 1`**.

Return the **maximum possible total enjoyment**.

---

## Examples

### Example 1
- **Input:** `N = 5`, `arr = [10, 20, 30, 40, 50]`, `D = 2`, `K = 2`
- **Output:** `70`
- **Explanation:** Watch show `1` (`20`), skip shows `2` and `3`, and watch show `4` (`50`). Total = $20 + 50 = 70$.

### Example 2 (Unlimited `K`)
- **Input:** `arr = [5, 1, 1, 5]`, `D = 2`
- **Output:** `10`
- **Explanation:** Watch index `0` (`5`), skip `1, 2`, watch index `3` (`5`).

---

## Constraints

- $1 \le N \le 10^5$ (Unlimited `K`), or $1 \le N \cdot K \le 10^6$ (Bounded `K`)
- $0 \le D \le N$
- $-10^9 \le \text{arr}[i] \le 10^9$

---

## Optimal Approach (`O(N * K)` or `O(N)`)

1. **Unlimited `K` (`O(N)` Time):**
   $$dp[i] = \max\Big(dp[i - 1], \ \max(0LL, dp[i - D - 1]) + \text{arr}[i]\Big)$$
2. **At Most `K` Shows (`O(N * K)` Time, `O(N)` Rolling Space):**
   For each count $j \in [1, K]$:
   $$dp_j[i] = \max\Big(dp_j[i - 1], \ \text{arr}[i] + dp_{j-1}[i - D - 1]\Big)$$

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Unlimited Shows `K`** | $O(N)$ | $O(N)$ (or $O(D)$ circular) |
| **Bounded at most `K` Shows** | $O(N \cdot K)$ | $O(N)$ |
