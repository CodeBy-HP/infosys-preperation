# P17. School Groups and Dual-Loading Coaches

**Source:** Sheet 2 — November 12, 2026 Offline In-Person Assessment (Pune G.H. Raisoni, Bangalore, Kolkata) `[Candidate-Verified Full]`

---

## Problem Statement

`N` school groups are waiting in a strict queue to board shuttle coaches. Group `i` has `g[i]` children. Every coach has maximum capacity `C`, and groups must board strictly in queue order (`0, 1, ..., N - 1`) without splitting any group across coaches.

Up to **two coaches** may be loading simultaneously at the platform:

1. Each arriving group `g[i]` must board an active loading coach that has enough remaining capacity (`C - load >= g[i]`). When both active coaches have enough room, follow Best-Fit placement (prefer the fuller coach that still fits `g[i]`, breaking ties by the older coach, leaving maximum continuous room in the other coach).
2. If **neither** active coach has enough room for `g[i]`:
   - If fewer than `2` coaches are currently loading, a fresh coach arrives (`totalCoaches++`) and loads `g[i]`.
   - If `2` coaches are already loading, the **fuller** coach (larger child count; on a tie, the **older** coach that arrived earlier) departs, and a fresh coach takes its place (`totalCoaches++`) and loads `g[i]`.

Return the **total number of coaches** used to board all `N` groups, or `-1` if any single group exceeds `C`.

---

## Examples

### Example 1
- **Input:** `g = [6, 5, 4, 6]`, `C = 10`
- **Output:** `3`
- **Explanation:**
  - Group `0` (`6`): Coach 1 arrives $\to$ `[(6, id=1)]`, `total = 1`.
  - Group `1` (`5`): Coach 1 has only `4` left. Coach 2 arrives $\to$ `[(6, id=1), (5, id=2)]`, `total = 2`.
  - Group `2` (`4`): Fits Coach 2 (`5 + 4 = 9 <= 10`) $\to$ `[(6, id=1), (9, id=2)]`.
  - Group `3` (`6`): Neither (`4` left in C1, `1` left in C2) fits `6`. Coach 2 is fuller (`9 > 6`), so Coach 2 departs and Coach 3 arrives with `6` $\to$ `[(6, id=1), (6, id=3)]`, `total = 3`.

### Example 2
- **Input:** `g = [4, 6, 4, 6]`, `C = 10`
- **Output:** `2`
- **Explanation:** Group `1` (`6`) fits in Coach 1 (`4 + 6 = 10`); Group `2` (`4`) starts Coach 2; Group `3` (`6`) finishes Coach 2.

---

## Constraints

- $1 \le N \le 10^6$
- $1 \le C \le 10^5$
- $1 \le g[i] \le C$ (return `-1` if `g[i] > C`)

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Maintain two active slots `slot[0]`, `slot[1]` storing `{occupied, arrivalId}` (with `arrivalId = -1` when empty) and a counter `totalCoaches`.

For each group size `x`:
1. If `x > C`, return `-1`.
2. Check which active slots satisfy `slot[k].occupied + x <= C`.
   - If one or both fit, place `x` in the qualifying slot with **larger `occupied`** (tie-break: smaller `arrivalId`).
3. Otherwise:
   - If an empty slot exists (`arrivalId == -1`), open a new coach there (`occupied = x`, `arrivalId = nextId++`, `totalCoaches++`).
   - Otherwise, evict the fuller slot (larger `occupied`, tie-break smaller `arrivalId`) and open a fresh coach there.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Two-Slot Simulation** | $O(N)$ | $O(1)$ |
