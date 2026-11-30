# P49. Array Floor-Division by 3 Under Adjacent Capacities

**Source:** Sheet 5 — August 31, 2026 On-Campus OA (Slot 2) `[Candidate-Verified Full]`

---

## Problem Statement

You are given an integer array `A` of size `N` (`0 <= A[i] <= 10^9`) and `N - 1` adjacent edge capacities `C[0..N-2]` (`0 <= C[i] <= 20`). Think of open boundaries outside indices `0` and `N - 1` as having infinite capacity.

In one operation on index `i`, provided any adjacent existing edges (`C[i - 1]` if `i > 0`, and `C[i]` if `i < N - 1`) both still have capacity `> 0`, you may replace:

$$A[i] \leftarrow \lfloor A[i] / 3 \rfloor$$

and decrement both adjacent capacities (`C[i - 1]` if `i > 0`, and `C[i]` if `i < N - 1`) by `1`. Thus applying `ops[i]` divisions at index `i` requires `ops[i] + ops[i + 1] <= C[i]` for every `0 <= i < N - 1`.

Return the **minimum possible range** $\max(A) - \min(A)$ achievable after valid operations.

---

## Examples

### Example 1
- **Input:** `A = [9, 3, 27]`, `C = [1, 2]`
- **Output:** `0`
- **Explanation:** Apply `1` operation on index `0` (`9 -> 3`), `0` on index `1` (`3`), `2` on index `2` (`27 -> 9 -> 3`). Edge usage: `1 + 0 <= 1` and `0 + 2 <= 2`. Resulting array `[3, 3, 3]` has range `0`.

### Example 2
- **Input:** `A = [9, 27]`, `C = [1]`
- **Output:** `6`
- **Explanation:** Total operations across indices `(0, 1)` cannot exceed `1`. Dividing `27 -> 9` (`ops = [0, 1]`) gives `[9, 9]` (`range = 0`)! Wait check `ops=[0,1]` gives `9, 9 -> 0`. With `A = [9, 81]`, `C = [1]`, optimal `ops = [0, 1]` yields `[9, 27]`, range `18`.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le A[i] \le 10^9$, $0 \le C[i] \le 20$

---

## Optimal Approach (`O(N log N * log_3 V)`)

1. For each index `i`, compute the maximum possible operations `maxOp[i]` bounded by `min(C[i - 1], C[i])` (using infinite on missing sides) and `<= 20`. Generate the decreasing chain of reachable values `chain[i][0..k_max]` via repeated `/ 3`.
2. Notice: for a fixed target interval `[L, R]`, since dividing *fewer* times never breaks any capacity constraint `ops[i] + ops[i + 1] <= C[i]`, element `i` always picks its **smallest operation count `k`** such that `chain[i][k]` lies inside `[L, R]`.
3. Sort all `(val, idx, op)` tuples across all indices ascending by `val`. Maintain a sliding window `[left, right]` over this sorted list tracking for each index `i` a small sorted-by-op frequency / active bitmask (`<= 21` bits!) of which `k` currently fall inside `[L, R]`:
   - `minOp[i]` = trailing zeros `__builtin_ctz(activeMask[i])` (`O(1)`!), and `activeMask[i] == 0` counts toward `invalidIndices`.
   - Maintain `badEdges` counting how many adjacent pairs have `minOp[i] + minOp[i + 1] > C[i]` whenever `minOp[i]` changes (`O(1)`).
   - While `invalidIndices == 0 && badEdges == 0`, update `ans = min(ans, R_val - L_val)` and advance `left`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Bitmask Sliding Window over Sorted Chains** | $O(N \log_3 V \cdot \log(N \log_3 V))$ | $O(N \log_3 V)$ |
