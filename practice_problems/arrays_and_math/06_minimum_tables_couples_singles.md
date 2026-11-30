# P6. Minimum Tables for Couples and Singles

**Source:** Sheet 1 — November 22, 2026 Offline Assessment `[Candidate-Verified Full]`

---

## Problem Statement

A banquet hall is seating `C` couples (each couple consists of **2 people** who **must sit together at the exact same table**) and `S` single individuals (who can occupy any remaining individual seat at any table).

Each table has a capacity of `T` seats.

Find the **minimum number of tables** required to seat everyone under these constraints, or return `-1` if it is impossible.

---

## Examples

### Example 1
- **Input:** `C = 3`, `S = 4`, `T = 4`
- **Output:** `3`
- **Explanation:**
  - Each table fits $\lfloor 4 / 2 \rfloor = 2$ couples.
  - $3$ couples need $\lceil 3 / 2 \rceil = 2$ tables ($2 \times 4 = 8$ seats, leaving $8 - 6 = 2$ spare single seats).
  - Remaining singles: $\max(0, 4 - 2) = 2$ singles $\implies \lceil 2 / 4 \rceil = 1$ additional table.
  - Total tables = $2 + 1 = 3$.

### Example 2
- **Input:** `C = 2`, `S = 1`, `T = 5`
- **Output:** `1`
- **Explanation:** One table of 5 seats fits $\lfloor 5 / 2 \rfloor = 2$ couples ($4$ seats) plus $1$ leftover seat for the single person.

### Example 3
- **Input:** `C = 1`, `S = 2`, `T = 1`
- **Output:** `-1`
- **Explanation:** A couple requires at least 2 seats together, impossible when `T < 2`.

---

## Constraints

- $0 \le C, S \le 10^{12}$
- $1 \le T \le 10^{12}$

---

## Optimal Approach (`O(1)` Time)

1. If `C > 0 && T < 2`: impossible $\implies$ return `-1`.
2. If `C == 0`: return $\lceil S / T \rceil = (S + T - 1) / T$.
3. Otherwise:
   - Max couples per table: $p = \lfloor T / 2 \rfloor$.
   - Tables strictly needed for couples: $t_C = \lceil C / p \rceil = (C + p - 1) / p$.
   - Empty spare seats left on those $t_C$ tables: $\text{spare} = t_C \times T - 2C$.
   - Remaining unseated singles: $S_{\text{rem}} = \max(0, S - \text{spare})$.
   - Extra tables for remaining singles: $t_S = \lceil S_{\text{rem}} / T \rceil = (S_{\text{rem}} + T - 1) / T$.
   - Return $t_C + t_S$.

*(Use `unsigned long long` or `__int128` if $t_C \times T$ exceeds 64-bit signed limits for huge inputs.)*

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Closed-Form Ceiling Math** | $O(1)$ | $O(1)$ |
