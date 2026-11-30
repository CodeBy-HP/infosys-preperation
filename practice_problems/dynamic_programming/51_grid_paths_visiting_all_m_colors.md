# P51. N×N Grid Paths Visiting All M Colors

**Source:** Sheet 5 — August 31, 2026 On-Campus OA (Slot 2 — Complex Q4) `[Candidate-Verified Full]`

---

## Problem Statement

Given an `N x N` grid and `m` distinct colors (`0..m-1`), each cell `(r, c)` is either:
- Blocked (`cellMask[r][c] == -1`), or
- Unblocked and containing a bitmask `cellMask[r][c]` in `[0, 2^m - 1]` representing which colors sit on `(r, c)`.

Starting at `(0, 0)`, move only **Right** `(r, c + 1)` or **Down** `(r + 1, c)` avoiding blocked cells to reach `(N - 1, N - 1)`.

Count the number of valid paths modulo $10^9 + 7$ that visit **every single one of the `m` colors at least once**.

---

## Examples

### Example 1
- **Input:** `N = 2`, `m = 2`, `cellMask = [[1 (color 0), 2 (color 1)], [0 (none), 0 (none)]]`
- **Output:** `1`
- **Explanation:** There are two grid paths from `(0,0)` to `(1,1)`:
  - `(0,0) -> (0,1) -> (1,1)` visits colors `{0, 1}` $\to$ valid!
  - `(0,0) -> (1,0) -> (1,1)` visits only color `{0}` $\to$ invalid.

### Example 2
- **Input:** `N = 2`, `m = 2`, `cellMask = [[1, -1], [2, 0]]`
- **Output:** `1`
- **Explanation:** Only path `(0,0) -> (1,0) -> (1,1)` is unblocked and collects `{0, 1}`.

---

## Constraints

- $1 \le N \le 100$
- $1 \le m \le 13$ ($2^m \le 8192$)

---

## Optimal Approach (`O(2^m * N^2)` Time, `O(N)` Space — Inclusion-Exclusion)

Tracking visited colors in the grid DP directly requires $O(2^m \cdot N^2)$ states and memory, **but computing paths with forbidden colors needs only a `1D` row DP per mask** (`O(N)` space, super cache-friendly)!

Let $F(\text{forb})$ be the number of Right/Down paths from `(0, 0)` to `(N - 1, N - 1)` whose cells never touch any color bit in `forb` (i.e., treat any cell `(r, c)` with `(cellMask[r][c] & forb) != 0` as blocked).

By **Inclusion-Exclusion**, the exact number of paths covering all `m` colors is:

$$\sum_{\text{forb}=0}^{2^m - 1} (-1)^{\text{popcount}(\text{forb})} \cdot F(\text{forb}) \pmod{10^9 + 7}$$

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Inclusion-Exclusion + 1D Grid DP** | $O(2^m \cdot N^2)$ | $O(N)$ |
