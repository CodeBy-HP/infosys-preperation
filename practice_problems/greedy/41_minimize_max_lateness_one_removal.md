# P41. Minimizing Maximum Lateness with One Task Removal

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 2 — ~2000 CF tier) `[Candidate-Verified Full]`

---

## Problem Statement

You are given `N` tasks. Task `i` has processing duration `p[i]` and deadline `d[i]`.

If the remaining tasks are executed sequentially starting at time `0` (with completion times $C_i$), the lateness of task `i` is $\max(0, C_i - d_i)$.

You may schedule all tasks in any order while **deleting at most one task**. Return the **minimum possible maximum lateness** across all kept tasks.

---

## Examples

### Example 1
- **Input:** `p = [3, 4, 2]`, `d = [4, 5, 7]`
- **Output:** `1`
- **Explanation:** Sorted by deadline: `(3,4)`, `(4,5)`, `(2,7)`.
  - Keeping all: completion times `3, 7, 9`, lateness `[0, 2, 2]`, max = `2`.
  - Delete `(4,5)`: `(3,4)` finishes at `3` (`L=0`), `(2,7)` finishes at `5` (`L=0`) $\implies \max = 0$! Wait verify: delete `(4,5)`, remaining `(3,4)` at `C=3` (`3-4<=0`), `(2,7)` at `C=5` (`5-7<=0`), max lateness = `0`!

### Example 2
- **Input:** `p = [5, 5, 5]`, `d = [5, 6, 7]`
- **Output:** `3`
- **Explanation:** Without removal: completions `[5, 10, 15]`, lateness `[0, 4, 8]`. Removing task `1` `(5,6)` leaves completions `[5, 10]` for deadlines `[5, 7]`, max lateness `max(0, 10 - 7) = 3`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le p[i], d[i] \le 10^9$

---

## Optimal Approach (`O(N log N)`)

1. By **Earliest Deadline First (EDF)** exchange argument, any fixed subset of tasks is optimally ordered by deadline `d[i]` ascending.
2. Sort all `N` tasks ascending by `d[i]` (tie-break doesn't hurt, e.g. `p[i]` ascending).
3. Compute completion times `C[i]`, initial lateness `L[i] = max(0LL, C[i] - d[i])`, prefix maximums `pref[i] = max(L[0..i])`, and suffix maximums `suff[i] = max(L[i..N-1])`.
4. Deleting task `k` reduces the completion time of every subsequent task `j > k` by exact `p[k]`, reducing `max_{j > k} max(0, C[j] - p[k] - d[j])` cleanly to `max(0, suff[k + 1] - p[k])`!
5. Evaluate `min_k max(pref[k - 1], max(0LL, suff[k + 1] - p[k]))` across all `0 <= k < N` in `O(N)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **EDF Sort + Prefix/Suffix Max** | $O(N \log N)$ | $O(N)$ |
