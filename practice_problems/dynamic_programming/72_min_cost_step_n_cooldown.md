# P72. Minimum Cost to Reach Step N with Post-Jump Cooldown

**Source:** Sheet 6 — July 2026 On-Campus OA `[Candidate-Verified Full]`

---

## Problem Statement

Starting at step `0`, you want to reach exact step `N`. From any step `i`, you may move forward using:
- A `1`-step jump (`i -> i + 1`) at cost `A`,
- A `2`-step jump (`i -> i + 2`) at cost `B`, or
- A `3`-step jump (`i -> i + 3`) at cost `C`.

However, there is a **post-jump cooldown rule**: immediately after executing any `2`-step or `3`-step jump, your very next jump **must be a `1`-step jump**.

Return the **minimum total cost** to reach exact step `N`.

---

## Examples

### Example 1
- **Input:** `N = 4`, `A = 5`, `B = 1`, `C = 10`
- **Output:** `11`
- **Explanation:** `0 --(2-step, cost 1)--> 2` (cooldown active) `--(1-step, cost 5)--> 3` (cooldown cleared) `--(1-step, cost 5)--> 4`: `1 + 5 + 5 = 11` (alternatively `0 -> 1 -> 2 -> 4`: `5 + 5 + 1 = 11`).

### Example 2
- **Input:** `N = 3`, `A = 10`, `B = 1`, `C = 5`
- **Output:** `5`
- **Explanation:** Direct `3`-step jump `0 -> 3` costs `C = 5`.

---

## Constraints

- $0 \le N \le 10^6$
- $0 \le A, B, C \le 10^9$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Maintain two states at step `i`:
- `free[i]`: minimum cost to arrive at `i` via a `1`-step jump (no cooldown active next step).
- `cool[i]`: minimum cost to arrive at `i` via a `2`-step or `3`-step jump (next step must be `1`-step).

Recurrences (`free[0] = 0`, `cool[0] = INF`):
- `free[i] = min(free[i - 1], cool[i - 1]) + A`
- `cool[i] = min((i >= 2 ? free[i - 2] + B : INF), (i >= 3 ? free[i - 3] + C : INF))`

Answer is `min(free[N], cool[N])`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **2-State Cooldown DP** | $O(N)$ | $O(1)$ |
