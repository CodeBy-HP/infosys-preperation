#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

    static long long linearExactK(const vector<long long>& A, int L, int R, int K, int D) {
        if (K == 0) return 0;
        if (L > R) return NEG_INF;
        int len = R - L + 1;
        if (1LL * (K - 1) * (D + 1) + 1 > len) return NEG_INF;

        vector<vector<long long>> dp(len + 1, vector<long long>(K + 1, NEG_INF));
        for (int i = 0; i <= len; ++i) dp[i][0] = 0;

        for (int i = 1; i <= len; ++i) {
            long long val = A[L + i - 1];
            for (int k = 1; k <= K; ++k) {
                dp[i][k] = dp[i - 1][k];
                int prevIdx = max(0, i - (D + 1));
                if (dp[prevIdx][k - 1] > NEG_INF) {
                    dp[i][k] = max(dp[i][k], dp[prevIdx][k - 1] + val);
                }
            }
        }
        return dp[len][K];
    }

public:
    long long maxCircularBlockingSum(const vector<long long>& A, int K, int D) {
        int n = static_cast<int>(A.size());
        if (K == 0) return 0;
        if (1LL * K * (D + 1) > n && K > 1) return -1;
        if (K > n) return -1;

        long long best = NEG_INF;
        // Case 1: Pick earliest chosen index s in 0..min(D, n-1)
        for (int s = 0; s <= min(D, n - 1); ++s) {
            long long rem = linearExactK(A, s + D + 1, n + s - D - 1, K - 1, D);
            if (rem > NEG_INF) best = max(best, A[s] + rem);
        }
        // Case 2: No index chosen in 0..D -> linear problem on [D + 1 .. n - 1]
        if (D + 1 < n) {
            best = max(best, linearExactK(A, D + 1, n - 1, K, D));
        }

        return best <= NEG_INF / 2 ? -1 : best;
    }

    int maxModeScoreKSegments(const vector<int>& A, int K) {
        int n = static_cast<int>(A.size());
        int maxVal = *max_element(A.begin(), A.end());
        vector<int> spf(maxVal + 1, 0), omega(maxVal + 1, 0);
        for (int i = 2; i <= maxVal; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= maxVal; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
            omega[i] = omega[i / spf[i]] + 1;
        }

        vector<vector<int>> segScore(n, vector<int>(n, 0));
        for (int l = 0; l < n; ++l) {
            array<int, 25> freq{};
            int bestFreq = 0;
            for (int r = l; r < n; ++r) {
                int c = ++freq[omega[A[r]]];
                bestFreq = max(bestFreq, c);
                segScore[l][r] = bestFreq;
            }
        }

        vector<int> prevDp(n + 1, 0), currDp(n + 1, 0);
        int ans = 0;
        for (int k = 1; k <= K; ++k) {
            fill(currDp.begin(), currDp.end(), 0);
            for (int i = 1; i <= n; ++i) {
                currDp[i] = currDp[i - 1]; // allow skipping A[i-1] (at most K non-overlapping segments)
                for (int j = 0; j < i; ++j) {
                    currDp[i] = max(currDp[i], prevDp[j] + segScore[j][i - 1]);
                }
            }
            ans = max(ans, currDp[n]);
            prevDp.swap(currDp);
        }
        return ans;
    }
};

static long long bruteCircularBlocking(const vector<long long>& A, int K, int D) {
    int n = static_cast<int>(A.size());
    long long best = numeric_limits<long long>::lowest();
    bool okFound = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != K) continue;
        vector<int> idxs;
        long long s = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                idxs.push_back(i);
                s += A[i];
            }
        }
        bool ok = true;
        for (size_t a = 0; a < idxs.size(); ++a) {
            for (size_t b = a + 1; b < idxs.size(); ++b) {
                int diff = idxs[b] - idxs[a];
                int cyc = min(diff, n - diff);
                if (cyc <= D) ok = false;
            }
        }
        if (ok) {
            okFound = true;
            best = max(best, s);
        }
    }
    return okFound ? best : -1;
}

int main() {
    Solution sol;
    assert(sol.maxCircularBlockingSum({5, 1, 8, 2, 10, 3}, 2, 1) == 18);
    assert(sol.maxCircularBlockingSum({1, 2, 100, 3, 200, 4}, 2, 1) == 300); // indices 2, 4 -> neither in 0..1!
    for (int k = 1; k <= 4; ++k) {
        for (int d = 0; d <= 3; ++d) {
            vector<long long> arr = {7, 2, 9, 4, 8, 1, 6, 5};
            assert(sol.maxCircularBlockingSum(arr, k, d) == bruteCircularBlocking(arr, k, d));
        }
    }

    assert(sol.maxModeScoreKSegments({4, 9, 2, 6, 4}, 2) == 4);
    cout << "83_circular_k_blocking_and_mode_segments passed all tests!\n";
    return 0;
}
