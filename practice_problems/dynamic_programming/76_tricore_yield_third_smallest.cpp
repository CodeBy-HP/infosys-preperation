#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    // Optimal O(N) DP when all elements are non-negative (group lengths in {3, 4, 5})
    long long maxTriCoreYieldNonNeg(const vector<long long>& a) {
        int n = static_cast<int>(a.size());
        if (n < 3) return -1;

        vector<long long> dp(n + 1, NEG_INF);
        dp[0] = 0;

        for (int i = 3; i <= n; ++i) {
            for (int len = 3; len <= 5 && len <= i; ++len) {
                if (dp[i - len] == NEG_INF) continue;
                vector<long long> seg(a.begin() + (i - len), a.begin() + i);
                sort(seg.begin(), seg.end());
                dp[i] = max(dp[i], dp[i - len] + seg[2]);
            }
        }
        return dp[n];
    }

    // General O(N^2) DP (handles negative values as well)
    long long maxTriCoreYieldGeneral(const vector<long long>& a) {
        int n = static_cast<int>(a.size());
        if (n < 3) return -1;

        vector<long long> dp(n + 1, NEG_INF);
        dp[0] = 0;
        long long INF = numeric_limits<long long>::max();

        for (int i = 2; i < n; ++i) {
            long long m1 = INF, m2 = INF, m3 = INF;
            for (int j = i; j >= 0; --j) {
                long long x = a[j];
                if (x < m1) {
                    m3 = m2; m2 = m1; m1 = x;
                } else if (x < m2) {
                    m3 = m2; m2 = x;
                } else if (x < m3) {
                    m3 = x;
                }
                if (i - j + 1 >= 3 && dp[j] > NEG_INF) {
                    dp[i + 1] = max(dp[i + 1], dp[j] + m3);
                }
            }
        }
        return dp[n];
    }
};

int main() {
    Solution sol;
    assert(sol.maxTriCoreYieldNonNeg({1, 2, 3, 4, 5, 6}) == 9);
    assert(sol.maxTriCoreYieldNonNeg({8, 2, 5, 1, 10, 4}) == 18);
    assert(sol.maxTriCoreYieldNonNeg({5, 10}) == -1);

    vector<long long> v = {9, 1, 4, 7, 2, 8, 5, 3, 12, 6};
    assert(sol.maxTriCoreYieldNonNeg(v) == sol.maxTriCoreYieldGeneral(v));
    cout << "76_tricore_yield_third_smallest passed all tests!\n";
    return 0;
}
