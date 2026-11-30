# P89. Permutation Swaps Maximizing Longest Simple Path

**Source:** Sheet 8 — August 4, 2024 Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Given a permutation `P[0..N-1]` of `{0, 1, ..., N - 1}` (or `1..N`), representing a directed functional graph with edges `i -> P[i]` for every `i`.

You must swap two distinct positions `P[i]` and `P[j]` ($0 \le i < j < N$) once. Count the number of index pairs `(i, j)` whose swap **maximizes** the length of the **longest simple path** (number of vertices along the longest directed simple path) in the resulting graph.

---

## Examples

### Example 1
- **Input:** `P = [1, 0, 3, 2, 4]` (cycles of lengths `[2, 2, 1]`)
- **Output:** `4`
- **Explanation:** Maximum achievable merged cycle length is `2 + 2 = 4`, obtained by picking `1` vertex from cycle `{0, 1}` (`2` choices) and `1` vertex from cycle `{2, 3}` (`2` choices) $\implies 2 \times 2 = 4$ swaps.

### Example 2
- **Input:** `P = [1, 2, 0]` (single cycle of length `3`)
- **Output:** `3`
- **Explanation:** Swapping any two nodes splits the cycle. Swapping adjacent nodes in the cycle splits `(3)` into `(2) + (1)` (`3` such pairs), achieving max simple path length `2`.

---

## Constraints

- $2 \le N \le 10^5$
- `P` is a permutation of `0..N-1`.

---

## Optimal Approach (`O(N)` Cycle Decomposition)

Every permutation decomposes into disjoint directed cycles whose longest simple path lengths equal their cycle lengths.
1. Extract all cycle lengths `L_1 >= L_2 >= ... >= L_c` in `O(N)`.
2. **If `c == 1` (single cycle of length `N`):** Every swap breaks the cycle into sizes `(d, N - d)`. Max remaining cycle length is `N - 1`, achieved whenever `i` and `j` are adjacent along the cycle (`N` pairs if $N \ge 3$, or `1` pair if $N == 2$).
3. **If `c >= 2`:** Swapping vertices across two distinct cycles of lengths `L_a, L_b` merges them into one cycle of size `L_a + L_b`, achieving maximum size `L_1 + L_2`:
   - If `L_1 > L_2`: let `cnt2` be the number of cycles of length `L_2`. Answer = $L_1 \cdot \text{cnt}_2 \cdot L_2$.
   - If `L_1 == L_2`: let `cnt1` be the number of cycles of length `L_1`. Answer = $\binom{\text{cnt}_1}{2} \cdot L_1^2$.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Functional Graph Cycle Decomposition** | $O(N)$ | $O(N)$ |
