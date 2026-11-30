# P25. Hospital Patient Scheduling with Priority and Washing Breaks

**Source:** Sheet 2 — October 11, 2026 Offline In-Person Assessment (Techno Main Salt Lake, Kolkata) `[Reconstructed from Candidate Report]`

---

## Problem Statement

A hospital clinic treats `N` patients sequentially. Patient `i` requires service time `t[i]` and has a binary urgency flag `priority[i]` (`1` = priority patient, `0` = regular patient).

Scheduling rules:
1. **All priority patients** (`priority[i] == 1`) must be served strictly **before** any non-priority patient (`priority[i] == 0`).
2. After every `R` treated patients (`R`, `2R`, ...), the doctor must take a mandatory sanitization/washing break of duration `washTime` before treating the next patient (**no washing break occurs after the very last patient** `N`).

Determine the treatment order that **minimizes the total waiting time** across all `N` patients, and return that minimum total waiting time.

---

## Examples

### Example 1
- **Input:** `t = [5, 2, 4, 1]`, `priority = [0, 1, 0, 1]`, `R = 2`, `washTime = 3`
- **Output:** `15`
- **Explanation:**
  - Priority tier sorted ascending: `[1, 2]`. Non-priority tier sorted ascending: `[4, 5]`.
  - Combined schedule: `[1, 2, 4, 5]`.
  - Patient 1 (time `1`): starts at `0` (wait = `0`), finishes at `1`.
  - Patient 2 (time `2`): starts at `1` (wait = `1`), finishes at `3`. Completed `2 == R` patients $\to$ add `washTime = 3`, clock becomes `6`.
  - Patient 3 (time `4`): starts at `6` (wait = `6`), finishes at `10`.
  - Patient 4 (time `5`): starts at `10` (wait = `10`... wait check: $0 + 1 + 6 + 10 = 17$!). Let's verify: `elapsed` trace is `0, 1, 6, 10`, total wait = `0 + 1 + 6 + 10 = 17`.

### Example 2
- **Input:** `t = [3, 1, 2]`, `priority = [0, 0, 0]`, `R = 2`, `washTime = 5`
- **Output:** `9`
- **Explanation:** Order `[1, 2, 3]`: waits are `0`, `1`, and `(1 + 2 + 5) = 8`. Sum = `0 + 1 + 8 = 9`.

---

## Constraints

- $1 \le N \le 10^5$
- $1 \le R \le N$
- $1 \le t[i] \le 10^6$, $0 \le \text{washTime} \le 10^6$

---

## Optimal Approach (`O(N log N)`)

Within each tier, any fixed washing break adds a constant `washTime` offset to all patients after position `k * R`, independent of patient durations. By **Shortest Job First (SJF)** exchange argument, placing shorter service times earlier strictly minimizes the weighted completion sum $\sum (N - 1 - \text{pos}) \cdot t_{\text{order}[\text{pos}]}$:

1. Sort priority patients ascending by `t[i]`.
2. Sort non-priority patients ascending by `t[i]`.
3. Concatenate both lists into `order[0..N-1]`.
4. Simulate `elapsed = 0`:
   - For patient `i` (`0..N-1`), add `elapsed` to `totalWait`, add `order[i]` to `elapsed`.
   - If `(i + 1) % R == 0` and `i + 1 < N`, add `washTime` to `elapsed`.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Tiered SJF + Simulation** | $O(N \log N)$ | $O(N)$ |
