#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    long long maxShippingValue(const vector<long long>& val) {
        array<array<long long, 2>, 3> dp;
        for (int c = 0; c < 3; ++c) dp[c].fill(NEG_INF);
        dp[0][0] = 0;

        for (long long v : val) {
            array<array<long long, 2>, 3> ndp;
            for (int c = 0; c < 3; ++c) ndp[c].fill(NEG_INF);

            for (int c = 0; c < 3; ++c) {
                for (int w = 0; w < 2; ++w) {
                    if (dp[c][w] == NEG_INF) continue;
                    // Option 1: Skip current block
                    ndp[0][w] = max(ndp[0][w], dp[c][w]);

                    // Option 2: Take current block
                    if (c == 0) {
                        ndp[1][w] = max(ndp[1][w], dp[0][w] + v);
                    } else if (c == 1 && w == 0) {
                        ndp[2][1] = max(ndp[2][1], dp[1][0] + v);
                    }
                }
            }
            dp = ndp;
        }

        long long ans = 0;
        for (int c = 0; c < 3; ++c) {
            for (int w = 0; w < 2; ++w) {
                ans = max(ans, dp[c][w]);
            }
        }
        return ans;
    }
};

static long long bruteWaiver(const vector<long long>& val) {
    int n = static_cast<int>(val.size());
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int adj = 0, streak = 0;
        bool ok = true;
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                streak++;
                sum += val[i];
                if (streak >= 3) ok = false;
                if (i > 0 && (mask & (1 << (i - 1)))) adj++;
            } else {
                streak = 0;
            }
        }
        if (ok && adj <= 1) best = max(best, sum);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxShippingValue({10, 9, 8, 5}) == 24);
    assert(sol.maxShippingValue({4, 1, 4}) == 8);
    assert(sol.maxShippingValue({5, 6, 7, 8}) == bruteWaiver({5, 6, 7, 8}));
    assert(sol.maxShippingValue({3, 2, 7, 10}) == bruteWaiver({3, 2, 7, 10}));
    cout << "34_shipping_blocks_one_time_waiver passed all tests!\n";
    return 0;
}
