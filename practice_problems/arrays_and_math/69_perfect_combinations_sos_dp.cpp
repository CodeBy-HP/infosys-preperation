#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long countPerfectPairs(const vector<int>& A) {
        int maxVal = A.empty() ? 0 : *max_element(A.begin(), A.end());
        int B = 1;
        while ((1 << B) <= maxVal) B++;
        int fullMask = (1 << B) - 1;
        int totalMasks = 1 << B;

        array<vector<long long>, 3> dp;
        for (int r = 0; r < 3; ++r) dp[r].assign(totalMasks, 0);

        for (int x : A) {
            dp[x % 3][x]++;
        }

        for (int r = 0; r < 3; ++r) {
            for (int bit = 0; bit < B; ++bit) {
                for (int mask = 0; mask < totalMasks; ++mask) {
                    if (mask & (1 << bit)) {
                        dp[r][mask] += dp[r][mask ^ (1 << bit)];
                    }
                }
            }
        }

        long long orderedPairs = 0;
        for (int x : A) {
            int needRem = (3 - (x % 3)) % 3;
            int comp = fullMask ^ x;
            long long matches = dp[needRem][comp];
            if (x == 0) matches--; // exclude self-pair (i == j)
            orderedPairs += matches;
        }
        return orderedPairs / 2;
    }
};

static long long brutePerfectPairs(const vector<int>& A) {
    int n = static_cast<int>(A.size());
    long long cnt = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if ((A[i] & A[j]) == 0 && ((A[i] | A[j]) % 3) == 0) cnt++;
        }
    }
    return cnt;
}

int main() {
    Solution sol;
    assert(sol.countPerfectPairs({1, 2, 4}) == 2);
    assert(sol.countPerfectPairs({0, 3, 0}) == 3);
    assert(sol.countPerfectPairs({0, 1, 2, 3, 4, 5, 6, 7, 12}) == brutePerfectPairs({0, 1, 2, 3, 4, 5, 6, 7, 12}));
    cout << "69_perfect_combinations_sos_dp passed all tests!\n";
    return 0;
}
