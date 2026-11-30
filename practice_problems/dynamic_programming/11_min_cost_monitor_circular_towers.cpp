#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = 1e18;

public:
    long long minCostMonitorCircularTowers(const vector<long long>& cost, const vector<int>& indicator) {
        int n = cost.size();
        if (n == 0) return 0;

        auto rad = [&](int i) { return indicator[i] == 1 ? 2 : 1; };

        // Candidate guards capable of covering tower 0 (at most 5 indices)
        vector<int> candidates;
        for (int i = 0; i < n; i++) {
            int dist = min(i, n - i);
            if (dist <= rad(i)) {
                candidates.push_back(i);
            }
        }

        long long globalAns = INF;

        for (int g : candidates) {
            int rg = rad(g);
            int coveredByG = 1 + 2 * rg;
            if (coveredByG >= n) {
                globalAns = min(globalAns, cost[g]);
                continue;
            }

            // Uncovered arc starts clockwise at L and has length M
            int L = (g + rg + 1) % n;
            int M = n - coveredByG;

            // Map every tower j != g to its covered interval [l, r] inside [0 .. M-1]
            vector<vector<pair<int, long long>>> byRight(M);
            for (int j = 0; j < n; j++) {
                if (j == g) continue;
                int rj = rad(j);
                int minPos = M, maxPos = -1;
                for (int d = -rj; d <= rj; d++) {
                    int t = ((j + d) % n + n) % n;
                    int pos = (t - L + n) % n;
                    if (pos < M) {
                        minPos = min(minPos, pos);
                        maxPos = max(maxPos, pos);
                    }
                }
                if (maxPos != -1) {
                    byRight[maxPos].push_back({minPos, cost[j]});
                }
            }

            // Linear DP: dp[p] = min cost to cover prefix [0 .. p-1]
            vector<long long> dp(M + 1, INF);
            dp[0] = 0;
            for (int r = 0; r < M; r++) {
                for (const auto& interval : byRight[r]) {
                    int l = interval.first;
                    long long c = interval.second;
                    long long bestPrev = INF;
                    for (int x = l; x <= r; x++) {
                        bestPrev = min(bestPrev, dp[x]);
                    }
                    if (bestPrev < INF) {
                        dp[r + 1] = min(dp[r + 1], bestPrev + c);
                    }
                }
            }

            if (dp[M] < INF) {
                globalAns = min(globalAns, cost[g] + dp[M]);
            }
        }

        return globalAns;
    }
};

int main() {
    Solution sol;
    assert(sol.minCostMonitorCircularTowers({1, 1, 1, 1, 1}, {0, 0, 0, 0, 0}) == 2);
    assert(sol.minCostMonitorCircularTowers({1, 1, 1, 1, 1}, {1, 0, 0, 0, 0}) == 1);
    assert(sol.minCostMonitorCircularTowers({3, 4, 4, 4, 4}, {1, 0, 0, 0, 0}) == 3);
    assert(sol.minCostMonitorCircularTowers({1, 1, 1, 1, 1, 1}, {0, 0, 0, 0, 0, 0}) == 2);
    cout << "11_min_cost_monitor_circular_towers passed all tests!\n";
    return 0;
}
