# P67. Same-Parity First & Last K-Partitions (and Valley-Free Set)

**Source:** Sheet 6 — August 6, 2026 Online OA (DesiQnA Set 18) `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given an integer array `A` of size `N` and an integer `K` ($1 \le K \le N$), count the number of ways modulo $10^9 + 7$ to partition `A` into **exact `K` non-empty contiguous subarrays** such that in **every subarray**, its first and last elements have the **same parity** (`A[l] % 2 == A[r] % 2`).

*(Note: Companion problems in Set 18 included alternating difference completion, valley-free array counting `dp`, and right-inversion permutation counting.)*

---

## Examples

### Example 1
- **Input:** `A = [2, 4, 6]`, `K = 2`
- **Output:** `2`
- **Explanation:** Valid 2-partitions: `[2] | [4, 6]` and `[2, 4] | [6]`.

### Example 2
- **Input:** `A = [2, 3, 4]`, `K = 2`
- **Output:** `0`
- **Explanation:** `[2] | [3, 4]` fails on `(3, 4)`; `[2, 3] | [4]` fails on `(2, 3)`.

### Example 3
- **Input:** `A = [1, 2, 1, 2]`, `K = 2`
- **Output:** `1`
- **Explanation:** Wait: `[1] | [2, 1, 2]` (`1` same as `1`, `2` same as `2`) is valid (`1`); `[1, 2, 1] | [2]` is ALSO valid (`1` same as `1`, `2` same as `2`)! Total = `2`.

---

## Constraints

- $1 \le K \le N \le 5000$
- $0 \le A[i] \le 10^9$

---

## Optimal Approach (`O(N * K)` Prefix-Parity DP)

For each layer `k = 1..K`:
Maintain two accumulators `sumParity[0]` (even) and `sumParity[1]` (odd), tracking the total `dp[k - 1][l - 1]` across all valid start positions `l` whose element parity equals `p`.

Scanning `i = 0..N-1`:
1. Determine predecessor count entering segment start `l = i`: `enter = (i == 0) ? (k == 1 ? 1 : 0) : dpPrev[i - 1]`.
2. Add `enter` to `sumParity[A[i] & 1]`.
3. Every valid segment ending at `i` must start at some `l <= i` sharing parity `A[i] & 1`, so simply set `dpCurr[i] = sumParity[A[i] & 1]`!

Return `dp[K][N - 1]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Layered Running-Parity Sum DP** | $O(N \cdot K)$ | $O(N)$ |
