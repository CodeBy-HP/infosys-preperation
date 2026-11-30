# P85. Magical Berry Vine Bracelet (`(K + 1)P + KQ` Alternating Prefixes)

**Source:** Sheet 7 — July 13, 2025 Online Assessment `[Candidate-Verified Full — Verbatim]`

---

## Problem Statement

Given positive integers `N`, `K`, and a string `S` of length `N`, a non-empty prefix of `S` is called **magical** if it can be expressed as:

$$P + Q + P + Q + \dots + P$$

containing **exact `K + 1` copies of `P`** and **exact `K` copies of `Q`** alternating, where `P` and `Q` are arbitrary (possibly empty) strings.

Count how many **non-empty prefixes** of `S` are magical.

---

## Examples

### Example 1
- **Input:** `N = 4`, `K = 1`, `S = "abcd"`
- **Output:** `4`
- **Explanation:** With `K = 1` (`P + Q + P`), choosing `P = ""` and `Q = prefix` represents every non-empty prefix `"a"`, `"ab"`, `"abc"`, `"abcd"` (`4` prefixes).

### Example 2
- **Input:** `N = 6`, `K = 2`, `S = "xyzxyz"`
- **Output:** `1`
- **Explanation:** Only the full string `"xyzxyz"` decomposes as `"" + "xyz" + "" + "xyz" + ""`.

### Example 3
- **Input:** `N = 7`, `K = 2`, `S = "pqpqpqp"`
- **Output:** `3`
- **Explanation:** Magical prefixes are lengths `4` (`"pqpq"` with `P="", Q="pq"`), `5` (`"pqpqp"` with `P="p", Q="q"`), and `6` (`"pqpqpq"` with `P="pq", Q="p"`).

---

## Constraints

- $1 \le N, K \le 10^6$

---

## Optimal Approach (`O(N)` Z-Algorithm + Difference Array)

Set $B = P + Q$ of length $L \ge 1$. Then any magical prefix has length $K \cdot L + |P|$ ($0 \le |P| \le L$), and looks like:

$$\underbrace{B + B + \dots + B}_{K \text{ times}} + \text{prefix of } B$$

Notice $K$ consecutive identical blocks of length $L$ at the start of `S` occurs **if and only if** `Z[L] >= (K - 1) * L`!
Once `Z[L] >= (K - 1) * L`:
- The maximum valid extension length $|P|$ matching $B[0..L-1]$ starting at index $K \cdot L$ is:
  `ext = (K * L < N) ? min(L, Z[K * L]) : 0`.
- Therefore, EVERY prefix length in `[K * L, min(N, K * L + ext)]` is magical!
- Mark this range on a difference array `diff[1..N + 1]` in `O(1)` per candidate $L = 1 \dots \lfloor N / K \rfloor$, then count positive entries in `1..N`.

*(Note: Because `B` can be non-empty even when `P = ""` and `Q = B`, `L = 1..floor(N / K)` covers all lengths `>= 1`.)*

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Z-Array + Difference Array Sweep** | $O(N)$ | $O(N)$ |
