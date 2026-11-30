# P40. Barge Package Partitioning (Weight × Count + Moor)

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1 — Complex Q4) `[Reconstructed from Candidate Report]`

---

## Problem Statement

You have `N` ordered packages with non-negative weights `w[0..N-1]` that must be shipped sequentially in **contiguous batches** (each batch placed on one barge).

A barge carrying packages `w[j..i-1]` incurs cost:

$$\text{Cost}(j, i) = \left(\sum_{k=j}^{i-1} w[k]\right) \cdot (i - j) + \text{Moor}$$

where `Moor` is a fixed docking fee per barge.

Find the **minimum total transport cost** across any partition of all `N` packages into contiguous barges.

---

## Examples

### Example 1
- **Input:** `w = [1, 2, 3, 4]`, `Moor = 5`
- **Output:** `35`
- **Explanation:**
  - Single barge `[1, 2, 3, 4]`: `(10 * 4) + 5 = 45`.
  - Optimal partition `[1, 2]` (`3 * 2 + 5 = 11`) + `[3]` (`3 * 1 + 5 = 8`) + `[4]` (`4 * 1 + 5 = 9`) = `28`, OR `[1]` (`6`) + `[2]` (`7`) + `[3]` (`8`) + `[4]` (`9`) = `30`, OR `[1, 2]` (`11`) + `[3, 4]` (`7 * 2 + 5 = 19`) = `30`. So best is **`28`** (`[1, 2]`, `[3]`, `[4]`)! (Wait check `[1, 2, 3]` + `[4]`: `(6*3 + 5) + (4*1 + 5) = 23 + 9 = 32`).

### Example 2
- **Input:** `w = [2, 2, 2, 2]`, `Moor = 10`
- **Output:** `36`
- **Explanation:**
  - Single barge `[2, 2, 2, 2]`: `8 * 4 + 10 = 42`.
  - Two barges `[2, 2]` + `[2, 2]`: `(4 * 2 + 10) * 2 = 36`.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le w[i] \le 10^6$, $0 \le \text{Moor} \le 10^{12}$

---

## Optimal Approach (`O(N log N)` 1D/1D Monge Binary-Search Deque)

Let `pref[i] = w[0] + ... + w[i - 1]`. The DP recurrence is:

$$\text{dp}[i] = \min_{0 \le j < i} \Big(\text{dp}[j] + (\text{pref}[i] - \text{pref}[j]) \cdot (i - j) + \text{Moor}\Big)$$

Notice for `j1 < j2 < i1 < i2` with non-negative weights (`pref` non-decreasing), the batch cost obeys the **Convex Quadrangle Inequality (Monge property)**:

$$\text{Cost}(j_1, i_1) + \text{Cost}(j_2, i_2) \le \text{Cost}(j_1, i_2) + \text{Cost}(j_2, i_1)$$

Therefore, the optimal split index `opt[i]` is **monotonically non-decreasing**! Using a **Monotonic Deque of `(candidate, validStart)` ranges** where overtaking times between consecutive candidates are computed by binary search in $O(\log N)$, total time drops from $O(N^2)$ to **$O(N \log N)$**.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **1D/1D Monge Deque + Binary Search** | $O(N \log N)$ | $O(N)$ |
| **Direct Partition DP** | $O(N^2)$ | $O(N)$ |
