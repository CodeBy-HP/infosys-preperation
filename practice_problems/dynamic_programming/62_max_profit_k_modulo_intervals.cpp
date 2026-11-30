#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    struct Interval {
        long long start, end, profit;
    };

    long long maxProfitModuloIntervals(vector<Interval> intervals, int K, long long M) {
        int n = static_cast<int>(intervals.size());
        if (n == 0 || K == 0) return 0;

        sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
            if (a.end != b.end) return a.end < b.end;
            return a.start < b.start;
        });

        vector<long long> prevDp(n, 0);
        long long bestAns = 0;

        for (int i = 0; i < n; ++i) {
            prevDp[i] = intervals[i].profit;
            bestAns = max(bestAns, prevDp[i]);
        }

        for (int layer = 2; layer <= K; ++layer) {
            unordered_map<long long, vector<long long>> bEnds, bPrefMax;
            vector<long long> currDp(n, numeric_limits<long long>::lowest() / 4);

            for (int i = 0; i < n; ++i) {
                long long sRem = ((intervals[i].start % M) + M) % M;
                auto it = bEnds.find(sRem);
                if (it != bEnds.end()) {
                    const auto& ends = it->second;
                    auto pos = upper_bound(ends.begin(), ends.end(), intervals[i].start);
                    if (pos != ends.begin()) {
                        int idx = static_cast<int>(pos - ends.begin()) - 1;
                        long long prevBest = bPrefMax[sRem][idx];
                        if (prevBest >= 0) {
                            currDp[i] = prevBest + intervals[i].profit;
                            bestAns = max(bestAns, currDp[i]);
                        }
                    }
                }

                // Insert previous-layer result of interval i into its end % M bucket
                if (prevDp[i] >= 0) {
                    long long eRem = ((intervals[i].end % M) + M) % M;
                    auto& ends = bEnds[eRem];
                    auto& prefs = bPrefMax[eRem];
                    ends.push_back(intervals[i].end);
                    long long newMax = prefs.empty() ? prevDp[i] : max(prefs.back(), prevDp[i]);
                    prefs.push_back(newMax);
                }
            }
            prevDp.swap(currDp);
        }

        return bestAns;
    }
};

static long long bruteModIntervals(vector<Solution::Interval> iv, int K, long long M) {
    sort(iv.begin(), iv.end(), [](const auto& a, const auto& b) {
        return a.end < b.end;
    });
    int n = static_cast<int>(iv.size());
    long long best = 0;
    auto dfs = [&](auto&& self, int lastIdx, int cnt, long long sum) -> void {
        best = max(best, sum);
        if (cnt == K) return;
        for (int nxt = lastIdx + 1; nxt < n; ++nxt) {
            if (lastIdx == -1 ||
                (iv[nxt].start >= iv[lastIdx].end && (iv[nxt].start - iv[lastIdx].end) % M == 0)) {
                self(self, nxt, cnt + 1, sum + iv[nxt].profit);
            }
        }
    };
    dfs(dfs, -1, 0, 0);
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxProfitModuloIntervals({{1, 3, 10}, {5, 7, 20}, {4, 8, 50}, {9, 10, 30}}, 3, 2) == 60);

    vector<Solution::Interval> iv = {
        {1, 4, 10}, {2, 5, 15}, {4, 7, 20}, {5, 8, 12}, {7, 10, 25}, {8, 11, 30}
    };
    for (int k = 1; k <= 4; ++k) {
        for (long long m : {1LL, 2LL, 3LL}) {
            assert(sol.maxProfitModuloIntervals(iv, k, m) == bruteModIntervals(iv, k, m));
        }
    }
    cout << "62_max_profit_k_modulo_intervals passed all tests!\n";
    return 0;
}
