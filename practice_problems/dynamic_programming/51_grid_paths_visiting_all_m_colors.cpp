#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countPathsAllColors(const vector<vector<int>>& cellMask, int m) {
        int n = static_cast<int>(cellMask.size());
        int fullMask = 1 << m;
        long long total = 0;

        vector<long long> dp(n, 0);
        for (int forb = 0; forb < fullMask; ++forb) {
            if (cellMask[0][0] == -1 || (cellMask[0][0] & forb) != 0 ||
                cellMask[n - 1][n - 1] == -1 || (cellMask[n - 1][n - 1] & forb) != 0) {
                continue;
            }

            fill(dp.begin(), dp.end(), 0LL);
            dp[0] = 1;

            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (cellMask[r][c] == -1 || (cellMask[r][c] & forb) != 0) {
                        dp[c] = 0;
                    } else if (c > 0) {
                        dp[c] = (dp[c] + dp[c - 1]) % MOD;
                    }
                }
            }

            long long ways = dp[n - 1];
            if (__builtin_parity(forb)) {
                total = (total - ways + MOD) % MOD;
            } else {
                total = (total + ways) % MOD;
            }
        }

        return total;
    }
};

static long long bruteGridPaths(const vector<vector<int>>& cellMask, int m) {
    int n = static_cast<int>(cellMask.size());
    int target = (1 << m) - 1;
    long long ans = 0;
    auto dfs = [&](auto&& self, int r, int c, int curMask) -> void {
        if (r >= n || c >= n || cellMask[r][c] == -1) return;
        curMask |= cellMask[r][c];
        if (r == n - 1 && c == n - 1) {
            if (curMask == target) ans++;
            return;
        }
        self(self, r + 1, c, curMask);
        self(self, r, c + 1, curMask);
    };
    dfs(dfs, 0, 0, 0);
    return ans % 1000000007LL;
}

int main() {
    Solution sol;
    assert(sol.countPathsAllColors({{1, 2}, {0, 0}}, 2) == 1);
    assert(sol.countPathsAllColors({{1, -1}, {2, 0}}, 2) == 1);

    vector<vector<int>> g = {
        {1, 2, 0, 4},
        {0, 1, 2, 0},
        {4, -1, 1, 2},
        {0, 2, 4, 0}
    };
    assert(sol.countPathsAllColors(g, 3) == bruteGridPaths(g, 3));
    cout << "51_grid_paths_visiting_all_m_colors passed all tests!\n";
    return 0;
}
