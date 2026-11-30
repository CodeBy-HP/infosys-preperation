# P4. Panel Selection with Maximum Rating and Topic Cap

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Pune Morning Shift & Multi-Center) `[Candidate-Verified Full]`

---

## Problem Statement

Given `N` candidate speakers, where speaker `i` has a rating `rating[i]` and belongs to a topic `topic[i]` (Variant A: one topic per speaker) or a list of topics `topics[i]` (Variant B: multiple topics per speaker).

Given a maximum panel size limit `L` and a per-topic cap `Q` (at most `Q` selected speakers may share any single topic), select at most `L` speakers to **maximize total panel rating**.

---

## Examples

### Example 1 (Single Topic per Speaker)
- **Input:** `speakers = [[10, 1], [8, 1], [7, 2], [9, 1]]`, `L = 3`, `Q = 2`
- **Output:** `26`
- **Explanation:**
  - Sort descending by rating: `[10, topic 1]`, `[9, topic 1]`, `[8, topic 1]`, `[7, topic 2]`.
  - Pick `[10, 1]` (`topic1 = 1`), `[9, 1]` (`topic1 = 2` hits cap `Q = 2`!), skip `[8, 1]`, pick `[7, 2]` (`topic2 = 1`).
  - Total = $10 + 9 + 7 = 26$.

---

## Constraints

- $1 \le N \le 10^5$ (Single-topic), $N \le 20$ (Multi-topic backtracking variant)
- $1 \le L, Q \le N$
- $0 \le \text{rating}[i] \le 10^9$

---

## Optimal Approach

1. **Single Topic per Speaker (Matroid Greedy — `O(N log N)`):**
   Because the constraints form a partition matroid (`selected <= L` and `count[t] <= Q`), sorting speakers descending by rating and greedily selecting whenever both `selected < L` and `topicCount[topic[i]] < Q` is mathematically guaranteed optimal!
2. **Multiple Topics per Speaker (Bounded Backtracking / Branch & Bound):**
   Sort speakers descending by rating and explore take/skip while tracking `topicCount[]` and pruning via suffix rating upper bounds (`currSum + maxPossibleRemaining <= best`).

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Single-Topic Matroid Greedy** | $O(N \log N)$ | $O(N)$ |
| **Multi-Topic Branch & Bound** | $O(2^N)$ worst-case (pruned) | $O(N)$ |
