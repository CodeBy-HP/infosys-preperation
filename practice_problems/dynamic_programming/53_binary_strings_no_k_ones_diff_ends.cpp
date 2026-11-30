#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countValidBinaryStrings(int N, int K) {
        if (N < 2 || K <= 1) return 0;

        vector<long long> dp0(N + 1, 0), dp1(N + 1, 0), pref0(N + 1, 0);
        dp0[1] = 1;
        pref0[1] = 1;

        for (int i = 2; i <= N; ++i) {
            dp0[i] = (dp0[i - 1] + dp1[i - 1]) % MOD;
            pref0[i] = (pref0[i - 1] + dp0[i]) % MOD;

            int low = max(1, i - (K - 1));
            dp1[i] = (pref0[i - 1] - pref0[low - 1] + MOD) % MOD;
        }

        // By symmetry, count(start=1, end=0) == count(start=0, end=1)
        return (2LL * dp1[N]) % MOD;
    }
};

static long long bruteValidBinaryStrings(int N, int K) {
    long long cnt = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int b0 = mask & 1;
        int bLast = (mask >> (N - 1)) & 1;
        if (b0 == bLast) continue;

        int streak = 0;
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            if ((mask >> i) & 1) {
                streak++;
                if (streak >= K) ok = false;
            } else {
                streak = 0;
            }
        }
        if (ok) cnt++;
    }
    return cnt;
}

int main() {
    Solution sol;
    assert(sol.countValidBinaryStrings(3, 2) == 2);
    assert(sol.countValidBinaryStrings(3, 3) == 4);

    for (int n = 1; n <= 10; ++n) {
        for (int k = 1; k <= n + 1; ++k) {
            assert(sol.countValidBinaryStrings(n, k) == bruteValidBinaryStrings(n, k));
        }
    }
    cout << "53_binary_strings_no_k_ones_diff_ends passed all tests!\n";
    return 0;
}
