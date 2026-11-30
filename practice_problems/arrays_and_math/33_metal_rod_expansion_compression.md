# P33. Metal Rod Expansion, Compression, or Neutral

**Source:** Sheet 3 — September 6, 2026 Offline In-Person Assessment (Shift 1) `[Candidate-Verified Full]`

---

## Problem Statement

You are given `N` integer sensor readings for a metal rod:

- `val > 0`: represents an **expansion** event.
- `val < 0`: represents a **compression** event.
- `val == 0`: represents a **neutral** state.

Return:
- The **count of expansions** if expansions strictly outnumber compressions,
- The **count of compressions** if compressions strictly outnumber expansions, or
- `0` on a tie.

---

## Examples

### Example 1
- **Input:** `readings = [3, -1, 0, 5, 2, -4]`
- **Output:** `3`
- **Explanation:** `3` expansions vs `2` compressions (`3 > 2`) $\implies 3$.

### Example 2
- **Input:** `readings = [1, -1, 0, 0]`
- **Output:** `0`
- **Explanation:** `1` expansion vs `1` compression (tie) $\implies 0$.

---

## Constraints

- $1 \le N \le 10^5$
- $-10^9 \le \text{readings}[i] \le 10^9$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Scan the array once, counting `expansions` (`x > 0`) and `compressions` (`x < 0`). Compare both counts and return `expansions == compressions ? 0 : max(expansions, compressions)`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Single Linear Scan** | $O(N)$ | $O(1)$ |
