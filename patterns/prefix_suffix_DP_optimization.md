### Pattern 1: Left-Right Sweep Decoupling (`|x - y| * K` Cost)

**Problem — Grid Signal Routing with Column Shift Loss** *(LeetCode 1937 Exact Variant)*

You are given an $R \times C$ grid `val` ($1 \le R \cdot C \le 10^5$) and a shift penalty factor $K$ ($0 \le K \le 10^5$). Pick **one cell from each row** (`0` to `R - 1`) to maximize total score. Picking column $c_1$ in row `r - 1` and column $c_2$ in row `r` subtracts $K \times \vert{}c_1 - c_2\vert{}$ from your score.

* **Why Naive DP TLEs ($\mathcal{O}(R \cdot C^2)$):** When $R = 10, C = 10^4$, checking every previous column `prevC` for every current column `c` takes $10^9$ operations.
* **How to Decouple ($\mathcal{O}(R \cdot C)$):** Just like `goUp` and `goDown` in the gears problem, split the column transition into two 1-step sweeps across the previous row `dp`:
* `leftBest[c]` = best score arriving at column `c` from **at or left of `c**` (`max(dp[c], leftBest[c - 1] - K)`).
* `rightBest[c]` = best score arriving at column `c` from **at or right of `c**` (`max(dp[c], rightBest[c + 1] - K)`).



```cpp
long long maxGridScore(int R, int C, long long K, const vector<vector<long long>>& val) {
    vector<long long> dp = val[0];

    for (int r = 1; r < R; ++r) {
        vector<long long> leftBest(C), rightBest(C);

        leftBest[0] = dp[0];
        for (int c = 1; c < C; ++c)
            leftBest[c] = max(dp[c], leftBest[c - 1] - K);

        rightBest[C - 1] = dp[C - 1];
        for (int c = C - 2; c >= 0; --c)
            rightBest[c] = max(dp[c], rightBest[c + 1] - K);

        for (int c = 0; c < C; ++c)
            dp[c] = val[r][c] + max(leftBest[c], rightBest[c]);
    }
    return *max_element(dp.begin(), dp.end());
}

```

---

### Pattern 2: Top-2 Extremes Decoupling (`y != x` Exclusion Constraint)

**Problem — Microservice Tier Assignment** *(Paint House II / LeetCode 1289 Variant)*

You have $N$ sequential microservices ($1 \le N \le 10^4$) and $K$ server tiers ($2 \le K \le 10^3$). Assigning service `i` to tier `k` costs `cost[i][k]`. To prevent cascading failures, **no two adjacent services may run on the same tier** ($t_i \neq t_{i-1}$). Find the minimum total deployment cost.

* **Why Naive DP TLEs ($\mathcal{O}(N \cdot K^2)$):** Looping over all $K - 1$ other tiers for each `(i, k)` pair takes $10^4 \times 10^3 \times 10^3 = 10^{10}$ operations.
* **How to Decouple ($\mathcal{O}(N \cdot K)$):** You never need to scan all $K$ tiers of the previous row. Before building row `i`, find only the **smallest (`min1`)** and **second-smallest (`min2`)** values in the previous row `dp`. For tier `k`, the cheapest valid previous tier is simply `min2` if `k == min1Idx`, and `min1` otherwise.

```cpp
long long minDeploymentCost(int N, int K, const vector<vector<long long>>& cost) {
    vector<long long> dp = cost[0];

    for (int i = 1; i < N; ++i) {
        long long min1 = 1e18, min2 = 1e18;
        int min1Idx = -1;

        // O(K) pre-pass: decouple the previous row into just 2 numbers
        for (int k = 0; k < K; ++k) {
            if (dp[k] < min1) {
                min2 = min1;
                min1 = dp[k];
                min1Idx = k;
            } else if (dp[k] < min2) {
                min2 = dp[k];
            }
        }

        vector<long long> nextDp(K);
        for (int k = 0; k < K; ++k) {
            long long bestPrev = (k == min1Idx) ? min2 : min1;
            nextDp[k] = cost[i][k] + bestPrev;
        }
        dp = move(nextDp);
    }
    return *min_element(dp.begin(), dp.end());
}

```

---

### Pattern 3: Sliding-Window Deque Decoupling (`|x - y| <= D` Max/Min)

**Problem — Submarine Depth Navigation with Thruster Limit**

A submarine travels across $N$ ocean zones ($1 \le N \le 10^4$) at discrete depth levels $1 \dots H$ ($1 \le H \le 10^3$). Collecting data at zone `i`, depth `h` yields `gain[i][h]`. Between consecutive zones, thrusters can change depth by **at most $D$ levels** ($\vert{}h_i - h_{i-1}\vert{} \le D$). Maximize total data collected.

* **Why Naive DP TLEs ($\mathcal{O}(N \cdot H \cdot D)$):** When $D = 500$, scanning `[h - D, h + D]` for each `(i, h)` takes $5 \times 10^9$ operations.
* **How to Decouple ($\mathcal{O}(N \cdot H)$):** As `h` moves from `1` to `H`, the valid previous depth window `[h - D, h + D]` simply slides right by 1 unit. A **monotonic decreasing deque** maintains the maximum of that window in $\mathcal{O}(1)$ amortized time per depth.

```cpp
long long maxSubmarineGain(int N, int H, int D, const vector<vector<long long>>& gain) {
    vector<long long> dp(H + 1, 0);
    for (int h = 1; h <= H; ++h) dp[h] = gain[0][h];

    for (int i = 1; i < N; ++i) {
        vector<long long> nextDp(H + 1, 0);
        deque<int> dq; // Stores indices `y` in decreasing order of dp[y]
        int ptr = 1;   // Next right-boundary element to push into window

        for (int h = 1; h <= H; ++h) {
            int rightLimit = min(H, h + D);
            while (ptr <= rightLimit) {
                while (!dq.empty() && dp[dq.back()] <= dp[ptr]) dq.pop_back();
                dq.push_back(ptr++);
            }
            while (!dq.empty() && dq.front() < h - D) dq.pop_front();

            nextDp[h] = gain[i][h] + dp[dq.front()];
        }
        dp = move(nextDp);
    }
    return *max_element(dp.begin() + 1, dp.end());
}

```

---

### Pattern 4: Prefix-Sum Decoupling (`|x - y| <= D` Counting Ways)

**Problem — Smooth Signal Waveform Generator**

Count how many integer arrays `a[0..N-1]` ($1 \le N \le 10^4$) exist such that every element satisfies $1 \le a[i] \le M$ ($1 \le M \le 10^3$) and consecutive elements differ by at most $D$ ($\vert{}a[i] - a[i - 1]\vert{} \le D$). Return the count modulo $10^9 + 7$.

* **Why Naive DP TLEs ($\mathcal{O}(N \cdot M \cdot D)$):** Summing `dp[i - 1][y]` over `y` in `[m - D, m + D]` takes up to $10^{10}$ additions.
* **How to Decouple ($\mathcal{O}(N \cdot M)$):** Build a 1D prefix sum array `pref[1..M]` of the previous row `dp` before computing row `i`. Any contiguous range sum `[L, R]` then collapses to `(pref[R] - pref[L - 1] + MOD) % MOD` in $\mathcal{O}(1)$.

```cpp
int countSmoothWaveforms(int N, int M, int D) {
    const int MOD = 1e9 + 7;
    vector<long long> dp(M + 1, 1); // Base case: 1 way for each starting value 1..M
    dp[0] = 0;

    for (int i = 1; i < N; ++i) {
        vector<long long> pref(M + 1, 0);
        for (int m = 1; m <= M; ++m)
            pref[m] = (pref[m - 1] + dp[m]) % MOD;

        vector<long long> nextDp(M + 1, 0);
        for (int m = 1; m <= M; ++m) {
            int L = max(1, m - D);
            int R = min(M, m + D);
            nextDp[m] = (pref[R] - pref[L - 1] + MOD) % MOD;
        }
        dp = move(nextDp);
    }

    long long ans = 0;
    for (int m = 1; m <= M; ++m) ans = (ans + dp[m]) % MOD;
    return ans;
}

```

---

### Quick Recognition Table for Exam Day

| Inner Loop Bottleneck | Decoupling Tool | Complexity Drop |
| --- | --- | --- |
| `min/max` with linear distance `|x - y| * K` | **Left & Right 1-step sweeps** | $\mathcal{O}(N \cdot K^2) \to \mathcal{O}(N \cdot K)$ |
| `min/max` over all `y != x` | **Track `min1` & `min2**` of previous row | $\mathcal{O}(N \cdot K^2) \to \mathcal{O}(N \cdot K)$ |
| `min/max` over bounded window `|x - y| <= D` | **Monotonic deque** sliding window | $\mathcal{O}(N \cdot K \cdot D) \to \mathcal{O}(N \cdot K)$ |
| **Count ways** over bounded window `|x - y| <= D` | **1D Prefix Sum** of previous row | $\mathcal{O}(N \cdot K \cdot D) \to \mathcal{O}(N \cdot K)$ |