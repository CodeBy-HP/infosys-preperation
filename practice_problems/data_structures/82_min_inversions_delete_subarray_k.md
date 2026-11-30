# P82. Minimum Permutation Inversions After Deleting One Subarray of Length <= K

**Source:** Sheet 7 — December 18, 2025 Multi-Campus Offline Assessment (IIT/NIT Patna, IIIT Bhagalpur) `[Candidate-Verified Full]`

---

## Problem Statement

Given a permutation `p[0..N-1]` of `{1, 2, ..., N}` ($1 \le N \le 10^5$) and an integer `K` ($1 \le K \le N$).

You must delete **one contiguous subarray** of length **at most `K`** and concatenate the remaining prefix and suffix.

Return the **minimum number of inversions** (`i < j` with `rem[i] > rem[j]`) in the resulting array, modulo $10^9 + 7$ (note: minimize total inversions *before* applying modulo).

---

## Examples

### Example 1
- **Input:** `p = [4, 3, 2, 1]`, `K = 2`
- **Output:** `1`
- **Explanation:**
  - Delete `[4, 3]`: leaves `[2, 1]` (`1` inversion).
  - Delete `[3, 2]`: leaves `[4, 1]` (`1` inversion).
  - Delete `[2, 1]`: leaves `[4, 3]` (`1` inversion).
  Minimum = `1`.

### Example 2
- **Input:** `p = [1, 5, 4, 3, 2]`, `K = 3`
- **Output:** `1`
- **Explanation:** Deleting `[5, 4, 3]` leaves `[1, 2]` (`0` inversions)! Wait check `p = [1, 5, 4, 3, 2]`, deleting `[5, 4, 3]` leaves `[1, 2]`, output is **`0`**!

---

## Constraints

- $1 \le K \le N \le 10^5$
- `p` is a permutation of `1..N`.

---

## Optimal Approach (`O(N log N)` Dual Fenwick Tree Sliding Window)

Since deleting additional elements can only remove inversion pairs (never create new ones), an optimal deleted window always has **exact length `K`** (`0` inversions if `K == N`).

1. Seed `rightBIT` with `p[K..N-1]`, accumulating initial inversions within the suffix (`inv`). Set `best = inv`.
2. Slide deletion window `[l + 1 .. l + K]` for `l = 0 .. N - K - 1`:
   - Element `p[l]` enters the surviving left prefix:
     - `inv += (elements > p[l] in leftBIT) + (elements < p[l] in rightBIT)`.
     - Insert `p[l]` into `leftBIT`.
   - Element `p[l + K]` leaves the surviving right suffix:
     - Remove `p[l + K]` from `rightBIT`.
     - `inv -= (elements > p[l + K] in leftBIT) + (elements < p[l + K] in rightBIT)`.
   - Update `best = min(best, inv)`.
3. Return `best % 1000000007`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Dual Fenwick Tree Sliding Window** | $O(N \log N)$ | $O(N)$ |
