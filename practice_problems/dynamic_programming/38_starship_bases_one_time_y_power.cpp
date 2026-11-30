#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    long long minStarshipCost(const vector<long long>& x,
                              const vector<long long>& y,
                              const vector<long long>& e,
                              const vector<long long>& r) {
        int n = static_cast<int>(x.size());
        if (n <= 1) return 0;

        vector<array<long long, 2>> dp(n, {INF, INF});
        dp[0][0] = 0;

        for (int j = 1; j < n; ++j) {
            for (int i = 0; i < j; ++i) {
                if (x[i] > x[j]) continue;
                long long jumpCost = e[j] * x[i] + r[j];

                if (y[i] >= y[j]) {
                    if (dp[i][0] < INF) dp[j][0] = min(dp[j][0], dp[i][0] + jumpCost);
                    if (dp[i][1] < INF) dp[j][1] = min(dp[j][1], dp[i][1] + jumpCost);
                } else {
                    if (dp[i][0] < INF) dp[j][1] = min(dp[j][1], dp[i][0] + jumpCost);
                }
            }
        }

        long long ans = min(dp[n - 1][0], dp[n - 1][1]);
        return ans >= INF / 2 ? -1 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minStarshipCost({1, 2, 4}, {5, 8, 3}, {0, 3, 2}, {0, 1, 5}) == 7);
    assert(sol.minStarshipCost({1, 3, 5}, {2, 6, 4}, {0, 2, 1}, {0, 1, 2}) == 3);
    // 0 -> 2 directly uses 1 Y-power: cost e[2]*x[0] + r[2] = 1*1 + 1 = 2 (while 0 -> 1 -> 2 needs 2 powers, invalid)
    assert(sol.minStarshipCost({1, 2, 3}, {1, 5, 9}, {0, 1, 1}, {0, 1, 1}) == 2);
    // Unreachable due to x constraint: x[0] > x[2] and x[1] > x[2]
    assert(sol.minStarshipCost({5, 6, 2}, {5, 4, 1}, {0, 1, 1}, {0, 1, 1}) == -1);
    cout << "38_starship_bases_one_time_y_power passed all tests!\n";
    return 0;
}
