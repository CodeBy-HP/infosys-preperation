# P68. Audio-Video Non-Overlapping Sync Intervals

**Source:** Sheet 6 — July 2026 On-Campus OA (HackWithInfy) `[Candidate-Verified Full]`

---

## Problem Statement

Given `M` audio timestamps `audio[0..M-1]` and `N` video timestamps `video[0..N-1]`, syncing an audio event `a` with a video event `v` forms a closed interval `[min(a, v), max(a, v)]`.

Each timestamp may be used in at most one pair, and two chosen intervals `[l_1, r_1]` and `[l_2, r_2]` are **non-overlapping** if $r_1 \le l_2$ (sharing a boundary point like `[1, 5]` and `[5, 7]` is allowed).

Return the **maximum number of non-overlapping sync intervals** that can be formed.

---

## Examples

### Example 1
- **Input:** `audio = [1, 5, 9]`, `video = [5, 7, 10]`
- **Output:** `3`
- **Explanation:**
  - Pair `(1, 5)` $\to [1, 5]$.
  - Pair `(5, 7)` $\to [5, 7]$ (valid since `5 <= 5`).
  - Pair `(9, 10)` $\to [9, 10]$. Total = `3`.

### Example 2
- **Input:** `audio = [2, 10]`, `video = [4, 6]`
- **Output:** `1`
- **Explanation:** Best pair `(2, 4)` uses `a = 2, v = 4`, leaving `a = 10, v = 6`? Wait: `[min(10, 6), max(10, 6)] = [6, 10]`, which touches `4 <= 6`! So `(2, 4)` + `(10, 6)` = **`2`** non-overlapping intervals `[2, 4]` and `[6, 10]`!

---

## Constraints

- $1 \le M, N \le 10^5$
- $0 \le \text{audio}[i], \text{video}[j] \le 10^9$

---

## Optimal Approach (`O(M log M + N log N)`)

By the **Earliest Finish Time** interval scheduling exchange argument, minimizing the end time `max(a, v)` of each consecutive sync interval always leaves maximal room for subsequent pairs:

1. Sort `audio` and `video` ascending.
2. Maintain `lastEnd = -INF` and two pointers `i = 0`, `j = 0`.
3. Repeatedly advance `i` until `audio[i] >= lastEnd` and `j` until `video[j] >= lastEnd`.
4. If both exist, form interval `[min(audio[i], video[j]), max(audio[i], video[j])]`, increment `ans`, set `lastEnd = max(audio[i], video[j])`, and advance `i++`, `j++`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Sort + Earliest-End Two Pointers** | $O(M \log M + N \log N)$ | $O(M + N)$ |
