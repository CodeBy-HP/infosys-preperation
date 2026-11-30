# P58. Maximum Valid Subset of Points (Window L and Modulo K)

**Source:** Sheet 6 — August 1, 2026 Virtual Online Assessment (Morning Batch) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given `N` integer point coordinates `pts[0..N-1]` on a 1D line, a window span `L`, and a positive modulo `K`, find the **maximum number of points** you can choose into a subset `S` such that:
1. All chosen points share the same non-negative remainder modulo `K`: `((p % K) + K) % K` is identical for every `p` in `S`.
2. The span of chosen points does not exceed `L`: $\max(S) - \min(S) \le L$.

---

## Examples

### Example 1
- **Input:** `pts = [1, 2, 4, 7, 10, 13]`, `L = 6`, `K = 3`
- **Output:** `3`
- **Explanation:** Remainders mod `3`:
  - Rem `1`: `[1, 4, 7, 10, 13]`. Any window of span `<= 6` covers at most `3` points (e.g., `[1, 4, 7]` has `7 - 1 = 6 <= 6`).
  - Rem `2`: `[2]`.
  Maximum valid subset size = `3`.

### Example 2
- **Input:** `pts = [-5, -1, 3, 7, 11]`, `L = 8`, `K = 4`
- **Output:** `3`
- **Explanation:** All points share remainder `3` mod `4` (`((-5 % 4) + 4) % 4 = 3`). Sorted `[-5, -1, 3, 7, 11]`: `[ -5, -1, 3 ]` spans `3 - (-5) = 8 <= 8` (`3` points).

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le \text{pts}[i] \le 10^9$, $0 \le L \le 2 \cdot 10^9$, $1 \le K \le 10^9$

---

## Optimal Approach (`O(N log N)` Time, `O(N)` Space)

1. Group coordinates into buckets keyed by positive remainder `((x % K) + K) % K`.
2. Sort each bucket ascending.
3. Slide two pointers `[l..r]` inside each sorted bucket, incrementing `l` while `group[r] - group[l] > L`, and update `ans = max(ans, r - l + 1)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Residue Bucketing + Sort + Two Pointers** | $O(N \log N)$ | $O(N)$ |
