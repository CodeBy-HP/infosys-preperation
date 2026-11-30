# P91. Minimum Operations to Move 1 via Size-K Subarray Reversals (LeetCode 2612)

**Source:** Sheet 8 — June 15, 2024 & February 28, 2023 Repeated Online Assessment `[Candidate-Verified Full — Verbatim]`

---

## Problem Statement

An array `A` of size `N` (`1`-indexed) contains all `0`s except a single `1` at `1`-based position `P`. You are also given reversal window length `K` and a list of `M` forbidden positions `B[0..M-1]` (`1`-based).

In one operation, you may pick any contiguous subarray of **exact length `K`** (`[l, l + K - 1]` with $1 \le l \le N - K + 1$) and reverse it, provided the target landing position of `1` is not forbidden.

Return an array `ans[1..N]` giving the **minimum number of operations** to place `1` at each `1`-based index `i` (`ans[i] = -1` if `i` is forbidden or unreachable).

---

## Examples

### Example 1
- **Input:** `N = 6, K = 2, P = 1, B = []`
- **Output:** `[0, 1, 2, 3, 4, 5]`

### Example 2
- **Input:** `N = 10, K = 4, P = 3, B = [2, 5, 10]`
- **Output:** `[2, -1, 0, 1, -1, 1, 2, 3, 2, -1]`

---

## Constraints

- $1 \le K \le N \le 10^5$
- $0 \le M < N$, $1 \le P \le N$, $P \notin B$

---

## Optimal Approach (`O(N log N)` Parity-Split Ordered Set BFS)

Reversing `[l, l + K - 1]` maps index `cur` to `next = 2 * l + K - 1 - cur`:
- Over valid starts $l \in [\max(1, \text{cur} - K + 1),\; \min(N - K + 1, \text{cur})]$, reachable destinations `next` form **every integer of the same parity inside `[L_min, R_max]`**:

$$L_{\min} = 2 \cdot \max(1, \text{cur} - K + 1) + K - 1 - \text{cur}$$
$$R_{\max} = 2 \cdot \min(N - K + 1, \text{cur}) + K - 1 - \text{cur}$$

Maintain two ordered `std::set<int>` containers `unvisited[0]` (even indices) and `unvisited[1]` (odd indices), omitting `P` and `B`. Run BFS popping `cur`, finding `unvisited[L_min & 1].lower_bound(L_min)`, visiting and **erasing** every unvisited node `<= R_max` so each index is touched once across the entire search!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Parity-Set BFS** | $O(N \log N)$ | $O(N)$ |
