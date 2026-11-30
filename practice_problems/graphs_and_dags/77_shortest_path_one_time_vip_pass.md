# P77. Shortest Path with Optional One-Time VIP Pass

**Source:** Sheet 7 — July 2026 Online / On-Campus OA (Hard Q4) `[Candidate-Verified Full]`

---

## Problem Statement

You are given an undirected connected (or arbitrary) graph with `N` cities (`0..N-1`), edge list `edges`, visiting cost `cost[i] >= 0` for each city `i` (including both `src` and `dst`), source `src`, and destination `dst`.

You also possess an **optional one-time VIP Pass**:
- Invoking the VIP pass at city `u` reduces `u`'s visiting cost to `0`,
- **Doubles** (`2 * cost[v]`) the visiting cost of the **immediately next** city `v` visited along the path,
- After which normal visiting costs resume for all remaining cities (`s -> ... -> u (0) -> v (2*cost[v]) -> ... -> dst`).
*(Note: Some exam slots disallow activating VIP pass directly on `dst` so the doubling penalty cannot be skipped; both modes are parameterized cleanly in the solution.)*

Return the **minimum total path cost** from `src` to `dst`, or `-1` if `dst` is unreachable.

---

## Examples

### Example 1
- **Input:** `N = 4`, `edges = [[0, 1], [1, 2], [2, 3]]`, `cost = [10, 2, 10, 3]`, `src = 0`, `dst = 3`
- **Output:** `10`
- **Explanation:** Use VIP on `src = 0` (`cost = 0`), move to `1` (`2 * 2 = 4`), move to `2`? No (`+10` = `17`), better: pay `10` at `0`? Wait normal `0 -> 1 -> 2 -> 3` = `10 + 2 + 10 + 3 = 25`.
  - If VIP used on `0`: `0 + 2*2 + 10 + 3 = 17`.
  - If VIP used on `2`: pay `0` (`10`), `1` (`2`), `2` (VIP `0`), `3` (`2 * 3 = 6`) $\implies 10 + 2 + 0 + 6 = 18`.
  - Minimum = `17`!

### Example 2
- **Input:** `N = 3`, `edges = [[0, 1], [1, 2]]`, `cost = [5, 100, 1]`, `src = 0`, `dst = 2`
- **Output:** `8`
- **Explanation:** Pay `5` at `0`, use VIP on `1` (`cost 0`), pay `2 * 1 = 2` at `2` $\implies 5 + 0 + 2 = 7`!

---

## Constraints

- $1 \le N \le 10^5$, $0 \le E \le 2 \cdot 10^5$
- $0 \le \text{cost}[i] \le 10^9$

---

## Optimal Approach (`O((V + E) log V)` 3-State Dijkstra)

Model each city `u` with three pass states:
- `0`: VIP unused so far.
- `1`: VIP invoked right at `u` (`u` cost `0`, next step must pay `2 * cost[v]` and go to state `2`).
- `2`: VIP already completely spent (normal `cost[v]` henceforth).

Run Dijkstra starting with `(src, 0)` at cost `cost[src]`, and `(src, 1)` at cost `0` (provided `src != dst || allowVipOnDest`). Answer is `min(dist[dst][0], dist[dst][2], allowVipOnDest ? dist[dst][1] : INF)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **3-State Dijkstra** | $O((V + E) \log V)$ | $O(V + E)$ |
