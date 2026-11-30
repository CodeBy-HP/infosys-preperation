#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

    struct Line {
        long long m, c;
        long long eval(long long x) const { return m * x + c; }
    };

    // Returns true if line2 is redundant given line1 (older, larger slope) and line3 (newer, smaller slope)
    static bool isBad(const Line& l1, const Line& l2, const Line& l3) {
        // Intersection (l1, l2) >= Intersection (l2, l3)
        // (l2.c - l1.c) / (l1.m - l2.m) >= (l3.c - l2.c) / (l2.m - l3.m)
        __int128 lhs = static_cast<__int128>(l2.c - l1.c) * (l2.m - l3.m);
        __int128 rhs = static_cast<__int128>(l3.c - l2.c) * (l1.m - l2.m);
        return lhs >= rhs;
    }

public:
    long long minCostKJumps(const vector<long long>& a, const vector<long long>& b, int K) {
        int n = static_cast<int>(a.size());
        if (n <= 1) return 0;

        vector<long long> prevDp(n, INF);
        prevDp[0] = 0;
        long long ans = INF;

        for (int k = 1; k <= K; ++k) {
            vector<long long> currDp(n, INF);
            deque<Line> hull;

            for (int i = 0; i < n; ++i) {
                if (!hull.empty()) {
                    while (hull.size() >= 2 && hull[0].eval(a[i]) >= hull[1].eval(a[i])) {
                        hull.pop_front();
                    }
                    long long bestBefore = hull.front().eval(a[i]);
                    if (bestBefore < INF / 2) {
                        currDp[i] = bestBefore + a[i] * a[i] + b[i];
                    }
                }

                if (prevDp[i] < INF) {
                    Line nl{-2LL * a[i], prevDp[i] + a[i] * a[i]};
                    if (!hull.empty() && hull.back().m == nl.m) {
                        if (nl.c >= hull.back().c) continue;
                        hull.pop_back();
                    }
                    while (hull.size() >= 2 && isBad(hull[hull.size() - 2], hull.back(), nl)) {
                        hull.pop_back();
                    }
                    hull.push_back(nl);
                }
            }

            ans = min(ans, currDp[n - 1]);
            prevDp.swap(currDp);
        }

        return ans;
    }
};

static long long bruteMinCostKJumps(const vector<long long>& a, const vector<long long>& b, int K) {
    int n = static_cast<int>(a.size());
    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> prevDp(n, INF);
    prevDp[0] = 0;
    long long ans = INF;
    for (int k = 1; k <= K; ++k) {
        vector<long long> currDp(n, INF);
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (prevDp[j] < INF) {
                    long long d = a[i] - a[j];
                    currDp[i] = min(currDp[i], prevDp[j] + d * d + b[i]);
                }
            }
        }
        ans = min(ans, currDp[n - 1]);
        prevDp.swap(currDp);
    }
    return ans;
}

int main() {
    Solution sol;
    assert(sol.minCostKJumps({1, 3, 6, 10}, {0, 2, 1, 5}, 2) == 47);

    vector<long long> a = {1, 4, 4, 9, 13, 18, 25};
    vector<long long> b = {0, 5, 2, 10, 1, 8, 3};
    for (int k = 1; k <= 5; ++k) {
        assert(sol.minCostKJumps(a, b, k) == bruteMinCostKJumps(a, b, k));
    }
    cout << "32_min_cost_k_jumps_cht passed all tests!\n";
    return 0;
}
