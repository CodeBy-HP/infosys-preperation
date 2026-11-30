#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int longestIncreasingPath(const vector<vector<int>>& grid) {
        int rows = static_cast<int>(grid.size());
        if (rows == 0) return 0;
        int cols = static_cast<int>(grid[0].size());

        vector<vector<int>> memo(rows, vector<int>(cols, 0));
        static constexpr int dr[4] = {-1, 1, 0, 0};
        static constexpr int dc[4] = {0, 0, -1, 1};

        auto dfs = [&](auto&& self, int r, int c) -> int {
            if (memo[r][c] != 0) return memo[r][c];
            int best = 1;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] > grid[r][c]) {
                    best = max(best, 1 + self(self, nr, nc));
                }
            }
            return memo[r][c] = best;
        };

        int ans = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                ans = max(ans, dfs(dfs, r, c));
            }
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.longestIncreasingPath({{9, 9, 4}, {6, 6, 8}, {2, 1, 1}}) == 4);
    assert(sol.longestIncreasingPath({{3, 4, 5}, {3, 2, 6}, {2, 2, 1}}) == 4);
    assert(sol.longestIncreasingPath({{1}}) == 1);
    cout << "57_longest_increasing_path_matrix passed all tests!\n";
    return 0;
}
