#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = 1e18;

public:
    long long minCostGearJourney(const vector<pair<long long, long long>>& segments, int G, long long s) {
        int n = segments.size();
        if (n == 0) return 0;

        vector<long long> dp(G + 1, 0);
        for (int g = 1; g <= G; g++) {
            dp[g] = abs(segments[0].first - g) * segments[0].second;
        }

        for (int i = 1; i < n; i++) {
            vector<long long> pref(G + 1, INF), suff(G + 2, INF), nextDp(G + 1, INF);

            pref[1] = dp[1];
            for (int g = 2; g <= G; g++) {
                pref[g] = min(pref[g - 1] + s, dp[g]);
            }

            suff[G] = dp[G];
            for (int g = G - 1; g >= 1; g--) {
                suff[g] = min(suff[g + 1] + s, dp[g]);
            }

            for (int g = 1; g <= G; g++) {
                long long rideCost = abs(segments[i].first - g) * segments[i].second;
                nextDp[g] = min(pref[g], suff[g]) + rideCost;
            }
            dp.swap(nextDp);
        }

        return *min_element(dp.begin() + 1, dp.end());
    }
};

int main() {
    Solution sol;
    assert(sol.minCostGearJourney({{2, 5}, {4, 3}}, 5, 10) == 6);
    assert(sol.minCostGearJourney({{1, 10}, {5, 10}}, 5, 2) == 8);
    cout << "03_traveling_segments_gear_changes passed all tests!\n";
    return 0;
}
