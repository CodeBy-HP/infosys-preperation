#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countKPerfectlyEvenArrays(int N, long long M, int K) {
        if (N <= 0 || K < 0 || K >= N) return 0;

        long long E = (M / 2) % MOD;
        long long O = ((M + 1) / 2) % MOD;

        vector<array<long long, 2>> dp(K + 1, {0, 0});
        dp[0][0] = O;
        dp[0][1] = E;

        for (int len = 2; len <= N; ++len) {
            vector<array<long long, 2>> ndp(K + 1, {0, 0});
            for (int k = 0; k <= K; ++k) {
                ndp[k][0] = ((dp[k][0] + dp[k][1]) % MOD) * O % MOD;
                long long evenWays = (dp[k][0] * E) % MOD;
                if (k > 0) evenWays = (evenWays + dp[k - 1][1] * E) % MOD;
                ndp[k][1] = evenWays;
            }
            dp.swap(ndp);
        }

        return (dp[K][0] + dp[K][1]) % MOD;
    }
};

static long long brutePerfectEven(int N, int M, int K) {
    long long ans = 0;
    vector<int> a(N);
    auto dfs = [&](auto&& self, int idx) -> void {
        if (idx == N) {
            int cnt = 0;
            for (int i = 0; i + 1 < N; ++i) {
                long long v = 1LL * a[i] * a[i + 1] - a[i] - a[i + 1];
                if ((v & 1LL) == 0) cnt++;
            }
            if (cnt == K) ans++;
            return;
        }
        for (int v = 1; v <= M; ++v) {
            a[idx] = v;
            self(self, idx + 1);
        }
    };
    dfs(dfs, 0);
    return ans;
}

int main() {
    Solution sol;
    assert(sol.countKPerfectlyEvenArrays(3, 2, 1) == 2);
    assert(sol.countKPerfectlyEvenArrays(2, 4, 1) == 4);
    for (int k = 0; k <= 3; ++k) {
        assert(sol.countKPerfectlyEvenArrays(4, 3, k) == brutePerfectEven(4, 3, k));
        assert(sol.countKPerfectlyEvenArrays(4, 4, k) == brutePerfectEven(4, 4, k));
    }
    cout << "88_k_perfectly_even_arrays passed all tests!\n";
    return 0;
}
