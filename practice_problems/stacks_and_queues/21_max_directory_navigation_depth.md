# P21. Maximum Directory Navigation Depth

**Source:** Sheet 2 — October 25, 2026 Offline In-Person Assessment (DY Patil, Pune & Multi-Center) `[Candidate-Verified Full]`

---

## Problem Statement

Given a sequence of directory navigation commands starting from the root directory (depth `0`):

- `"./"` stays in the current directory (`depth` unchanged).
- `"/folder"` (any command starting with `/` followed by a folder name) enters a subdirectory (`depth += 1`).
- `"~/"` resets to the root directory (`depth = 0`).
- `"../"` moves up to the parent directory (`depth = max(0, depth - 1)`).

Return the **maximum directory depth** reached at any point during navigation (note: also verify in exam prompts whether peak depth `maxDepth` or ending depth `currDepth` is asked).

---

## Examples

### Example 1
- **Input:** `commands = ["/alpha", "/beta", "~/", "/gamma"]`
- **Output:** `2` (peak depth) / `1` (final depth)
- **Explanation:** Depth trace is `0 -> 1 (/alpha) -> 2 (/beta) -> 0 (~/) -> 1 (/gamma)`. Maximum depth reached is `2`.

### Example 2
- **Input:** `commands = ["./", "../", "/docs", "/api", "../", "/v2"]`
- **Output:** `2`
- **Explanation:** Trace: `0 -> 0 -> 0 -> 1 -> 2 -> 1 -> 2`. Peak depth is `2`.

---

## Constraints

- $1 \le N \le 10^5$
- Each command is non-empty and matches `"./"`, `"../"`, `"~/"`, or `"/<name>"`.

---

## Optimal Approach (`O(N)` Time, `O(1)` Space)

Maintain integer counters `currDepth = 0` and `maxDepth = 0`. Process each command in a single linear pass, updating `currDepth` and taking `maxDepth = max(maxDepth, currDepth)` after each step.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Depth Counter Simulation** | $O(N)$ | $O(1)$ |
