# P19. Modified N Meetings in a Room & Two-Machine Task Scheduling

**Source:** Sheet 2 — November 12, 2026 Offline In-Person Assessment `[Reconstructed from Candidate Report]`

---

## Problem Statement

This entry covers both November 12 scheduling variants:

### Part A — Modified N Meetings in a Room (With Mandatory Setup Gap)
Given `N` meetings `[start[i], end[i]]` and a mandatory cleanup/setup gap `gap >= 0` between consecutive meetings, find the **maximum number of meetings** a single room can host such that if meeting `a` finishes at `end[a]` and meeting `b` starts next, we must have `start[b] >= end[a] + gap`.

### Part B — Two-Machine Task Scheduling (Minimum Makespan)
Given `N` independent tasks with execution durations `tasks[0..N-1]`, each task can be assigned to either Machine 1 or Machine 2. Find the **minimum makespan** $\max(T_1, T_2)$ where $T_1$ and $T_2$ are the total loads on the two machines.

---

## Examples

### Example 1 (Part A: Modified Meetings)
- **Input:** `meetings = [[1, 3], [3, 5], [4, 7], [6, 8], [8, 10]]`, `gap = 1`
- **Output:** `3`
- **Explanation:** Pick `[1, 3]` (free at `3 + 1 = 4`), then `[4, 7]` (free at `7 + 1 = 8`), then `[8, 10]`.

### Example 2 (Part B: Two-Machine Scheduling)
- **Input:** `tasks = [2, 3, 5, 7]`
- **Output:** `9`
- **Explanation:** Total = `17`. Partition `{2, 7} = 9` and `{3, 5} = 8` $\implies \max(9, 8) = 9$.

---

## Constraints

- **Part A:** $1 \le N \le 10^5$, $0 \le \text{start}[i] < \text{end}[i] \le 10^9$, $0 \le \text{gap} \le 10^9$
- **Part B:** $1 \le N \le 500$, $\sum \text{tasks}[i] \le 10^5$

---

## Optimal Approach

1. **Part A (`O(N log N)` Greedy):**
   Sort meetings ascending by `(end[i], start[i])`. Track `availableTime = -INF`. Whenever `meeting.start >= availableTime`, schedule it and update `availableTime = meeting.end + gap`.
2. **Part B (`O(N * S / 2)` Subset-Sum / Difference-State DP):**
   Let $S = \sum \text{tasks}[i]$. Finding $\min \max(T_1, S - T_1)$ reduces to finding the largest achievable subset sum $T \le \lfloor S / 2 \rfloor$, giving makespan $S - T$.

---

## Complexity Analysis

| Variant | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Part A (Interval Greedy)** | $O(N \log N)$ | $O(N)$ |
| **Part B (Subset-Sum DP)** | $O(N \cdot S)$ | $O(S)$ |
