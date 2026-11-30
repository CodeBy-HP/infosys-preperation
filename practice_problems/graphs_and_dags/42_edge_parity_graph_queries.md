# P42. Edge Parity Graph Queries

**Source:** Sheet 4 — July 26, 2026 Offline In-Person Round 2 (Galgotias University, Noida) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given an undirected graph initially containing `N` isolated vertices (`0..N-1`). Edges `edges[0..M-1]` are added sequentially over timestamps `1, 2, ..., M`, where edge `t` (`1`-indexed) connects `(u_t, v_t)`.

Answer `Q` queries of the form `(u, v, P)` where `P` in `{0, 1}`: find the **earliest timestamp `t`** (`0 <= t <= M`) at which there exists a **walk** from `u` to `v` whose total number of edges modulo `2` equals `P` (note: self-walks of length `0` exist at timestamp `0` for `u == v` and `P == 0`). Return `-1` if no such walk ever exists.

*(Companion Q1–Q3 in this July 26 set: Digit Sum Frequencies, Constrained String Generation via state-machine DP, and K-Segment Partition Cost via Monotonic Queue / Segment Tree DP.)*

---

## Examples

### Example 1
- **Input:** `N = 3`, `edges = [[0, 1], [1, 2], [0, 2]]`, `queries = [[0, 2, 0], [0, 2, 1], [0, 0, 1]]`
- **Output:** `[2, 3, -1... wait check 0->1->2->0 triangle!]`
- **Trace:**
  - `t = 1`: edge `(0, 1)` added.
  - `t = 2`: edge `(1, 2)` added $\to$ walk `0-1-2` has length `2` (`P = 0`), so `(0, 2, 0)` becomes reachable at **`t = 2`**.
  - `t = 3`: edge `(0, 2)` added $\to$ odd-cycle `(0,1,2)` exists! Direct edge `0-2` answers `(0, 2, 1)` at **`t = 3`**, and walk `0-1-2-0` (length `3`) answers `(0, 0, 1)` at **`t = 3`**.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le M, Q \le 10^5$
- $0 \le u, v < N$, $P \in \{0, 1\}$

---

## Optimal Approach (`O((N + M + Q) log N)` Kruskal Reconstruction Tree + Bipartite DSU)

Split each vertex `u` into two parity states: `(u, 0)` (node `2*u`, reached in an even number of edges) and `(u, 1)` (node `2*u + 1`, reached in an odd number of edges).

Adding undirected edge `(u, v)` at timestamp `t` connects `(u, 0) <-> (v, 1)` and `(u, 1) <-> (v, 0)` with weight `t`.

Build a **Kruskal Reconstruction Tree (Reachability Tree)** over these `2N` parity nodes:
1. Initialize DSU root node ID `rep[x] = x` (`val[x] = 0`) for `0 <= x < 2N`.
2. When adding `(a, b)` at timestamp `t` (if `find(a) != find(b)`), allocate a new internal tree node `w` with `val[w] = t`, attach `rep[rootA]` and `rep[rootB]` as children of `w`, and merge them under `rep = w`.
3. Build Binary Lifting `up[k][node]` and `depth[node]` on the forest.
4. For query `(u, v, P)`:
   - If `u == v && P == 0`, answer is `0`.
   - Start at `A = 2*u`, `B = 2*v + P`. If `find(A) != find(B)`, return `-1`.
   - Otherwise, `val[LCA(A, B)]` is the exact earliest timestamp `t`!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Bipartite Kruskal Reconstruction Tree + LCA** | $O((N + M + Q) \log N)$ | $O((N + M) \log N)$ |
