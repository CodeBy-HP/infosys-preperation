#include <iostream>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    long long minCostWithCooldown(int N, long long A, long long B, long long C) {
        if (N <= 0) return 0;

        // Rolling history over last 3 steps: index mod 4
        array<long long, 4> freeDp{0, INF, INF, INF};
        array<long long, 4> coolDp{INF, INF, INF, INF};

        for (int i = 1; i <= N; ++i) {
            int cur = i & 3;
            int p1 = (i - 1) & 3;
            long long f = min(freeDp[p1], coolDp[p1]) + A;

            long long c = INF;
            if (i >= 2) c = min(c, freeDp[(i - 2) & 3] + B);
            if (i >= 3) c = min(c, freeDp[(i - 3) & 3] + C);

            freeDp[cur] = f;
            coolDp[cur] = c;
        }
        return min(freeDp[N & 3], coolDp[N & 3]);
    }
};

int main() {
    Solution sol;
    assert(sol.minCostWithCooldown(4, 5, 1, 10) == 11);
    assert(sol.minCostWithCooldown(3, 10, 1, 5) == 5);
    assert(sol.minCostWithCooldown(6, 10, 1, 1) == 12); // 0->3(1)->4(11)->6(12) vs 0->2(1)->3(11)->6(12)
    cout << "72_min_cost_step_n_cooldown passed all tests!\n";
    return 0;
}
