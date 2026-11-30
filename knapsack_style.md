## Bounded Knapsack

class Solution {
    static constexpr long long INF = 1e15;

    long long solve(int idx, int W, const vector<int>& d, const vector<int>& cnt,
                    vector<vector<long long>>& dp) {
        if (W <= 0) return 0;                 // Check BEFORE indexing dp
        if (idx == (int)d.size()) return INF; // Exhausted all K channels
        if (dp[idx][W] != -1) return dp[idx][W];

        // Option 1: Skip this channel completely (no activation cost)
        long long best = solve(idx + 1, W, d, cnt, dp);

        // Option 2: Use this channel c times (1 <= c <= cnt[idx])
        if (d[idx] > 0) {
            for (int c = 1; c <= cnt[idx]; c++) {
                long long energy = 1LL * d[idx] * c;
                int nextW = (energy >= W) ? 0 : (int)(W - energy);

                long long take = solve(idx + 1, nextW, d, cnt, dp) + d[idx] + c;
                best = min(best, take);

                if (energy >= W) break; // Further uses only add cost
            }
        }

        return dp[idx][W] = best;
    }

public:
    long long minEnergyCost(int N, vector<int>& d, vector<int>& cnt) {
        int K = d.size();
        vector<vector<long long>> dp(K, vector<long long>(N + 1, -1));

        long long ans = solve(0, N, d, cnt, dp);
        return (ans >= INF) ? -1 : ans;
    }
};


## Bounded knapsack 

class Solution {
    static constexpr long long MOD = 1e9 + 7;

    long long solve(int idx, int target, const vector<int>& coins,
                    const vector<int>& cnt, const vector<int>& nextIdx,
                    vector<vector<long long>>& dp) {
        if (target == 0) return 1;
        if (idx == (int)coins.size()) return 0;
        if (dp[idx][target] != -1) return dp[idx][target];

        // Option 1: Skip this denomination (no gap restriction triggered)
        long long ways = solve(idx + 1, target, coins, cnt, nextIdx, dp);

        // Option 2: Take i coins of coins[idx] and jump to nextIdx[idx]
        for (int i = 1; i <= cnt[idx]; i++) {
            int sum = coins[idx] * i;
            if (sum > target) break;
            ways = (ways + solve(nextIdx[idx], target - sum, coins, cnt, nextIdx, dp)) % MOD;
        }

        return dp[idx][target] = ways;
    }

public:
    int countCombinations(vector<int>& coins, vector<int>& cnt, int amount, int D) {
        int n = coins.size();

        // 1. Sort coins and cnt together
        vector<pair<int, int>> items(n);
        for (int i = 0; i < n; i++) items[i] = {coins[i], cnt[i]};
        sort(items.begin(), items.end());

        for (int i = 0; i < n; i++) {
            coins[i] = items[i].first;
            cnt[i]   = items[i].second;
        }

        // 2. Precompute the first valid index >= idx + 1 with gap >= D
        vector<int> nextIdx(n);
        for (int i = 0; i < n; i++) {
            nextIdx[i] = lower_bound(coins.begin() + i + 1, coins.end(), coins[i] + D) - coins.begin();
        }

        vector<vector<long long>> dp(n, vector<long long>(amount + 1, -1));
        return (int)solve(0, amount, coins, cnt, nextIdx, dp);
    }
};


## minimum possible absolute difference with Resonance

int solve(int idx, int sumA, int sumB, int prev) {
    // Base case: all stones are placed -> check how far apart the two baskets are
    if (idx == n) return abs(sumA - sumB);

    // Choice 1: Drop in Basket A (add +R if previous stone was also in A)
    int gainA = stones[idx] + (prev == 0 ? R : 0);
    int putA  = solve(idx + 1, sumA + gainA, sumB, 0);

    // Choice 2: Drop in Basket B (add +R if previous stone was also in B)
    int gainB = stones[idx] + (prev == 1 ? R : 0);
    int putB  = solve(idx + 1, sumA, sumB + gainB, 1);

    // We want the smallest final gap
    return min(putA, putB);
}
// Start with: solve(0, 0, 0, -1)



int solve(int idx, int diff, int prev) {
    if (idx == n) return abs(diff);

    int gainA = stones[idx] + (prev == 0 ? R : 0);
    int putA  = solve(idx + 1, diff + gainA, 0);

    int gainB = stones[idx] + (prev == 1 ? R : 0);
    int putB  = solve(idx + 1, diff - gainB, 1);

    return min(putA, putB);
}

// Start at idx = 0, diff = 0, prev = 2 ("none")
return solve(0, 0, 2);


## No of permutations

int solve(int rem, const vector<int>& nums, vector<int>& dp) {
    if (rem == 0) return 1;        // Reached 0: found 1 valid sequence
    if (dp[rem] != -1) return dp[rem];

    int ways = 0;
    for (int x : nums) {
        if (x <= rem) {            // Don't overshoot below 0
            ways += solve(rem - x, nums, dp);
        }
    }
    return dp[rem] = ways;
}

int combinationSum4(vector<int>& nums, int target) {
    vector<int> dp(target + 1, -1);
    return solve(target, nums, dp);
}