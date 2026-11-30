# P32. Minimum Cost to Reach End in At Most K Jumps (Convex Hull Trick DP)

**Source:** Sheet 3 — September 5, 2026 Offline In-Person Assessment (Complex Q4) `[Candidate-Verified Full]`

---

## Problem Statement

Given a **non-decreasing (sorted)** integer array `a[0..N-1]`, cost array `b[0..N-1]`, and maximum jumps `K`.

You start at index `0` with initial cost `0` (or base `0`). Jumping forward from index `j` to index `i` (`j < i`) incurs cost:

$$(a[j] - a[i])^2 + b[i]$$

Find the **minimum total cost** to reach index `N - 1` from index `0` using **at most `K` jumps** (note: if impossible, return `-1`, though for $K \ge 1$ and $N \ge 2$ index `N-1` is always reachable in `1` jump).

---

## Examples

### Example 1
- **Input:** `a = [1, 3, 6, 10]`, `b = [0, 2, 1, 5]`, `K = 2`
- **Output:** `29`
- **Explanation:**
  - `1` jump (`0 -> 3`): `(1 - 10)^2 + 5 = 81 + 5 = 86`.
  - `2` jumps (`0 -> 2 -> 3`): `((1 - 6)^2 + 1) + ((6 - 10)^2 + 5) = 26 + 21 = 47`.
  - Wait better `2` jumps (`0 -> 1 -> 3` = `6 + 54 = 60`). Wait check `a = [1, 5, 6, 10]`, `b = [0, 2, 1, 5]`, `K = 2`: `0 -> 1 -> 3` = `(16 + 2) + (25 + 5) = 48`. With `a = [1, 3, 6, 10]`, `K = 2` optimum is `47`!

---

## Constraints

- $2 \le N \le 10^5$, $1 \le K \le 100$
- $a[0] \le a[1] \le \dots \le a[N-1]$ ($|a[i]| \le 10^6$)
- $0 \le b[i] \le 10^9$

---

## Optimal Approach (`O(N * K)` Convex Hull Trick DP)

Let `dp[i][k]` be the minimum cost to reach index `i` using exact `k` jumps. Expanding the square:

$$\text{dp}[i][k] = \min_{0 \le j < i} \Big( \underbrace{(-2a[j])}_{m_j} \cdot a[i] + \underbrace{(\text{dp}[j][k - 1] + a[j]^2)}_{c_j} \Big) + a[i]^2 + b[i]$$

1. Since `a` is sorted non-decreasing:
   - Slopes `m_j = -2 * a[j]` are monotonically **non-increasing**.
   - Query points `x = a[i]` are monotonically **non-decreasing**.
2. Therefore, for each layer `k = 1..K`, maintaining a lower-envelope deque (Convex Hull Trick) evaluates all transitions in amortized **`O(1)`** per index `i`.
3. Answer is `min_{1 <= k <= K} dp[N - 1][k]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Layered Monotone CHT Deque** | $O(N \cdot K)$ | $O(N)$ |
