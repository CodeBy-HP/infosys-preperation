# P46. 2D Centroid and Transaction States Maximum Score Sequence

**Source:** Sheet 4 — January 19, 2026 On-Campus Assessment (SP L3 Candidate) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You are given `N` transaction checkpoints indexed `0..N-1`. Checkpoint `i` lies at 2D integer coordinates `(x[i], y[i])` and yields a base transaction reward `reward[i]`.

Let the centroid `(cx, cy)` be computed from the active checkpoint coordinates (using scaled integer arithmetic `cx_sum = sum(x)`, `cy_sum = sum(y)` to avoid floating-point drift, or given centroid coordinates `(cx, cy)`). Each checkpoint `i` also carries a centroid alignment bonus computed from `(cx, cy)` (e.g., `nodeScore[i] = reward[i] - weight * distSq(i, centroid)` or `+ distManhattan(i, centroid)`).

Directed valid state transitions `(u -> v, transBonus)` form a **Directed Acyclic Graph (DAG)** of allowable transaction sequences from start state `0` (with optional transaction state flags `state` in `{0..S-1}`).

Find the **maximum total score** of any valid transition path ending at any reachable state (or target state `N - 1`).

---

## Examples

### Example 1
- **Input:** `N = 4`, coords `[(0, 0), (2, 0), (2, 2), (4, 2)]`, `reward = [10, 8, 12, 15]`, transitions `[(0 -> 1, -2), (0 -> 2, -5), (1 -> 3, -3), (2 -> 3, -1)]`
- **Output:** `38`
- **Explanation:** Precompute node scores using centroid alignment terms, then evaluate longest path on the state DAG via Kahn's topological sweep (`0 -> 2 -> 3` vs `0 -> 1 -> 3`).

---

## Constraints

- $1 \le N \le 10^5$, $0 \le E \le 2 \cdot 10^5$
- $|x[i]|, |y[i]|, |\text{reward}[i]| \le 10^6$

---

## Optimal Approach (`O(V + E)` Geometry Precompute + DAG Topological DP)

1. **Precompute Centroid Terms (`O(N)`):** Compute centroid sums `sumX = sum(x)` and `sumY = sum(y)` (using integer arithmetic `(N * x[i] - sumX)^2 + (N * y[i] - sumY)^2` when exact comparisons or scaled penalties are required, avoiding floating-point precision errors).
2. **State-Space DAG DP (`O(V + E)`):** Run Kahn's BFS topological sort from reachable start state(s), relaxing:

   $$\text{dp}[v] = \max(\text{dp}[v],\; \text{dp}[u] + \text{transCost}(u, v) + \text{nodeScore}[v])$$

   across all outgoing edges `(u -> v)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Centroid Precompute + Topological DAG DP** | $O(V + E)$ | $O(V + E)$ |
