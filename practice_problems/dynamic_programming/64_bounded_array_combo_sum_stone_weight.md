# P64. Bounded Array Binary Search, Combination Sum IV & Last Stone Weight II

**Source:** Sheet 6 — August 2, 2026 Virtual Online Assessment (Off-Campus 2026 Batch) `[Candidate-Verified Full]`

---

## Problem Statement

This entry captures all three problems reported in the August 2, 2026 virtual slot:

1. **Maximum Value at a Given Index in a Bounded Array (LeetCode 1802):** Construct positive integer array `nums` of size `n` maximizing `nums[index]` such that `|nums[i] - nums[i + 1]| <= 1` and `sum(nums) <= maxSum`.
2. **Combination Sum IV (LeetCode 377):** Given distinct positive integers `nums` and `target`, count ordered combinations summing to `target`.
3. **Last Stone Weight II Variant (LeetCode 1049):** Partition `stones` into two groups minimizing `|sum(Group 1) - sum(Group 2)|`.

---

## Examples

- **Bounded Array:** `n = 4, index = 2, maxSum = 6` $\implies$ `2` (`[1, 1, 2, 2]`).
- **Combination Sum IV:** `nums = [1, 2, 3], target = 4` $\implies$ `7`.
- **Last Stone Weight II:** `stones = [2, 7, 4, 1, 8, 1]` $\implies$ `1`.

---

## Optimal Approach

1. **Bounded Array (`O(log maxSum)`):** Binary search candidate height `h` at `index`, summing decreasing arithmetic progressions down to `1` on the left (`index` terms) and right (`n - 1 - index` terms).
2. **Combination Sum IV (`O(target * N)`):** `dp[s] = sum_{x in nums, x <= s} dp[s - x]`.
3. **Last Stone Weight II (`O(N * S / 2)`):** Subset-sum DP finding largest reachable sum `<= sum / 2`, returning `sum - 2 * bestHalf`.

---

## Complexity Analysis

| Problem | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Bounded Array (LC 1802)** | $O(\log(\text{maxSum}))$ | $O(1)$ |
| **Combination Sum IV (LC 377)** | $O(N \cdot \text{target})$ | $O(\text{target})$ |
| **Last Stone Weight II (LC 1049)** | $O(N \cdot S)$ | $O(S)$ |
