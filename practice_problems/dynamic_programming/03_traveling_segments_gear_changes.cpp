#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
#include <cassert>

using namespace std;



#include <iostream>
#include <vector>
#include <cstring>
#include <cmath>
#include <algorithm>
using namespace std;

const long long INF = 1e18;

// Recursive Solution

// 10001 x 1001 x 8 bytes = ~80 MB each (160 MB total, well under 256 MB limit)
long long memoUp[10001][1001];
long long memoDown[10001][1001];

int N, G;
long long s;
vector<long long> slope, length;

long long goUp(int i, int g);
long long goDown(int i, int g);

// Helper: cost of riding segment i in gear g, then continuing to segment i + 1
long long rideAndContinue(int i, int g) {
    long long rideCost = llabs(slope[i] - g) * length[i];
    if (i + 1 == N) return rideCost; // Finished all segments!

    // At the next segment, we can either shift up, shift down, or stay at g
    return rideCost + min(goUp(i + 1, g), goDown(i + 1, g));
}

// Allowed to either RIDE segment i at gear g, or shift UP to g + 1
long long goUp(int i, int g) {
    if (g > G) return INF;
    if (memoUp[i][g] != -1) return memoUp[i][g];

    long long rideNow  = rideAndContinue(i, g);
    long long shiftUp  = (g + 1 <= G) ? (s + goUp(i, g + 1)) : INF;

    return memoUp[i][g] = min(rideNow, shiftUp);
}

// Allowed to either RIDE segment i at gear g, or shift DOWN to g - 1
long long goDown(int i, int g) {
    if (g < 1) return INF;
    if (memoDown[i][g] != -1) return memoDown[i][g];

    long long rideNow   = rideAndContinue(i, g);
    long long shiftDown = (g - 1 >= 1) ? (s + goDown(i, g - 1)) : INF;

    return memoDown[i][g] = min(rideNow, shiftDown);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N >> G >> s)) return 0;
    slope.resize(N);
    length.resize(N);
    for (int i = 0; i < N; ++i) {
        cin >> slope[i] >> length[i];
    }

    memset(memoUp, -1, sizeof(memoUp));
    memset(memoDown, -1, sizeof(memoDown));

    // Starting gear for segment 0 is free, so try every starting gear g
    long long ans = INF;
    for (int g = 1; g <= G; ++g) {
        ans = min(ans, rideAndContinue(0, g));
    }

    cout << ans << "\n";
    return 0;
}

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
