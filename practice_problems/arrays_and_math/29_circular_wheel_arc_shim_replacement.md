# P29. Circular Wheel Arc and Single Shim Replacement

**Source:** Sheet 3 — September 5, 2026 Offline In-Person Assessment (Wingspan) `[Candidate-Verified Full]`

---

## Problem Statement

A circular wheel is assembled from `N` segments whose angular spans are given by `arc[0..N-1]`. You also have replacement shims `shim[0..N-1]`, where replacing segment `i`'s arc with `shim[i]` changes the wheel's total degree sum from `sum(arc)` to `sum(arc) - arc[i] + shim[i]`.

You must replace **exact one** `arc[i]` with `shim[i]`. Both a shortfall below `360` degrees and an excess above `360` degrees incur a penalty:

$$\text{cost}(i) = |360 - \text{totalDegrees}(i)| \times \text{rate}$$

Return the **minimum possible penalty cost** across all `0 <= i < N`.

---

## Examples

### Example 1
- **Input:** `arc = [100, 120, 130]`, `shim = [115, 130, 100]`, `rate = 5`
- **Output:** `0`
- **Explanation:** Total `sum(arc) = 350`. Replacing index `1` (`120 -> 130`) yields `360` degrees, cost `|360 - 360| * 5 = 0`.

### Example 2
- **Input:** `arc = [200, 150]`, `shim = [180, 165]`, `rate = 4`
- **Output:** `20`
- **Explanation:** `sum = 350`. Replacing index `0` gives `330` (cost `120`); replacing index `1` gives `365` (cost `|360 - 365| * 4 = 20`).

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le \text{arc}[i], \text{shim}[i] \le 10^9$
- $0 \le \text{rate} \le 10^6$

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Precompute `S = sum(arc)` using 64-bit integers (`long long`), then evaluate every index `i` in `O(1)` time:

$$\min_{0 \le i < N} |360 - (S - \text{arc}[i] + \text{shim}[i])| \times \text{rate}$$

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Total Sum Sweep** | $O(N)$ | $O(1)$ |
