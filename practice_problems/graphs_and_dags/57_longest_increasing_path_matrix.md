# P57. Longest Strictly Increasing Path in N×M Matrix

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Slot 1) `[Candidate-Verified Full]`

---

## Problem Statement

Given an `N x M` integer matrix `grid`, find the length of the **longest strictly increasing path** moving 4-directionally (`up`, `down`, `left`, `right`). From each cell `(r, c)`, you may step to an adjacent cell `(nr, nc)` only if `grid[nr][nc] > grid[r][c]`.

---

## Examples

### Example 1
- **Input:** `grid = [[9, 9, 4], [6, 6, 8], [2, 1, 1]]`
- **Output:** `4`
- **Explanation:** Longest strictly increasing path is `[1, 2, 6, 9]`.

### Example 2
- **Input:** `grid = [[3, 4, 5], [3, 2, 6], [2, 2, 1]]`
- **Output:** `4`
- **Explanation:** Path `[3, 4, 5, 6]`.

---

## Constraints

- $1 \le N, M \le 200$
- $0 \le \text{grid}[i][j] \le 2^{31} - 1$

---

## Optimal Approach (`O(N * M)` Memoized DFS / DAG Longest Path)

Because transitions require strict value inequality (`grid[nr][nc] > grid[r][c]`), edges form a **Directed Acyclic Graph (DAG)**.
Run memoized DFS `dfs(r, c) = 1 + max(dfs(nr, nc))` over valid strictly greater neighbors, caching `memo[r][c]`. Each cell is evaluated once in `O(NM)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Memoized DFS on Implicit DAG** | $O(N \cdot M)$ | $O(N \cdot M)$ |
