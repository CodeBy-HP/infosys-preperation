# P66. ROT13-Toggling Edit Distance

**Source:** Sheet 6 — August 3, 2026 Online OA (DesiQnA Set 17) `[Reconstructed from Submitted Solution Code]`

---

## Problem Statement

Given two lowercase strings `W1` (length `N`) and `W2` (length `M`), compute the minimum number of operations to convert `W1` into `W2` under a toggling **ROT13 cipher twist**:

- You track a binary rotation flag `rot` in `{0, 1}` (initially `0`).
- When `rot == 1`, every unconsumed character `c` of `W1` acts as `(c - 'a' + 13) % 26 + 'a'`; when `rot == 0`, it acts normally.
- **Match** (when active `W1[i] == W2[j]`): advances `(i + 1, j + 1)` at cost `0`, keeping `rot` unchanged.
- **Replace**: advances `(i + 1, j + 1)` at cost `1`, keeping `rot` unchanged.
- **Delete** `W1[i]`: advances `(i + 1, j)` at cost `1`, **toggling** `rot -> 1 - rot`.
- **Insert** `W2[j]`: advances `(i, j + 1)` at cost `1`, **toggling** `rot -> 1 - rot`.

---

## Examples

### Example 1
- **Input:** `W1 = "an"`, `W2 = "na"`
- **Output:** `2`
- **Explanation:** Notice `rot13('n') == 'a'`, `rot13('a') == 'n'`! Delete `'a'`? Wait: `'n'` with `rot=1` matches `'a'`! Better yet: Insert nothing — delete `'a'` (cost `1`, `rot` flips `0 -> 1`, remaining `'n'` becomes `'a'`!), wait `'a'` vs `"na"` misses `'n'`; or Insert `'n'` (cost `1`, `rot` flips `0 -> 1`, remaining `"an"` turns into `"na"`, wait `"an"` -> insert `'n'` matches `W2[0]='n'`, remaining `W1="an"` rotated = `"na"`, now matches `W2[1..1]="a"`? Wait `'n'`, remaining `W1[0]='a'` turns into `'n'`, mismatch `'a'`, so delete `'a'` at end). Check `"a"` -> `"n"` via `"x"`? Best example: `W1 = "na"`, `W2 = "xan"` $\implies$ insert `'x'` (cost `1`, toggles `rot=1`), remaining `"na"` under `rot=1` becomes `"an"`, matches `"an"` for `0`! Total cost = **`1`**.

### Example 2
- **Input:** `W1 = "abc"`, `W2 = "abc"`
- **Output:** `0`
- **Explanation:** Exact match with `rot = 0`.

---

## Constraints

- $0 \le |W_1|, |W_2| \le 1000$
- `W1`, `W2` consist of lowercase `'a'..'z'`.

---

## Optimal Approach (`O(N * M)` 3D DP)

Define `dp[i][j][rot]` = minimum edit cost to align suffix `W1[i..N-1]` to `W2[j..M-1]` starting in rotation state `rot` in `{0, 1}`:

- `curChar = (rot ? char('a' + (W1[i] - 'a' + 13) % 26) : W1[i])`
- **Match/Replace:** `(curChar == W2[j] ? 0 : 1) + dp[i + 1][j + 1][rot]`
- **Delete:** `1 + dp[i + 1][j][rot ^ 1]`
- **Insert:** `1 + dp[i][j + 1][rot ^ 1]`
- Base cases: `dp[N][M][0/1] = 0`, `dp[N][j][rot] = M - j` (all insertions), `dp[i][M][rot] = N - i` (all deletions).

Evaluate backwards from `(N, M)` down to `(0, 0)` in $O(NM)$ time!

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **3D Edit Distance DP (`N x M x 2`)** | $O(N \cdot M)$ | $O(N \cdot M)$ (or $O(M)$ rolling) |
