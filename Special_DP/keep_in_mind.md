## State Flip DP

Whenever a DP problem gives you **one massive constraint ($\le 10^9$ or $10^6$)** paired with **one small constraint ($\le 1000$)**, you have the exact blueprint for **State-Flip DP**:

1. Write down your natural DP signature: `solve(index, HUGE_PARAM) -> SMALL_ANSWER`.
2. Swap them: `solve(index, SMALL_ANSWER) -> BEST_HUGE_PARAM`.
3. Notice that the optimization direction flips (`max` becomes `min`, or `min` becomes `max`) because you want the **best possible resource** for a fixed small count.

Here are **3 famous OA problems**—from a clean warm-up to a true Infosys SP boss problem—where normal DP crashes and this exact flip is the magic key.

---

### 1. Knapsack with Giant Capacity *(AtCoder DP-E — The Purest Mirror)*

**Problem:** You have $N \le 100$ items. Each item has weight $w_i \le 10^9$ and value $v_i \le 10^3$. Your bag holds weight up to $W \le 10^9$. Maximize total value.

* **Why Normal DP Dies:**
`maxVal(i, weightLeft)` needs a table of size $100 \times 10^9$ $\rightarrow$ **Memory Limit Exceeded**.
* **The State Flip:**
Total value can be at most $100 \times 1000 = 10^5$ (small!). Swap `weight` and `value`:
`minWeight(i, targetVal)` = **minimum total weight** needed from items `0..i` to achieve **exact value `targetVal**`.
*(Notice: maximizing value became **minimizing weight**!)*

```cpp
int n;
const long long INF = 1e15;
vector<vector<long long>> memo;

// Returns MINIMUM weight needed using items 0..i to get exact value `v`
long long minWeight(int i, int v, const vector<long long>& wt, const vector<int>& val) {
    if (v == 0) return 0;      // Base case 1: 0 value costs 0 weight (MUST come first!)
    if (i < 0)  return INF;    // Base case 2: no items left, still need value -> impossible

    if (memo[i][v] != -1) return memo[i][v];

    // Choice 1: Not-Pick item i
    long long notPick = minWeight(i - 1, v, wt, val);

    // Choice 2: Pick item i (only if its value doesn't exceed `v`)
    long long pick = INF;
    if (val[i] <= v) {
        pick = wt[i] + minWeight(i - 1, v - val[i], wt, val);
    }

    return memo[i][v] = min(notPick, pick);
}

int knapsackGiantW(long long W, const vector<long long>& wt, const vector<int>& val) {
    n = wt.size();
    int maxV = n * 1000;
    memo.assign(n, vector<long long>(maxV + 1, -1));

    // Scan from highest possible value down; first one that fits in W is the answer!
    for (int v = maxV; v >= 0; --v) {
        if (minWeight(n - 1, v, wt, val) <= W) return v;
    }
    return 0;
}

```

---

### 2. Make Array Strictly Increasing *(LeetCode 1187 — Classic Hard OA)*

**Problem:** Given `arr1` ($N \le 2000$) and `arr2` ($M \le 2000$) with values up to **$10^9$**, in one operation you can replace any `arr1[i]` with any element from `arr2`. Return the **minimum operations** to make `arr1` strictly increasing (or `-1`).

* **Why Normal DP Dies:**
To know if `arr1[i]` is valid, normal DP tracks the previous element's value: `minOps(i, prevValue)`. Because values go up to $10^9$, the state space is $2000 \times 10^9$ $\rightarrow$ **Impossible**.
* **The State Flip:**
The number of operations `ops` is at most $N \le 2000$! Swap `prevValue` and `ops`:
`minEndVal(i, ops)` = **smallest possible value** `arr1[i]` can take after making prefix `0..i` strictly increasing using **exact `ops` replacements**.
*(Why smallest? Because a smaller `arr1[i]` makes it as easy as possible for `arr1[i + 1]` to be strictly greater!)*

```cpp
int n;
const int INF = 1e9 + 7;
vector<vector<int>> memo;

// Returns SMALLEST valid ending value at index `i` using exact `ops` replacements
int minEndVal(int i, int ops, const vector<int>& arr1, const vector<int>& arr2) {
    if (i < 0) return (ops == 0) ? -1 : INF; // Empty prefix ends at -1 with 0 ops
    if (memo[i][ops] != -2) return memo[i][ops];

    int best = INF;

    // Choice 1: Keep arr1[i] (0 ops spent at index i)
    int prevKeep = minEndVal(i - 1, ops, arr1, arr2);
    if (prevKeep < arr1[i]) {
        best = min(best, arr1[i]);
    }

    // Choice 2: Replace arr1[i] with smallest element in arr2 strictly > prevReplace
    if (ops >= 1) {
        int prevReplace = minEndVal(i - 1, ops - 1, arr1, arr2);
        if (prevReplace < INF) {
            auto it = upper_bound(arr2.begin(), arr2.end(), prevReplace);
            if (it != arr2.end()) {
                best = min(best, *it);
            }
        }
    }

    return memo[i][ops] = best;
}

int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
    sort(arr2.begin(), arr2.end());
    arr2.erase(unique(arr2.begin(), arr2.end()), arr2.end());

    n = arr1.size();
    memo.assign(n, vector<int>(n + 1, -2));

    // Smallest `ops` that produces a valid ending value (< INF) at n - 1
    for (int ops = 0; ops <= n; ++ops) {
        if (minEndVal(n - 1, ops, arr1, arr2) < INF) return ops;
    }
    return -1;
}

```

---

### 3. Longest Common Subsequence with One Giant String *(Infosys SP Boss Twist)*

**Problem:** Find the Longest Common Subsequence (LCS) length between String `A` of length **$N \le 10^6$** and String `B` of length **$M \le 1000$**.

* **Why Normal DP Dies:**
Standard `lcs(i, j)` takes $\mathcal{O}(N \cdot M) = 10^6 \times 1000 = 10^9$ operations $\rightarrow$ **Time Limit Exceeded**.
* **The Mind-Bending State Flip:**
Notice that the LCS length `k` can **never exceed `M` ($\le 1000$)**! Swap `index_in_A` ($10^6$) with `lcs_length_k` ($1000$):
`minIdxInA(j, k)` = **earliest index in giant string `A**` where we can finish matching a subsequence of **exact length `k**` chosen from `B[0..j]`.
* Instead of scanning `A` one character at a time, we precompute a jump table `nextPos[pos][c]` = next index $\ge \text{pos}$ in `A` containing character `c`, jumping across millions of characters in $\mathcal{O}(1)$!



```cpp
int N, M;
vector<vector<int>> memo;
vector<array<int, 26>> nextPos; // nextPos[i][c] = earliest index >= i in A with char c

// Returns EARLIEST index in A (0..N-1) that forms a common subsequence of length `k` from B[0..j]
int minIdxInA(int j, int k, const string& B) {
    if (k == 0) return -1; // Base case 1: length 0 finishes before index 0 of A
    if (j < 0)  return N;  // Base case 2: B exhausted, still need k > 0 -> impossible (N)

    if (memo[j][k] != -2) return memo[j][k];

    // Choice 1: Skip B[j]
    int skip = minIdxInA(j - 1, k, B);

    // Choice 2: Match B[j] at the earliest possible position in A after previous match
    int take = N;
    int prevEnd = minIdxInA(j - 1, k - 1, B);
    if (prevEnd + 1 < N) {
        take = nextPos[prevEnd + 1][B[j] - 'a'];
    }

    return memo[j][k] = min(skip, take);
}

int lcsOneGiantString(const string& A, const string& B) {
    N = A.size();
    M = B.size();

    // Build O(26 * N) jump table right-to-left
    nextPos.assign(N + 1, {});
    nextPos[N].fill(N);
    for (int i = N - 1; i >= 0; --i) {
        nextPos[i] = nextPos[i + 1];
        nextPos[i][A[i] - 'a'] = i;
    }

    memo.assign(M, vector<int>(M + 1, -2));

    // Largest `k` that finishes inside A (< N) is the LCS length!
    for (int k = M; k >= 1; --k) {
        if (minIdxInA(M - 1, k, B) < N) return k;
    }
    return 0;
}

```

*(Time complexity drops from $\mathcal{O}(10^9)$ down to $\mathcal{O}(26N + M^2) \approx 2.7 \times 10^7$—passing in under 50 ms!)*

---

### The Pattern Across All 4 Problems

| Problem | Huge Parameter ($\rightarrow$ Return Value) | Small Answer ($\rightarrow$ DP Index) | Base Case Order |
| --- | --- | --- | --- |
| **Refueling (Variant B)** | `fuelReach` ($\le 10^9$) | `stops` ($\le 500$) | `if (k == 0) return startFuel;` first |
| **Knapsack 2** | `weight` ($\le 10^9$) | `value` ($\le 10^5$) | `if (v == 0) return 0;` first |
| **Strictly Increasing** | `arrValue` ($\le 10^9$) | `ops` ($\le 2000$) | `if (i < 0) return (ops == 0) ? -1 : INF;` |
| **Giant-String LCS** | `indexInA` ($\le 10^6$) | `lcsLen` ($\le 1000$) | `if (k == 0) return -1;` first |