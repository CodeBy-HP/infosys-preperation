#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Variant 1 (Russian Doll Envelopes): Arbitrary order subset maximizing count
    int maxGatesSubset(const vector<int>& a, const vector<int>& b) {
        int n = static_cast<int>(a.size());
        vector<pair<int, int>> gates(n);
        for (int i = 0; i < n; ++i) gates[i] = {a[i], b[i]};

        sort(gates.begin(), gates.end(), [](const auto& x, const auto& y) {
            if (x.first != y.first) return x.first < y.first;
            return x.second > y.second;
        });

        vector<int> tails;
        for (const auto& [ga, gb] : gates) {
            auto it = lower_bound(tails.begin(), tails.end(), gb);
            if (it == tails.end()) tails.push_back(gb);
            else *it = gb;
        }
        return static_cast<int>(tails.size());
    }

    // Variant 2 (Index-Preserving Subsequence): i_1 < i_2 < ... with a & b strictly increasing
    int maxGatesSubsequence(const vector<int>& a, const vector<int>& b) {
        int n = static_cast<int>(a.size());
        if (n == 0) return 0;
        vector<int> dp(n, 1);
        int best = 1;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (a[j] < a[i] && b[j] < b[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            best = max(best, dp[i]);
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.maxGatesSubset({5, 6, 6, 2}, {4, 4, 7, 3}) == 3);
    assert(sol.maxGatesSubset({1, 1, 1}, {1, 1, 1}) == 1);
    assert(sol.maxGatesSubsequence({5, 6, 6, 2}, {4, 4, 7, 3}) == 2);
    assert(sol.maxGatesSubsequence({1, 3, 2, 4}, {2, 5, 4, 6}) == 3); // (1,2) -> (2,4) -> (4,6)
    cout << "45_max_gates_two_arrays_2d_lis passed all tests!\n";
    return 0;
}
