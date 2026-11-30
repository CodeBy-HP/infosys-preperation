# P18. Painting N Planks with Two Colors (A vs. B)

**Source:** Sheet 2 — November 12, 2026 Offline In-Person Assessment `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `N` planks indexed `0..N-1` and an `N x 2` cost matrix `cost[i] = [costA[i], costB[i]]` specifying the cost to paint plank `i` with Color `A` (`0`) or Color `B` (`1`).

Two primary Infosys slot variants share this setup:

### Variant A — Streak-Constrained Minimum Cost (`DP`)
Find the minimum total cost to paint all `N` planks such that **no more than `K` consecutive planks** share the same color.

### Variant B — Budget / Quota Selection (`Greedy`)
Find the minimum total cost to paint **at least `reqA`** (or exact `reqA`) planks with Color `A` and the rest with Color `B`.

---

## Examples

### Example 1 (Variant A: Streak Limit `K = 2`)
- **Input:** `cost = [[1, 100], [1, 100], [1, 100], [2, 10]]`, `K = 2`
- **Output:** `13`
- **Explanation:** Painting planks `0, 1, 2` with `A` violates `K = 2`. Paint `[A, A, B, A]` $\to 1 + 1 + 100 + 2 = 104$ or `[A, B, A, A]` $\to 1 + 100 + 1 + 2 = 104$, or `[B, A, A, B]` $\to 100 + 1 + 1 + 10 = 112$, or wait: `[A, A, B, B]` $= 1 + 1 + 100 + 10 = 112$, better yet `[A, A, A]` is invalid, so `[A, B, A, A]` is `104`, or wait for `[[1, 5], [1, 5], [1, 5], [2, 10]]` (`K=2`) $\to$ `[A, B, A, A]` = `1 + 5 + 1 + 2 = 9` or `[B, A, A, B]` = `17` or `[A, A, B, A]` = `9`.

### Example 2 (Variant B: Exact `reqA = 2` Planks with Color A)
- **Input:** `cost = [[10, 20], [30, 200], [400, 50], [30, 20]]`, `reqA = 2`
- **Output:** `110`
- **Explanation:** Start with all `B` (`20 + 200 + 50 + 20 = 290`). Switching diffs `(costA - costB)` are `[-10, -170, +350, +10]`. Pick the two smallest diffs (`-170`, `-10`): `290 - 170 - 10 = 110`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le K \le N$ (for streak DP, typically $N \cdot K \le 10^6$)
- $0 \le \text{costA}[i], \text{costB}[i] \le 10^9$

---

## Optimal Approach

1. **Variant A (Streak Limit `K`) — `O(N * K)` Time, `O(K)` Space (or `O(N)` with monotonic window):**
   Maintain `dp[color][streak]` for `color` in `{0, 1}` and `streak` in `1..K`:
   - Continuing the same color transitions `streak - 1 -> streak` (`dp_next[c][s] = dp[c][s - 1] + cost[i][c]`).
   - Switching color starts `streak = 1` from `min_s dp[1 - c][s] + cost[i][c]`.
2. **Variant B (Exact `reqA` Color A Planks) — `O(N log N)` Time, `O(N)` Space:**
   Pay `costB[i]` for every plank upfront, then sort `diff[i] = costA[i] - costB[i]` ascending and add the smallest `reqA` deltas (for "at least `reqA`", also include any remaining negative deltas).

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Variant A (Streak DP)** | $O(N \cdot K)$ | $O(K)$ |
| **Variant B (Cost-Diff Greedy)** | $O(N \log N)$ | $O(N)$ |
