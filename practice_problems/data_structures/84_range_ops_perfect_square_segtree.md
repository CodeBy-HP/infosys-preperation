# P84. Range Add / Assign / Sum with Periodic Perfect-Square Checkpoint Sums

**Source:** Sheet 7 — Late 2025 On-Campus OA (Slot 2 — Hard Q3) `[Candidate-Verified Full]`

---

## Problem Statement

On a `1`-indexed zero-initialized array `A[1..N]`, process `Q` sequential operations modulo $10^9 + 7$:
- `Type 1 (Add, l, r, v)`: add `v` to every `A[i]` for `l <= i <= r`.
- `Type 2 (Assign, l, r, p)`: set `A[i] = p` for every `l <= i <= r`.
- `Type 3 (Sum, l, r)`: query $\sum_{i=l}^{r} A[i]$ and add it to `total`.

Additionally, **after every `K` queries** (at query numbers `K, 2K, 3K, ...`), add to `total` the current sum of elements located at **perfect-square indices** (`1, 4, 9, 16, ... <= N`).

Return the final accumulated `total % (10^9 + 7)`.

---

## Examples

### Example 1
- **Input:** `N = 5`, `K = 2`, queries = `[(Add, 1, 4, 3), (Sum, 1, 2), (Assign, 4, 5, 10), (Sum, 1, 5)]`
- **Output:** `52`
- **Explanation:**
  - Initially `[0, 0, 0, 0, 0]`, square indices are `{1, 4}`.
  - Query 1 (`Add 1..4 += 3`): `[3, 3, 3, 3, 0]`.
  - Query 2 (`Sum 1..2`): adds `6` (`total = 6`). Query #2 is divisible by `K = 2` $\implies$ add `A[1] + A[4] = 3 + 3 = 6` (`total = 12`).
  - Query 3 (`Assign 4..5 = 10`): `[3, 3, 3, 10, 10]`.
  - Query 4 (`Sum 1..5`): adds `3+3+3+10+10 = 29` (`total = 41`). Query #4 is divisible by `K = 2` $\implies$ add `A[1] + A[4] = 3 + 10 = 13` (`total = 54`).

---

## Constraints

- $1 \le N, Q \le 10^5$, $1 \le K \le Q$
- $0 \le v, p \le 10^9$

---

## Optimal Approach (`O((N + Q) log N)` Lazy Segment Tree with Square-Index Tracking)

In each Lazy Segment Tree node covering `[L..R]`, maintain:
- `sum`: total sum across `[L..R]`.
- `sqSum`: sum of elements at perfect-square positions inside `[L..R]`.
- `sqCnt`: static count of perfect-square positions inside `[L..R]`.
- Lazy tags: `(hasAssign, lazyAssign, lazyAdd)`.

Order of lazy composition: applying `Assign(p)` clears any queued `lazyAdd` and sets `sum = p * len`, `sqSum = p * sqCnt`; applying `Add(v)` updates `sum += v * len`, `sqSum += v * sqCnt`. Every `K`-th query simply reads `root.sqSum` in **`O(1)`**!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Dual-Tag Lazy Segment Tree** | $O((N + Q) \log N)$ | $O(N)$ |
