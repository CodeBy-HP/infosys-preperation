# P8. Coffee Loyalty Stamps Bonus Distribution

**Source:** Sheet 1 — November 22, 2026 Offline Assessment `[Reconstructed from Candidate Report — Sample-Verified]`

---

## Problem Statement

A café awards **1 free coffee per `R` loyalty stamps**.

Given `N` customers, where customer `i` starts with `s[i]` stamps and can accept **at most `cap[i]` additional bonus stamps**, plus a global budget of **`B` bonus stamps** available to distribute across all customers.

Find the **maximum total number of free coffees** earned across all customers!

---

## Examples

### Example 1
- **Input:** `N = 1`, `R = 5`, `B = 12`, `arr = [[4, 11]]`
- **Output:** `3`
- **Explanation:** Partial card needs `5 - 4 = 1` stamp (cap left: `10`, budget left: `11`, coffees: `1`). Leftover cap gives `floor(10 / 5) = 2` full chunks; leftover budget gives `floor(11 / 5) = 2`. Total = $1 + 2 = 3$.

### Example 2
- **Input:** `N = 3`, `R = 5`, `B = 12`, `arr = [[4, 11], [2, 2], [8, 6]]`
- **Output:** `4`
- **Explanation:**
  - Initial coffees: $\lfloor 8 / 5 \rfloor = 1$.
  - Partial completions: customer 0 needs `1` (`<= 11`), customer 2 needs `2` (`<= 6`), customer 1 needs `3` (`> cap 2`, impossible).
  - Fund partial `1` and `2` (costs `3`, budget left `9`, `+2` coffees $\to 3$).
  - Customer 0 still has `10` cap (`2` chunks). Budget `9` buys $\min(2, \lfloor 9 / 5 \rfloor) = 1$ extra coffee $\implies 4$.

### Example 3
- **Input:** `N = 3`, `R = 4`, `B = 6`, `arr = [[3, 5], [3, 5], [3, 5]]`
- **Output:** `3`

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le R \le 10^9$
- $0 \le s[i], \text{cap}[i], B \le 10^9$

---

## Optimal Approach (`O(N log N)`)

Notice every coffee comes in one of two costs:
1. **Partial completion (`need < R` stamps):** Completing a customer's current partial remainder `rem = s[i] % R > 0` costs strictly less than `R` stamps (`need = R - rem`), provided `cap[i] >= need`. Completing partial cards is **always cheaper** than buying full `R`-stamp chunks!
2. **Full `R`-chunks:** After deducting `need` from `cap[i]`, any customer still has $\lfloor \text{cap\_left} / R \rfloor$ full `R`-stamp coffees available.

Algorithm:
1. Tally initial coffees: $\sum \lfloor s[i] / R \rfloor$.
2. Collect feasible partial `need` values and sum `totalFullChunks`.
3. Sort `needs` ascending and fund greedily while `B >= need`.
4. Convert remaining budget into $\min(\text{totalFullChunks}, \ \lfloor B / R \rfloor)$ extra coffees.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Partial-Completion Greedy + Chunk Accounting** | $O(N \log N)$ | $O(N)$ |
