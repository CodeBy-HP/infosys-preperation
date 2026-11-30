# P81. Count Pairs Maximizing `GET(l, r) = min(arr[l], arr[r])^2 * (r - l)`

**Source:** Sheet 7 — December 18, 2025 Multi-Campus Offline Assessment (IIT Patna, NIT Patna, IIIT Bhagalpur) `[Candidate-Verified Full]`

---

## Problem Statement

Given an integer array `arr` of length `N` ($1 \le N \le 10^5$), define for every pair `0 <= l < r < N`:

$$\text{GET}(l, r) = \begin{cases} 0 & \text{if } \min(\text{arr}[l], \text{arr}[r]) \le \max(\text{arr}[l + 1 \dots r - 1]) \\ \min(\text{arr}[l], \text{arr}[r])^2 \cdot (r - l) & \text{otherwise} \end{cases}$$

*(When `r == l + 1`, the open interior is empty so the second branch always applies.)*

Return the **number of index pairs `(l, r)`** ($0 \le l < r < N$) achieving the **maximum possible value** of `GET(l, r)`.

---

## Examples

### Example 1
- **Input:** `arr = [5, 2, 5]`
- **Output:** `1`
- **Explanation:**
  - `(0, 1)`: `min(5, 2)^2 * 1 = 4`.
  - `(1, 2)`: `min(2, 5)^2 * 1 = 4`.
  - `(0, 2)`: interior `max([2]) = 2 < min(5, 5)`, so `5^2 * 2 = 50`.
  Maximum is `50`, achieved by `1` pair `(0, 2)`.

### Example 2
- **Input:** `arr = [0, 0, 0]`
- **Output:** `3`
- **Explanation:** Every pair gives `0`, so all `3` pairs tie at maximum `0`.

---

## Constraints

- $2 \le N \le 10^5$
- $0 \le \text{arr}[i] \le 10^9$

---

## Optimal Approach (`O(N)` Monotonic Decreasing Stack)

A pair `(l, r)` yields a non-zero score if and only if every strictly interior element is **strictly smaller** than both `arr[l]` and `arr[r]` — these are precisely the **mutually visible pairs** on a decreasing **Monotonic Stack**:

1. Maintain a strictly decreasing stack `st` of indices.
2. For each right endpoint `r = 0..N-1`:
   - While `!st.empty() && arr[st.back()] <= arr[r]`:
     - Pop `l = st.back()` and evaluate candidate `(l, r)` (`val = arr[l]^2 * (r - l)`).
     - If `arr[l] == arr[r]`, **stop popping** (because elements earlier than `l` are blocked by `arr[l] >= arr[r]`).
   - If `!st.empty()` (`arr[st.back()] > arr[r]`), evaluate candidate `(st.back(), r)` (`val = arr[r]^2 * (r - st.back())`).
   - Push `r`.
3. Note: track `(maxScore, count)` over all `<= 2N` generated candidate pairs using `__int128` for overflow-safe squaring. If `maxScore == 0`, return `N * (N - 1) / 2`!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Monotonic Stack Visible Pairs** | $O(N)$ | $O(N)$ |
