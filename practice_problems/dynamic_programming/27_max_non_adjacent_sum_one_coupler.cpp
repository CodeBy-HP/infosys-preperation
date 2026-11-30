#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    long long maxSumWithOneCoupler(const vector<long long>& arr, long long X) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;

        long long skip0 = NEG_INF;
        long long skip1 = NEG_INF;
        long long take0 = arr[0];
        long long take1 = NEG_INF;

        for (int i = 1; i < n; ++i) {
            long long nextSkip0 = max(skip0, take0);
            long long nextSkip1 = max(skip1, take1);
            long long nextTake0 = max(0LL, skip0) + arr[i];
            long long nextTake1 = NEG_INF;

            if (skip1 > NEG_INF) {
                nextTake1 = max(nextTake1, skip1 + arr[i]);
            }
            if (take0 > NEG_INF) {
                nextTake1 = max(nextTake1, take0 + arr[i] + X);
            }

            skip0 = nextSkip0;
            skip1 = nextSkip1;
            take0 = nextTake0;
            take1 = nextTake1;
        }

        return max({skip0, skip1, take0, take1});
    }
};

static long long bruteCoupler(const vector<long long>& arr, long long X) {
    int n = static_cast<int>(arr.size());
    long long best = numeric_limits<long long>::lowest();
    for (int mask = 1; mask < (1 << n); ++mask) {
        int adjPairs = 0;
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                sum += arr[i];
                if (i > 0 && (mask & (1 << (i - 1)))) adjPairs++;
            }
        }
        if (adjPairs == 0) best = max(best, sum);
        else if (adjPairs == 1) best = max(best, sum + X);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxSumWithOneCoupler({5, 4, 5}, 10) == 19);
    assert(sol.maxSumWithOneCoupler({-5, -2, -10}, 10) == 3);
    assert(sol.maxSumWithOneCoupler({-5, -2, -10}, 0) == -2);

    vector<vector<long long>> cases = {
        {1, 2, 3, 4, 5},
        {-1, -2, -3, -4},
        {10, -3, 8, 9, -2, 7},
        {5, -100, 6, 7, -100, 8}
    };
    for (const auto& c : cases) {
        for (long long x : {-5LL, 0LL, 3LL, 20LL}) {
            assert(sol.maxSumWithOneCoupler(c, x) == bruteCoupler(c, x));
        }
    }
    cout << "27_max_non_adjacent_sum_one_coupler passed all tests!\n";
    return 0;
}
