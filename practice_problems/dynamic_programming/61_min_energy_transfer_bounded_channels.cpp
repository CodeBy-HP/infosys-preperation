#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    long long minEnergyTransfer(int N, const vector<int>& d, const vector<int>& cnt) {
        vector<long long> dp(N + 1, INF);
        dp[0] = 0;

        int k = static_cast<int>(d.size());
        for (int i = 0; i < k; ++i) {
            int rem = cnt[i];
            for (int p = 1; rem > 0; p <<= 1) {
                int take = min(p, rem);
                rem -= take;

                long long weight = 1LL * take * d[i];
                if (weight > N) continue;
                long long cost = 1LL * take * (d[i] + 1);

                for (int w = N; w >= static_cast<int>(weight); --w) {
                    if (dp[w - weight] < INF) {
                        dp[w] = min(dp[w], dp[w - weight] + cost);
                    }
                }
            }
        }

        return dp[N] >= INF / 2 ? -1 : dp[N];
    }
};

int main() {
    Solution sol;
    assert(sol.minEnergyTransfer(10, {2, 5, 3}, {2, 2, 1}) == 12);
    assert(sol.minEnergyTransfer(7, {2, 4}, {3, 3}) == -1);
    assert(sol.minEnergyTransfer(6, {1, 3}, {5, 1}) == 10); // 3 + 1 + 1 + 1 = 6 (4 transfers -> 10)
    assert(sol.minEnergyTransfer(6, {1, 3}, {5, 2}) == 8);  // 3 + 3 = 6 (2 transfers -> 8)
    cout << "61_min_energy_transfer_bounded_channels passed all tests!\n";
    return 0;
}
