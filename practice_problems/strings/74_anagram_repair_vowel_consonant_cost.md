# P74. Anagram Repair (Asymmetric Vowel & Consonant Replacement Cost)

**Source:** Sheet 6 — July 2026 Online / On-Campus OA `[Reconstructed from Candidate Report]`

---

## Problem Statement

Given two equal-length lowercase strings `S` and `T` of length `N`, convert `S` into an anagram of `T` by replacing characters in `S`:

- Characters already matched in frequency between `S` and `T` require `0` cost.
- Replacing a **vowel with a consonant** (or a **consonant with a vowel**) costs **`1`**.
- Replacing a **vowel with another vowel** (or a **consonant with another consonant**) costs **`2`**.

Return the **minimum total replacement cost** to transform `S` into an anagram of `T`.

---

## Examples

### Example 1
- **Input:** `S = "abe"`, `T = "cdf"`
- **Output:** `4`
- **Explanation:** Unmatched in `S`: vowels `{'a', 'e'}` (`surV = 2`), consonant `{'b'}` (`surC = 1`). Deficits in `T`: consonants `{'c', 'd', 'f'}` (`defC = 3`), vowels `defV = 0`.
  - Pair `min(surV, defC) = 2` vowels into consonants (`+2`).
  - Remaining `1` consonant (`'b'`) must turn into a consonant (`+2`).
  Total = `2 + 2 = 4`.

### Example 2
- **Input:** `S = "abc"`, `T = "bca"`
- **Output:** `0`
- **Explanation:** Already an anagram!

---

## Constraints

- $1 \le N \le 10^5$
- `S`, `T` consist of lowercase English letters (`vowels = {'a','e','i','o','u'}`).

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

1. Count character frequencies `freqS[26]` and `freqT[26]`.
2. For each letter `c` in `'a'..'z'`:
   - If `freqS[c] > freqT[c]`, add `freqS[c] - freqT[c]` to vowel surplus `surV` or consonant surplus `surC`.
   - If `freqT[c] > freqS[c]`, add `freqT[c] - freqS[c]` to vowel deficit `defV` or consonant deficit `defC`.
3. Greedily pair opposite classes first at cost `1`:
   - `cross1 = min(surV, defC)`
   - `cross2 = min(surC, defV)`
4. All leftover unmatched characters `(surV - cross1) + (surC - cross2)` must change within the same class at cost `2` each!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Frequency Surplus/Deficit Greedy** | $O(N)$ | $O(1)$ |
