#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    long long minInterleavingCost(const vector<long long>& A,
                                  const vector<long long>& B,
                                  int K) {
        int n = static_cast<int>(A.size());
        int m = static_cast<int>(B.size());
        K = min(K, max(0, n + m - 1));

        auto idx = [&](int i, int j, int k, int last) -> int {
            return (((i * (m + 1) + j) * (K + 1) + k) * 2 + last);
        };
        vector<long long> dp((n + 1) * (m + 1) * (K + 1) * 2, INF);

        if (n > 0) dp[idx(1, 0, 0, 0)] = 0;
        if (m > 0) dp[idx(0, 1, 0, 1)] = 0;

        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= m; ++j) {
                for (int k = 0; k <= K; ++k) {
                    for (int last = 0; last < 2; ++last) {
                        long long cur = dp[idx(i, j, k, last)];
                        if (cur == INF) continue;

                        long long prevVal = (last == 0) ? A[i - 1] : B[j - 1];
                        if (i < n) {
                            long long cost = llabs(prevVal - A[i]);
                            dp[idx(i + 1, j, k, 0)] = min(dp[idx(i + 1, j, k, 0)], cur + cost);
                            if (k + 1 <= K) {
                                dp[idx(i + 1, j, k + 1, 0)] = min(dp[idx(i + 1, j, k + 1, 0)], cur);
                            }
                        }
                        if (j < m) {
                            long long cost = llabs(prevVal - B[j]);
                            dp[idx(i, j + 1, k, 1)] = min(dp[idx(i, j + 1, k, 1)], cur + cost);
                            if (k + 1 <= K) {
                                dp[idx(i, j + 1, k + 1, 1)] = min(dp[idx(i, j + 1, k + 1, 1)], cur);
                            }
                        }
                    }
                }
            }
        }

        long long ans = INF;
        for (int k = 0; k <= K; ++k) {
            ans = min({ans, dp[idx(n, m, k, 0)], dp[idx(n, m, k, 1)]});
        }
        return ans == INF ? 0 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minInterleavingCost({1, 100}, {2, 101}, 1) == 2);
    assert(sol.minInterleavingCost({10, 20}, {5, 15}, 0) == 15);
    assert(sol.minInterleavingCost({1, 100}, {2, 101}, 0) == 100); // [1,2,100,101] -> 1+98+1 = 100
    cout << "60_min_interleaving_cost_k_separators passed all tests!\n";
    return 0;
}
