# P69. Perfect Combinations (`(A[i] & A[j]) == 0` and `(A[i] | A[j]) % 3 == 0`)

**Source:** Sheet 6 — July 2026 On-Campus OA (HackWithInfy — Complex Q4) `[Candidate-Verified Full]`

---

## Problem Statement

Given a non-negative integer array `A` of size `N` (`0 <= A[i] < 2^B`), count the number of unordered index pairs `(i, j)` ($0 \le i < j < N$) satisfying **both** conditions:
1. `(A[i] & A[j]) == 0`
2. `(A[i] | A[j]) % 3 == 0`

*(Companion Q2 in this July 2026 set: **Number Construction** — count length-`N` arrays in `1..K` with `a[i + 1] = 2 * a[i]`.)*

---

## Examples

### Example 1
- **Input:** `A = [1, 2, 4]`
- **Output:** `2`
- **Explanation:**
  - `(1, 2)`: `1 & 2 == 0`, `(1 | 2) = 3 % 3 == 0` $\to$ valid!
  - `(1, 4)`: `1 & 4 == 0`, `(1 | 4) = 5 % 3 != 0`.
  - `(2, 4)`: `2 & 4 == 0`, `(2 | 4) = 6 % 3 == 0` $\to$ valid!
  Total = `2` pairs.

### Example 2
- **Input:** `A = [0, 3, 0]`
- **Output:** `3`
- **Explanation:** Every pair among `{0, 3, 0}` has bitwise AND `0` and bitwise OR `0` or `3` (`% 3 == 0`).

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le A[i] < 2^{20}$ (`B <= 20`)

---

## Optimal Approach (`O(B * 2^B)` Sum Over Subsets (SOS) DP)

Notice `x & y == 0` implies `x` and `y` share zero binary bits, so there are no binary carries when adding:

$$x \mid y = x + y$$

Therefore, given `x = A[i]`:
1. `y` must be a submask of `ALL_ONES ^ x` (`(x & y) == 0`), and
2. `y % 3` must equal `(3 - (x % 3)) % 3` (`(x + y) % 3 == 0`).

Build three SOS DP tables `cnt[rem][mask]` (`rem` in `{0, 1, 2}`) storing the frequency of elements `y` with `y % 3 == rem` whose set bits are a subset of `mask`. Then sum `cnt[(3 - A[i] % 3) % 3][ALL_ONES ^ A[i]]`, subtract self-pairs whenever `A[i] == 0`, and divide by `2`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **3-Remainder SOS DP** | $O(N + B \cdot 2^B)$ | $O(2^B)$ |
