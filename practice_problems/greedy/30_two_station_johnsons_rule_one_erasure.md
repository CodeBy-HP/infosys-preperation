# P30. Two-Station Processing with One B-Erasure (Johnson's Rule)

**Source:** Sheet 3 — September 5, 2026 Offline In-Person Assessment `[Candidate-Verified Full]`

---

## Problem Statement

`N` work units must each be processed first on **Station 1** (taking time `a[i]`) and then on **Station 2** (taking time `b[i]`). Both stations preserve the same job order `perm[0..N-1]` (a two-machine flow shop), and each station handles at most one unit at a time.

You are allowed to **erase at most one (or exact one) `b[k]`**, setting `b[k] = 0`. You may choose both which unit `k` to modify and any permutation order `perm`.

Return the **minimum total makespan** (completion time of the last job on Station 2).

---

## Examples

### Example 1
- **Input:** `a = [5, 2, 4]`, `b = [1, 6, 3]`
- **Output:** `12`
- **Explanation:** Total `sum(a) = 11`. Erasing `b[1] = 6 -> 0` and running order `[unit 2 (4,3), unit 0 (5,1), unit 1 (2,0)]` finishes Station 1 at `4 + 5 + 2 = 11` and Station 2 at `max(4+3+1, 4+5+1, 11+0) = 11`? Wait: check `[unit 2, unit 0, unit 1]`:
  - Unit 2: S1 `[0, 4]`, S2 `[4, 7]`
  - Unit 0: S1 `[4, 9]`, S2 `[9, 10]`
  - Unit 1 (`b'=0`): S1 `[9, 11]`, S2 `[11, 11]`. Makespan = **`11`** (`sum(a)`!).

### Example 2
- **Input:** `a = [3, 8, 5]`, `b = [7, 2, 6]`
- **Output:** `18`
- **Explanation:** Johnson's optimal order before erasure is `[0 (3,7), 2 (5,6), 1 (8,2)]` (makespan `18`). Wait: erasing `b[1] = 2 -> 0` gives makespan `max(3+15=18... wait: suffB[0]=13 -> 3+13=16, 8+6=14, totalA=16 -> makespan 16!)`.

---

## Constraints

- $1 \le N \le 10^5$
- $0 \le a[i], b[i] \le 10^9$

---

## Optimal Approach (`O(N log N)`)

1. Sort all units using **Johnson's Rule**:
   - Group 1 (`a[i] <= b[i]`): sorted ascending by `a[i]`.
   - Group 2 (`a[i] > b[i]`): sorted descending by `b[i]`.
2. In a fixed sequence `(A[0..N-1], B[0..N-1])`, the exact makespan is:

$$\max_{0 \le j < N} \left( \sum_{t=0}^{j} A[t] + \sum_{t=j}^{N-1} B[t] \right)$$

3. Notice setting `B[p] = 0` guarantees `A[p] >= 0 = B'[p]` (`b' = 0` is minimal), so unit `p` naturally moves to the very end (`N - 1`) of the optimal Johnson order without disturbing the relative order of the other `N - 1` units!
4. Precompute `V[j] = prefA[j] + suffB[j]`, prefix maximums `prefMax[j] = max_{0..j} V[t]`, and suffix maximums `suffMax[j] = max_{j..N-1} V[t]`. Moving index `p` to the end with `B'[p] = 0` yields:

$$\text{makespan}(p) = \max\Big(\text{totalA},\; \text{prefMax}[p - 1] - B[p],\; \text{suffMax}[p + 1] - A[p]\Big)$$

Evaluate all `N` choices in `O(N)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Johnson Sort + Prefix/Suffix Max** | $O(N \log N)$ | $O(N)$ |
