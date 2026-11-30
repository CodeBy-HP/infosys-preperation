# P12. Non-Adjacent Monomino Grid Tiling

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Slot 2) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given an $R \times C$ grid (typically $R = 2$ with $C = N$ columns, or general small $R \le 6$), count the total number of ways to **completely tile the grid** without overlaps using:
1. **$2 \times 1$ Dominoes** (placed horizontally or vertically)
2. **$1 \times 1$ Monominoes** (unit square tiles)

subject to the strict constraint that **no two $1 \times 1$ monominoes may be orthogonally adjacent** (they cannot share a horizontal or vertical edge).

Return the total number of valid tilings modulo $10^9 + 7$.

---

## Examples

### Example 1 ($2 \times N$ Grid)
- **Input:** `R = 2, C = 1` $\to$ **Output:** `1` (1 vertical domino; two monominoes touch vertically).
- **Input:** `R = 2, C = 2` $\to$ **Output:** `2` (2 vertical dominoes or 2 horizontal dominoes).
- **Input:** `R = 2, C = 3` $\to$ **Output:** `5` (3 all-domino tilings + 2 ways placing monominoes at opposite corners `(0,0)` and `(1,2)` or `(1,0)` and `(0,2)`).
- **Input:** `R = 2, C = 4` $\to$ **Output:** `11`.

---

## Constraints

- $1 \le R \le 6$ ($R = 2$ in classic OA slot)
- $1 \le C \le 10^5$
- Output modulo $10^9 + 7$.

---

## Optimal Approach (`O(C * 3^R)` Broken-Profile Column DP)

Sweep column by column from `0` to `C - 1`, encoding the boundary between `col - 1` and `col` as a state pair `(domMask, prevMonoMask)`:
- `domMask`: bitmask of rows in `col` already covered by horizontal dominoes extending from `col - 1`.
- `prevMonoMask`: bitmask of rows in `col - 1` covered by $1 \times 1$ monominoes (preventing a monomino in the same row of `col`).

Using a recursive column filler over rows `r = 0 .. R - 1`, we either:
- Skip `r` if already covered in `domMask` (`prevRowWasMono = false`).
- Place a **vertical domino** covering `(r, r + 1)` if `r + 1 < R` and `r + 1` is also uncovered.
- Place a **horizontal domino** extending into `col + 1` (`nextDomMask |= (1 << r)`).
- Place a **monomino** at `r` if **neither** `prevMonoMask` has bit `r` **nor** `prevRowWasMono` is true!

*(Valid combinations for any valid `(domMask, prevMonoMask)` can even be combined cleanly into `(3^R)` profile states!)*

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Broken-Profile Bitmask DP** | $O(C \cdot 3^R)$ | $O(3^R)$ |
