#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countNonDecreasingMexPartitions(const vector<int>& A) {
        int n = static_cast<int>(A.size());
        if (n == 0) return 0;

        vector<vector<int>> mex(n, vector<int>(n, 0));
        vector<int> seen(n + 2, 0);
        int timer = 0;

        for (int l = 0; l < n; ++l) {
            timer++;
            int curMex = 0;
            for (int r = l; r < n; ++r) {
                if (A[r] >= 0 && A[r] <= n) {
                    seen[A[r]] = timer;
                }
                while (seen[curMex] == timer) curMex++;
                mex[l][r] = curMex;
            }
        }

        vector<vector<long long>> prefDp(n + 1, vector<long long>(n + 1, 0));
        fill(prefDp[0].begin(), prefDp[0].end(), 1);

        vector<long long> cur(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            fill(cur.begin(), cur.end(), 0);
            for (int j = 0; j < i; ++j) {
                int m = mex[j][i - 1];
                cur[m] = (cur[m] + prefDp[j][m]) % MOD;
            }
            long long run = 0;
            for (int m = 0; m <= n; ++m) {
                run = (run + cur[m]) % MOD;
                prefDp[i][m] = run;
            }
        }

        return prefDp[n][n];
    }
};

static long long bruteMexPartitions(const vector<int>& A) {
    int n = static_cast<int>(A.size());
    long long ans = 0;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int prevMex = 0;
        bool ok = true;
        int start = 0;
        for (int i = 0; i < n; ++i) {
            if (i == n - 1 || (mask & (1 << i))) {
                vector<bool> has(n + 2, false);
                for (int k = start; k <= i; ++k) {
                    if (A[k] >= 0 && A[k] <= n) has[A[k]] = true;
                }
                int m = 0;
                while (has[m]) m++;
                if (m < prevMex) {
                    ok = false;
                    break;
                }
                prevMex = m;
                start = i + 1;
            }
        }
        if (ok) ans++;
    }
    return ans;
}

int main() {
    Solution sol;
    assert(sol.countNonDecreasingMexPartitions({0, 1, 0}) == 2);
    assert(sol.countNonDecreasingMexPartitions({1, 0, 2}) == 2);

    vector<vector<int>> cases = {
        {0, 0, 1, 0, 2},
        {2, 1, 0, 0, 1, 2},
        {0, 1, 2, 0, 1}
    };
    for (const auto& c : cases) {
        assert(sol.countNonDecreasingMexPartitions(c) == bruteMexPartitions(c));
    }
    cout << "90_non_decreasing_mex_partitions passed all tests!\n";
    return 0;
}
