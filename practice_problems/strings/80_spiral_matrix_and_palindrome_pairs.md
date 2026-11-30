# P80. Spiral Matrix & Palindrome Pairs Variant

**Source:** Sheet 7 — April 23, 2026 HackWithInfy L3 Coding Test `[Candidate-Verified Full]`

---

## Problem Statement

Covers both questions from the April 23, 2026 L3 assessment:

### Part A — Spiral Matrix (LeetCode 54)
Given an `M x N` integer matrix, return all elements in clockwise spiral order.

### Part B — Palindrome Pairs (LeetCode 336 Variant)
Given a list of unique words `words[0..N-1]`, return all ordered pairs of distinct indices `(i, j)` such that `words[i] + words[j]` forms a palindrome.

---

## Examples

- **Spiral Matrix:** `[[1, 2, 3], [4, 5, 6], [7, 8, 9]]` $\implies$ `[1, 2, 3, 6, 9, 8, 7, 4, 5]`.
- **Palindrome Pairs:** `["abcd", "dcba", "lls", "s", "sssll"]` $\implies$ `[[0, 1], [1, 0], [3, 2], [2, 4]]` (`"abcdcba"`, `"dcbaabcd"`, `"slls"`, `"llssssll"`).

---

## Optimal Approach

1. **Spiral Matrix (`O(M * N)`):** Maintain shrinking bounds `(top, bottom, left, right)` sweeping `left->right`, `top->bottom`, `right->left`, `bottom->top`.
2. **Palindrome Pairs (`O(N * L^2)`):** Store reversed words in `unordered_map<string, int> revIdx`. For every word `w` at index `i`, test all split points `cut` in `0..|w|`:
   - If `w[0..cut-1]` is a palindrome and `w[cut..|w|-1]` exists in `revIdx` (`j != i`), pair `(j, i)` creates a palindrome (`reverse(suf) + palPrefix + suf`).
   - If `cut < |w|` and `w[cut..|w|-1]` is a palindrome and `w[0..cut-1]` exists in `revIdx` (`j != i`), pair `(i, j)` creates a palindrome (`pref + palSuffix + reverse(pref)`).

---

## Complexity Analysis

| Part | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Spiral Matrix (LC 54)** | $O(M \cdot N)$ | $O(1)$ extra |
| **Palindrome Pairs (LC 336)** | $O(N \cdot L^2)$ | $O(N \cdot L)$ |
