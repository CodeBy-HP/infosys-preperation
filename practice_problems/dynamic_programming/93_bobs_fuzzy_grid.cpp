#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

    static long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    long long countFuzzyGrids(int N, long long M, int K, int X) {
        vector<long long> W(K + 1, 0);
        vector<long long> powVal(K + 1, 0);
        for (int v = 1; v <= K; ++v) {
            powVal[v] = modPow(v, M);
            W[v] = (powVal[v] - powVal[v - 1] + MOD) % MOD;
        }

        vector<long long> dp = W;
        for (int r = 2; r <= N; ++r) {
            vector<long long> pref(K + 1, 0);
            for (int v = 1; v <= K; ++v) {
                pref[v] = (pref[v - 1] + dp[v]) % MOD;
            }

            vector<long long> ndp(K + 1, 0);
            for (int v = 1; v <= K; ++v) {
                int lo = max(1, v - X);
                int hi = min(K, v + X);
                long long sumPrev = (pref[hi] - pref[lo - 1] + MOD) % MOD;
                ndp[v] = (W[v] * sumPrev) % MOD;
            }
            dp.swap(ndp);
        }

        long long ans = 0;
        for (int v = 1; v <= K; ++v) ans = (ans + dp[v]) % MOD;
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.countFuzzyGrids(3, 3, 1, 0) == 1);
    assert(sol.countFuzzyGrids(2, 2, 2, 0) == 10);
    assert(sol.countFuzzyGrids(2, 2, 2, 1) == 16); // X=1 allows any (2^2)^2 = 16
    cout << "93_bobs_fuzzy_grid passed all tests!\n";
    return 0;
}
