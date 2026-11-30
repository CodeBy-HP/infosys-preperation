# P88. K-Perfectly Even Arrays

**Source:** Sheet 8 — August 4, 2024 Online Assessment `[Candidate-Verified Full]`

---

## Problem Statement

Two integers `X` and `Y` are called **perfectly even** if and only if $X \cdot Y - X - Y$ is an even integer.

Given integers `N`, `M`, and `K`, count the number of arrays `A` of length `N` with elements in `[1..M]` containing **exact `K` adjacent perfectly even pairs** `(A[i], A[i + 1])` ($0 \le i < N - 1$), modulo $10^9 + 7$.

---

## Examples

### Example 1
- **Input:** `N = 3`, `M = 2`, `K = 1`
- **Output:** `2`
- **Explanation:** Values in `[1, 2]` give `O = 1` (`{1}`) and `E = 1` (`{2}`). Two adjacent values form a perfectly even pair iff **both are even** (`(2, 2)`). Exact `K = 1` pair `(2, 2)` in length-3 arrays: `[1, 2, 2]` and `[2, 2, 1]` $\implies 2$ arrays.

### Example 2
- **Input:** `N = 2`, `M = 4`, `K = 1`
- **Output:** `4`
- **Explanation:** `E = 2` evens (`2, 4`), `O = 2` odds (`1, 3`). Both entries must be even $\implies 2 \times 2 = 4$.

---

## Constraints

- $1 \le N \le 2000$, $0 \le K \le N - 1$
- $1 \le M \le 10^9$

---

## Optimal Approach (`O(N * K)` DP)

Factor the condition algebraically:

$$XY - X - Y = (X - 1)(Y - 1) - 1$$

This expression is even **if and only if** $(X - 1)(Y - 1)$ is **odd**, which happens **if and only if both `X` and `Y` are even**!

Let $E = \lfloor M / 2 \rfloor$ and $O = \lceil M / 2 \rceil$. Track `dp[k][lastIsEven]` (`lastIsEven` in `{0, 1}`):
- Base (`len = 1`): `dp[0][0] = O`, `dp[0][1] = E`.
- Transition (`len = 2..N`):
  - Placing odd: `next[k][0] = (dp[k][0] + dp[k][1]) * O % MOD`
  - Placing even: `next[k][1] = (dp[k][0] * E + (k > 0 ? dp[k - 1][1] * E : 0)) % MOD`

Return `(dp[K][0] + dp[K][1]) % MOD`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Parity-State DP** | $O(N \cdot K)$ | $O(K)$ |
