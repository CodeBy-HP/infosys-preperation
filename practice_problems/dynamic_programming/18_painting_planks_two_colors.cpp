#include <iostream>
#include <vector>
#include <algorithm>
#include <array>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    // Variant A: Minimum cost to paint N planks so no color repeats > K times consecutively
    long long minCostWithMaxStreak(const vector<array<long long, 2>>& cost, int K) {
        int n = static_cast<int>(cost.size());
        if (n == 0) return 0;

        vector<vector<long long>> dp(2, vector<long long>(K + 1, INF));
        dp[0][1] = cost[0][0];
        dp[1][1] = cost[0][1];

        for (int i = 1; i < n; ++i) {
            long long best0 = *min_element(dp[0].begin() + 1, dp[0].end());
            long long best1 = *min_element(dp[1].begin() + 1, dp[1].end());

            vector<vector<long long>> nextDp(2, vector<long long>(K + 1, INF));
            nextDp[0][1] = best1 + cost[i][0];
            nextDp[1][1] = best0 + cost[i][1];

            for (int s = 2; s <= K; ++s) {
                if (dp[0][s - 1] < INF) nextDp[0][s] = dp[0][s - 1] + cost[i][0];
                if (dp[1][s - 1] < INF) nextDp[1][s] = dp[1][s - 1] + cost[i][1];
            }
            dp.swap(nextDp);
        }

        long long ans = INF;
        for (int s = 1; s <= K; ++s) {
            ans = min({ans, dp[0][s], dp[1][s]});
        }
        return ans;
    }

    // Variant B: Minimum cost to paint exact reqA planks with Color A and (n - reqA) with Color B
    long long minCostExactColorA(const vector<array<long long, 2>>& cost, int reqA) {
        long long total = 0;
        vector<long long> diffs;
        diffs.reserve(cost.size());
        for (const auto& c : cost) {
            total += c[1];
            diffs.push_back(c[0] - c[1]);
        }
        sort(diffs.begin(), diffs.end());
        for (int i = 0; i < reqA; ++i) {
            total += diffs[i];
        }
        return total;
    }
};

int main() {
    Solution sol;

    vector<array<long long, 2>> c1 = {{1, 5}, {1, 5}, {1, 5}, {2, 10}};
    assert(sol.minCostWithMaxStreak(c1, 2) == 9);  // [A, A, B, A] -> 1+1+5+2=9 or [A, B, A, A] -> 1+5+1+2=9
    assert(sol.minCostWithMaxStreak(c1, 1) == 13); // [A, B, A, B] -> 1+5+1+10=17 vs [B, A, B, A] -> 5+1+5+2=13

    vector<array<long long, 2>> c2 = {{10, 20}, {30, 200}, {400, 50}, {30, 20}};
    assert(sol.minCostExactColorA(c2, 2) == 110);

    cout << "18_painting_planks_two_colors passed all tests!\n";
    return 0;
}
