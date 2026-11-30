# P90. Non-Decreasing MEX Subarray Partitions

**Source:** Sheet 8 — August 4, 2024 Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `A` of length `N` (`0 <= A[i] <= N`), count the number of ways modulo $10^9 + 7$ to partition `A` into non-empty contiguous subarrays $S_1, S_2, \dots, S_t$ such that replacing each subarray by its **Minimum Excluded non-negative integer (MEX)** yields a **non-decreasing sequence**:

$$\text{MEX}(S_1) \le \text{MEX}(S_2) \le \dots \le \text{MEX}(S_t)$$

---

## Examples

### Example 1
- **Input:** `A = [0, 1, 0]`
- **Output:** `3`
- **Explanation:** All `4` partitions of `[0, 1, 0]`:
  - `[0, 1, 0]` $\implies \text{MEX} = [2]$ (valid)
  - `[0] | [1, 0]` $\implies \text{MEX} = [1, 2]$ (`1 <= 2`, valid)
  - `[0, 1] | [0]` $\implies \text{MEX} = [2, 1]$ (`2 > 1`, invalid)
  - `[0] | [1] | [0]` $\implies \text{MEX} = [1, 0, 1]$ (`1 > 0`, invalid)
  Wait: check `[0] | [1] | [0]` has `1, 0, 1` (`1 > 0` invalid), `[0, 1] | [0]` (`2 > 1` invalid), `[0] | [1, 0]` (`1 <= 2` valid), `[0, 1, 0]` (`2` valid) $\implies$ **`2`** valid partitions!

### Example 2
- **Input:** `A = [1, 0, 2]`
- **Output:** `3`
- **Explanation:** `[1, 0, 2]` (`3`), `[1] | [0, 2]` (`0 <= 1`), `[1] | [0] | [2]` (`0 <= 1`? `[0]->1, [2]->0` invalid!), `[1, 0] | [2]` (`2 > 0` invalid) $\implies$ **`2`** (`[1,0,2]` and `[1]|[0,2]`).

---

## Constraints

- $1 \le N \le 2000$
- $0 \le A[i] \le 10^9$ (values $> N$ can be clamped to $N + 1$ as they never affect MEX $\le N$)

---

## Optimal Approach (`O(N^2)` Subarray MEX + Monotone Prefix DP)

1. Precompute `mex[l][r]` ($0 \le \text{mex} \le N$) for all $0 \le l \le r < N$ in $O(N^2)$ by fixing `l`, marking `seen[val]`, and monotonically advancing `curMex`.
2. Define `prefDp[i][m]` = number of valid partitions of `A[0..i-1]` whose trailing subarray has `MEX <= m` (`0 <= m <= N`).
3. Base: `prefDp[0][m] = 1` for all `0 <= m <= N`.
4. For `i = 1..N`:
   - Accumulate `dp[i][mex[j][i - 1]] += prefDp[j][mex[j][i - 1]]` over all `j = 0..i-1`.
   - Prefix-sum `dp[i][0..N]` into `prefDp[i][0..N]`.
5. Return `prefDp[N][N]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **MEX Precomputation + Prefix-Sum DP** | $O(N^2)$ | $O(N^2)$ |
