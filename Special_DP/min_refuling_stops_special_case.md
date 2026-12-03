**Minimum Number of Refueling Stops** *(Infosys SP/DSE OA Exact PYQ — Max-Heap Greedy / Dynamic Programming)*

### Problem Statement

A car travels from a starting position (`mile 0`) to a destination located `target` miles east of the start. Along the highway, there are $N$ gas stations, given in strictly increasing order of distance from the start:


$$\text{stations}[i] = [\text{position}_i, \text{fuel}_i]$$


where $\text{position}_i$ is the distance (in miles) east of the starting position, and $\text{fuel}_i$ is the amount of fuel (in liters) available at station $i$.

The car starts with an infinite-capacity fuel tank containing `startFuel` liters initially, and consumes **1 liter of fuel per mile** traveled. If the car reaches a gas station with `0` liters remaining, it may still refuel there; similarly, if it reaches `target` with `0` liters remaining, it successfully arrives.

Depending on your Infosys OA test slot, return the **minimum number of refueling stops** required to reach `target` (or `-1` if the destination cannot be reached):

* **Variant A (Standard — LeetCode 871):**
You may refuel at any subset of gas stations you can reach.
* **Variant B (Infosys Twist — No Consecutive Refuels):**
You are **forbidden from refueling at two consecutive gas stations** in the list—that is, if you refuel at station $i$, you **must skip** station $i + 1$ (your next refuel can only be at station $i + 2$ or later).

---

### Input Format

* The first line contains three space-separated integers `target`, `startFuel`, and $N$.
* The next $N$ lines each contain two space-separated integers $\text{position}_i$ and $\text{fuel}_i$, sorted in strictly ascending order of $\text{position}_i$.

### Output Format

* Print a single integer — the minimum number of refueling stops needed to reach `target`, or `-1` if unreachable.

---

### Constraints

* $1 \le \text{target}, \text{startFuel} \le 10^9$
* $0 \le N \le 500$ *(for Variant B; up to $10^5$ in Variant A)*
* $0 < \text{position}_0 < \text{position}_1 < \dots < \text{position}_{N - 1} < \text{target}$
* $1 \le \text{fuel}_i \le 10^9$

---

### Sample Test Cases

* **Sample 1 (Standard Refueling — Both Variants Agree):**
* **Input:**
```text
100 10 4
10 60
20 30
30 30
60 40

```


* **Output (Variant A & Variant B):** `2`
* **Explanation:**
* Start with `10` liters $\rightarrow$ reach station `0` (`[10, 60]`), refuel `+60` $\rightarrow$ total fuel `70` (reaches mile `70`).
* Skip stations `1` and `2`, reach station `3` (`[60, 40]`), refuel `+40` $\rightarrow$ total fuel `110 >= 100`.
* Stations `0` and `3` are non-consecutive, so both variants take **`2`** stops.






* **Sample 2 (No-Consecutive Trap Forces Failure in Variant B):**
* **Input:**
```text
75 20 4
10 10
20 30
50 25
55 20

```


* **Output (Variant A):** `2`
* **Explanation:** Start with `20` $\rightarrow$ refuel at station `1` (`[20, 30]`, total `50`) $\rightarrow$ refuel at station `2` (`[50, 25]`, total `75 >= 75`).


* **Output (Variant B):** `-1`
* **Explanation:** Taking station `1` (`total = 50`) forbids taking station `2` (`mile 50`), and station `3` (`mile 55`) is out of range. Taking station `0` (`[10, 10]`, `total = 30`) also falls short of mile `50`.




* **Sample 3 (Variant B Bypasses Adjacent Station for an Alternative):**
* **Input:**
```text
75 25 4
10 15
25 30
50 25
55 20

```


* **Output (Variant A):** `2`
* **Explanation:** Refuel at station `1` (`[25, 30]`, total `55`) and station `2` (`[50, 25]`, total `80 >= 75`).


* **Output (Variant B):** `2`
* **Explanation:** After refueling at station `1` (`[25, 30]`, total `55`), station `2` is skipped, and the car just reaches station `3` (`[55, 20]`, total `75 >= 75`) in **`2`** non-consecutive stops.





How would you tackle Variant A first, and why does that greedy strategy break when the "no consecutive refuels" rule in Variant B is added?