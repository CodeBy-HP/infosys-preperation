# P62. Maximum Profit with K Modulo-Aligned Intervals

**Source:** Sheet 6 — August 1–2, 2026 Virtual Online Assessment (Hard Q3) `[Candidate-Verified Full]`

---

## Problem Statement

Given `N` intervals `[start[i], end[i]]` with profit `profit[i]`, along with integers `K` and `M`.

Select **at most `K` non-overlapping intervals** maximizing total profit such that for every consecutive pair of chosen intervals (`prev` followed by `curr`):
1. `start[curr] >= end[prev]` (non-overlapping), and
2. `(start[curr] - end[prev]) % M == 0` (equivalently `start[curr] % M == end[prev] % M`).

---

## Examples

### Example 1
- **Input:** `intervals = [[1, 3, 10], [5, 7, 20], [4, 8, 50], [9, 10, 30]]`, `K = 3`, `M = 2`
- **Output:** `60`
- **Explanation:**
  - Choosing `[1, 3, 10]` (ends at `3`, mod `2` = `1`) $\to$ `[5, 7, 20]` (`(5 - 3) % 2 == 0`, ends at `7` mod `2 = 1`) $\to$ `[9, 10, 30]` (`(9 - 7) % 2 == 0`) gives `10 + 20 + 30 = 60`.
  - Notice `[4, 8, 50]` cannot follow `[1, 3, 10]` because `(4 - 3) % 2 == 1 != 0`.

---

## Constraints

- $1 \le N \le 5000$, $1 \le K \le N$
- $0 \le \text{start}[i] \le \text{end}[i] \le 10^9$
- $1 \le M \le 10^9$, $0 \le \text{profit}[i] \le 10^9$

---

## Optimal Approach (`O(N * K log N)`)

1. Sort all `N` intervals ascending by `end[i]`.
2. Process layer by layer `k = 1..K`:
   - Maintain per-residue buckets `bucketEnds[rem]` and `bucketPrefMax[rem]` keyed by `end % M` (`unordered_map<int, vector<long long>>`).
   - Scanning intervals `i = 0..N-1` in sorted `end` order:
     - Look up residue `rem = ((start[i] % M) + M) % M` for `k > 1`.
     - Binary search (`upper_bound`) in `bucketEnds[rem]` for `end <= start[i]` to fetch the best `(k - 1)`-interval DP state in `O(log N)`.
     - Push `dp[i]` into bucket `end[i] % M` maintaining its monotonic prefix maximum.
3. Return the global maximum across all layers `1..K`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **End-Sort + Residue-Bucket Binary Search DP** | $O(N \cdot K \log N)$ | $O(N)$ |
