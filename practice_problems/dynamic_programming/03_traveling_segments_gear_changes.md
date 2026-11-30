# P3. Traveling Along Segments with Gear Changes (Gears)

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Hyderabad KLU Bachupally) `[Candidate-Verified Full]`

---

## Problem Statement

Given `N` road segments where `segments[i] = [slope_i, length_i]`, available gears $1 \dots G$, and a gear-change cost factor `s`.

- Riding segment `i` in gear `g` ($1 \le g \le G$) costs:
  $$|\text{slope}_i - g| \times \text{length}_i$$
- Switching from gear `g` to gear `g'` between consecutive segments costs:
  $$s \times |g - g'|$$
- Choosing the starting gear for segment `0` is free, and gear changes happen only between segments.

Find the **minimum total cost** to travel across all `N` segments.

---

## Examples

### Example 1
- **Input:** `segments = [[2, 5], [4, 3]]`, `G = 5`, `s = 10`
- **Output:** `10`
- **Explanation:**
  - Use gear `2` for segment 0 (`|2-2| * 5 = 0`), then stay in gear `2` for segment 1 (`|4-2| * 3 = 6`), total = `6` (cheaper than switching `2 -> 4` for cost $10 \times 2 = 20$).

### Example 2
- **Input:** `segments = [[1, 10], [5, 10]]`, `G = 5`, `s = 2`
- **Output:** `8`
- **Explanation:** Use gear `1` on segment 0 (`0`), switch to gear `5` (`2 * |5 - 1| = 8`), ride segment 1 (`0`). Total = `8`.

---

## Constraints

- $1 \le N \le 10^4$
- $1 \le G \le 1000$
- $0 \le \text{slope}_i, \text{length}_i, s \le 10^5$

---

## Optimal Approach (`O(N * G)` Time, `O(G)` Space)

Define `dp[i][g]` as the minimum cost to finish segment `i` in gear `g`.
Instead of a naive $O(G^2)$ inner loop checking all previous gears `g'`, decompose $|g - g'|$ using two linear sweeps over `dp[i - 1]`:
1. **Left-to-right sweep (`g' <= g`):**
   $$\text{pref}[g] = \min(\text{pref}[g - 1] + s, \ dp[i - 1][g])$$
2. **Right-to-left sweep (`g' >= g`):**
   $$\text{suff}[g] = \min(\text{suff}[g + 1] + s, \ dp[i - 1][g])$$
3. **Transition:**
   $$dp[i][g] = \min(\text{pref}[g], \ \text{suff}[g]) + |\text{slope}_i - g| \times \text{length}_i$$

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Left/Right Slope Sweep DP** | $O(N \cdot G)$ | $O(G)$ |
| **Naive Quadratic Transition** | $O(N \cdot G^2)$ | $O(G)$ |
