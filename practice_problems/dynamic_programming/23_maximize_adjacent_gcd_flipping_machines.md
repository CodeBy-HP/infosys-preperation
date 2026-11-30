# P23. Maximize Adjacent Connection GCDs by Flipping Machines

**Source:** Sheet 2 — October 25, 2026 Offline In-Person Assessment `[Candidate-Verified Full]`

---

## Problem Statement

`N` machines stand in a row indexed `0..N-1`. Machine `i` initially has left interface `L[i]` and right interface `R[i]`.

You may optionally flip machine `i` by paying cost `flip[i]`, which swaps its interfaces (`currLeft = R[i]`, `currRight = L[i]`).

Each adjacent pair of machines `(i, i + 1)` yields a connection score equal to:

$$\gcd(\text{currRight}[i], \text{currLeft}[i + 1])$$

Choose a subset of machines to flip to **maximize** the net score:

$$\sum_{i=0}^{N-2} \gcd(\text{currRight}[i], \text{currLeft}[i + 1]) - \sum_{i \in \text{flipped}} \text{flip}[i]$$

---

## Examples

### Example 1
- **Input:** `L = [4, 5]`, `R = [3, 6]`, `flip = [1, 1]`
- **Output:** `2`
- **Explanation:**
  - Flip neither: `gcd(3, 5) - 0 = 1`.
  - Flip machine `0` only (`currRight[0] = 4`, `currLeft[1] = 5`): `gcd(4, 5) - 1 = 0`.
  - Flip machine `1` only (`currRight[0] = 3`, `currLeft[1] = 6`): `gcd(3, 6) - 1 = 3 - 1 = 2`.
  - Flip both (`currRight[0] = 4`, `currLeft[1] = 6`): `gcd(4, 6) - 2 = 2 - 2 = 0`.
  Maximum net score is `2`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le L[i], R[i] \le 10^9$
- $0 \le \text{flip}[i] \le 10^9$

---

## Optimal Approach (`O(N log V)` Time, `O(1)` Space)

Notice machine `i` only interacts with machine `i - 1` and machine `i + 1`, and its orientation is binary (`s` in `{0, 1}`).

Define `dp[s]` = maximum net score on prefix `0..i` when machine `i` has orientation `s` (`0` = unflipped, `1` = flipped):

- Base case (`i = 0`): `dp[0] = 0`, `dp[1] = -flip[0]`.
- Transition (`i >= 1`):

$$\text{next}[s] = \max_{p \in \{0, 1\}} \Big(\text{dp}[p] + \gcd(\text{right}(i - 1, p), \text{left}(i, s))\Big) - s \cdot \text{flip}[i]$$

Answer is `max(dp[0], dp[1])`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **2-State Linear DP** | $O(N \log(\max(L, R)))$ | $O(1)$ |
