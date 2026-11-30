# P7. Planting Saplings or Seeds in Capacity-Bounded Pots

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

You are given two integer arrays `seeds` (length `N`) and `pots` (length `M`).
A seed of size `r` fits inside a pot of capacity `p` if and only if:
$$r \le p < 2r$$
*(Note: Some test-day variants use non-strict $r \le p \le 2r$; both are supported via a flag.)*

Each pot can hold **at most one seed**, and each seed can be planted in at most one pot.

Return the **maximum number of seeds** that can be planted.

---

## Examples

### Example 1 (Strict `< 2r`)
- **Input:** `seeds = [2, 3, 4]`, `pots = [3, 5, 8]`
- **Output:** `2`
- **Explanation:**
  - Seed `2` fits in pot `3` ($2 \le 3 < 4$).
  - Seed `3` fits in pot `5` ($3 \le 5 < 6$).
  - Seed `4` cannot fit in pot `8` under strict `< 2r` ($8 \not< 8$).
  - Total = `2` (or `3` if non-strict `<= 2r`).

---

## Constraints

- $1 \le N, M \le 10^5$
- $1 \le \text{seeds}[i], \text{pots}[j] \le 10^9$

---

## Optimal Approach (`O(N log N + M log M)`)

Sort both `seeds` and `pots` ascending and sweep two pointers `(i, j)`:
1. If `pots[j] < seeds[i]`: pot `j` is too small for `seeds[i]` and every larger seed $\implies$ skip pot (`j++`).
2. Else if `pots[j] >= 2 * seeds[i]` (under strict `< 2r`): `seeds[i]` is too small for pot `j` and every larger pot $\implies$ skip seed (`i++`).
3. Otherwise (`seeds[i] <= pots[j] < 2 * seeds[i]`): greedily match `(i, j)` (`count++`, `i++`, `j++`).

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sorting + Greedy Two Pointers** | $O(N \log N + M \log M)$ | $O(1)$ auxiliary |
