# P79. Length-K Paths Under Cyclically Row-Shifting Adjacency Matrix

**Source:** Sheet 7 — February 9–10, 2026 Online / SP OA (Complex Q4) `[Candidate-Verified Full]`

---

## Problem Statement

Given an `n x n` adjacency matrix `adj` of a directed graph (`adj[u][v] in {0, 1}`), count the number of walks of **exact length `K`** starting at node `0` (`1`-based node `1`) and ending at node `n - 1` (`1`-based node `n`) modulo $10^9 + 7$, under a cyclic matrix transformation:

After each step `t` (`t = 0, 1, ..., K - 1`), the adjacency matrix undergoes a cyclic downward/right shift on its rows:

$$M_t[r][c] = \text{adj}\big[(r - (t \bmod n) + n) \bmod n\big][c]$$

*(equivalently moving row `i` to row `(i + 1) % n` after every step).*

---

## Examples

### Example 1
- **Input:** `n = 2`, `adj = [[0, 1], [1, 0]]`, `K = 2`
- **Output:** `1`
- **Explanation:**
  - `M_0 = [[0, 1], [1, 0]]` (step 0 goes `0 -> 1`).
  - `M_1 = [[1, 0], [0, 1]]` (rows cyclically shifted; step 1 stays `1 -> 1`).
  - Product `M_0 * M_1 = [[0, 1], [1, 0]] * [[1, 0], [0, 1]] = [[0, 1], [1, 0]]` $\implies$ `[0][1] = 1` walk (`0 -> 1 -> 1`).

### Example 2
- **Input:** `n = 2`, `adj = [[1, 1], [0, 0]]`, `K = 2`
- **Output:** `1`
- **Explanation:** Step `0` (`M_0`): `0 -> 0` or `0 -> 1`; Step `1` (`M_1 = [[0, 0], [1, 1]]`): only `1 -> 0` or `1 -> 1`. Walk `0 -> 1 -> 1` counts `1`.

---

## Constraints

- $2 \le n \le 30$
- $1 \le K \le 10^9$

---

## Optimal Approach (`O(n^4 + n^3 log(K / n))`)

Notice cyclic row shifts have period `n` ($M_{t + n} = M_t$):

1. Construct the `n` shifted matrices $M_0, M_1, \dots, M_{n - 1}$.
2. Compute the full-period product $P = M_0 \cdot M_1 \cdots M_{n - 1}$ in $O(n^4)$.
3. Compute $P^{\lfloor K / n \rfloor}$ via binary matrix exponentiation in $O(n^3 \log(K / n))$.
4. Multiply sequentially on the right by $M_0, M_1, \dots, M_{(K \bmod n) - 1}$, and return entry `[0][n - 1]`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Periodic Matrix Exponent + Remainder Product** | $O(n^4 + n^3 \log(K / n))$ | $O(n^2)$ |
