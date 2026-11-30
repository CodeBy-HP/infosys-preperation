#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    struct Segment {
        int j;      // candidate split index
        int start;  // earliest index i > j where j becomes optimal
    };

public:
    long long minTransportCost(const vector<long long>& w, long long Moor) {
        int n = static_cast<int>(w.size());
        if (n == 0) return 0;

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + w[i];

        vector<long long> dp(n + 1, 0);
        auto eval = [&](int j, int i) -> long long {
            return dp[j] + (pref[i] - pref[j]) * (i - j) + Moor;
        };

        // Returns earliest index i in [lo..n] where j2 beats j1 (j1 < j2)
        auto firstBetter = [&](int j1, int j2, int lo) -> int {
            int hi = n + 1;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (eval(j2, mid) <= eval(j1, mid)) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            return lo;
        };

        deque<Segment> dq;
        dq.push_back({0, 1});

        for (int i = 1; i <= n; ++i) {
            while (dq.size() >= 2 && dq[1].start <= i) {
                dq.pop_front();
            }
            dp[i] = eval(dq.front().j, i);

            if (i == n) break;

            int newStart = n + 1;
            while (!dq.empty()) {
                int prevJ = dq.back().j;
                int lo = max(i + 1, dq.back().start);
                int cross = firstBetter(prevJ, i, lo);
                if (cross <= dq.back().start) {
                    dq.pop_back();
                } else {
                    newStart = cross;
                    break;
                }
            }
            if (dq.empty()) {
                dq.push_back({i, i + 1});
            } else if (newStart <= n) {
                dq.push_back({i, newStart});
            }
        }

        return dp[n];
    }
};

static long long brutePartition(const vector<long long>& w, long long Moor) {
    int n = static_cast<int>(w.size());
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + w[i];

    vector<long long> dp(n + 1, numeric_limits<long long>::max() / 4);
    dp[0] = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            dp[i] = min(dp[i], dp[j] + (pref[i] - pref[j]) * (i - j) + Moor);
        }
    }
    return dp[n];
}

int main() {
    Solution sol;
    assert(sol.minTransportCost({1, 2, 3, 4}, 5) == 28);
    assert(sol.minTransportCost({2, 2, 2, 2}, 10) == 36);

    vector<vector<long long>> cases = {
        {5, 1, 8, 2, 4, 9, 3},
        {0, 0, 10, 0, 5},
        {10, 20, 30, 40, 50}
    };
    for (const auto& c : cases) {
        for (long long m : {0LL, 3LL, 15LL, 100LL}) {
            assert(sol.minTransportCost(c, m) == brutePartition(c, m));
        }
    }
    cout << "40_barge_package_partitioning passed all tests!\n";
    return 0;
}
