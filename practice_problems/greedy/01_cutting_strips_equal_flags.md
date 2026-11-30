# P1. Cutting Strips into Equal Flag Pieces (Cut the Strips)

**Source:** Sheet 1 — November 22, 2026 Offline Assessment (Hyderabad KLU, Pune, Bengaluru, Ghaziabad) `[Candidate-Verified Full]`

---

## Problem Statement

Given `N` fabric strips of lengths `strip[0..N-1]`, a required flag length `L`, and a budget of at most `C` cuts across all strips. Each cut divides one strip into two smaller positive-length pieces.

- If a strip has length $m \cdot L$ (an exact multiple of `L`), obtaining all `m` valid length-`L` pieces requires only **`m - 1` cuts** (`0` cuts when `strip[i] == L`).
- Otherwise (not an exact multiple of `L`), obtaining $k = \lfloor \text{strip}[i] / L \rfloor$ valid length-`L` pieces costs **`k` cuts** because the leftover scrap must also be trimmed off.

Return the **maximum number of length-`L` pieces** obtainable using at most `C` cuts.

---

## Examples

### Example 1
- **Input:** `N = 2`, `strip = [9, 10]`, `L = 3`, `C = 2`
- **Output:** `3`
- **Explanation:** Cutting strip `9` twice (`9 = 3 + 3 + 3`) yields `3` pieces using `2` cuts; cutting strip `10` twice only yields `2` pieces.

### Example 2
- **Input:** `N = 3`, `strip = [3, 6, 12]`, `L = 3`, `C = 3`
- **Output:** `5`
- **Explanation:**
  - Strip `3` gives `1` piece for `0` cuts.
  - Strip `6` ($m = 2$) takes `1` cut for `2` pieces (1 cut $\to$ 2 pieces!).
  - Strip `12` ($m = 4$): spend remaining `2` cuts $\to$ `2` pieces.
  - Total = $1 + 2 + 2 = 5$ pieces.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le L \le 10^9$
- $1 \le \text{strip}[i] \le 10^9$
- $0 \le C \le 10^9$

---

## Optimal Approach (`O(N log N)`)

1. Immediately tally all strips with `strip[i] == L` (`0` cuts, `+1` piece each).
2. Separate remaining pieces with `strip[i] >= L` into:
   - **Exact multiples** (`strip[i] % L == 0` and `m = strip[i] / L >= 2`): completing a whole multiple grants **`m` pieces for `m - 1` cuts** (a `+1` bonus piece!). Sort exact multiples ascending by `m` so smaller bonuses are unlocked first!
   - If the remaining cuts `C` cannot finish an exact multiple `m` (`C < m - 1`), each cut made gives `1` piece (`+C`).
   - **Non-multiples**: every valid piece costs exactly `1` cut (up to `floor(strip[i] / L)` pieces per strip). Spend any leftover cuts on them (`+1` piece per cut).

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Greedy Sort Exact Multiples** | $O(N \log N)$ | $O(N)$ |
