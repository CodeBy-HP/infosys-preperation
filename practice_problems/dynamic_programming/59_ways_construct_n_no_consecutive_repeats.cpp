#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;
    using Mat = array<array<long long, 12>, 12>;

    static Mat multiply(const Mat& A, const Mat& B) {
        Mat C{};
        for (int i = 0; i < 12; ++i) {
            for (int k = 0; k < 12; ++k) {
                if (A[i][k] == 0) continue;
                for (int j = 0; j < 12; ++j) {
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
                }
            }
        }
        return C;
    }

public:
    long long countWaysLinear(int N) {
        if (N <= 0) return N == 0 ? 1 : 0;
        vector<array<long long, 3>> dp(N + 1, {0, 0, 0});
        for (int s = 1; s <= N; ++s) {
            if (s == 1) dp[s][0] = (dp[s][0] + 1) % MOD;
            if (s > 1) dp[s][0] = (dp[s][0] + dp[s - 1][1] + dp[s - 1][2]) % MOD;

            if (s == 3) dp[s][1] = (dp[s][1] + 1) % MOD;
            if (s > 3) dp[s][1] = (dp[s][1] + dp[s - 3][0] + dp[s - 3][2]) % MOD;

            if (s == 4) dp[s][2] = (dp[s][2] + 1) % MOD;
            if (s > 4) dp[s][2] = (dp[s][2] + dp[s - 4][0] + dp[s - 4][1]) % MOD;
        }
        return (dp[N][0] + dp[N][1] + dp[N][2]) % MOD;
    }

    long long countWaysMatrix(long long N) {
        if (N <= 4) return countWaysLinear(static_cast<int>(N));

        // Base vector V(4) = [dp[4][0..2], dp[3][0..2], dp[2][0..2], dp[1][0..2]]
        // From dp values for s = 1..4:
        // s=1: {1,0,0}, s=2: {0,0,0}, s=3: {0,1,0}, s=4: {1,1,1}
        array<long long, 12> vec = {
            1, 1, 1, // s = 4 ([3,1], [1,3], [4])
            0, 1, 0, // s = 3 ([3])
            0, 0, 0, // s = 2 (impossible without repeating 1)
            1, 0, 0  // s = 1 ([1])
        };

        Mat T{};
        // New dp[s+1]:
        T[0][1] = T[0][2] = 1;   // dp[s][1] + dp[s][2]
        T[1][6] = T[1][8] = 1;   // dp[s-2][0] + dp[s-2][2]
        T[2][9] = T[2][10] = 1;  // dp[s-3][0] + dp[s-3][1]
        // Shift old states: row 3..11 <- col 0..8
        for (int r = 3; r < 12; ++r) {
            T[r][r - 3] = 1;
        }

        Mat res{};
        for (int i = 0; i < 12; ++i) res[i][i] = 1;

        long long exp = N - 4;
        while (exp > 0) {
            if (exp & 1) res = multiply(res, T);
            T = multiply(T, T);
            exp >>= 1;
        }

        long long s0 = 0, s1 = 0, s2 = 0;
        for (int j = 0; j < 12; ++j) {
            s0 = (s0 + res[0][j] * vec[j]) % MOD;
            s1 = (s1 + res[1][j] * vec[j]) % MOD;
            s2 = (s2 + res[2][j] * vec[j]) % MOD;
        }
        return (s0 + s1 + s2) % MOD;
    }
};

int main() {
    Solution sol;
    assert(sol.countWaysMatrix(4) == 3);
    assert(sol.countWaysMatrix(5) == 3);
    for (int n = 1; n <= 25; ++n) {
        assert(sol.countWaysMatrix(n) == sol.countWaysLinear(n));
    }
    cout << "59_ways_construct_n_no_consecutive_repeats passed all tests!\n";
    return 0;
}
