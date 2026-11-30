#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <climits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = 1e18;

public:
    // Approach 1: Sparse Table RMQ per row for arbitrary funnel [L[c], R[c]] in O(R * C log C)
    long long minCostFunnelArbitrary(const vector<vector<int>>& grid,
                                     const vector<int>& L, const vector<int>& R) {
        int rows = grid.size(), cols = grid[0].size();
        vector<long long> dp(cols);
        for (int c = 0; c < cols; c++) dp[c] = grid[0][c];

        int maxLog = 1;
        while ((1 << maxLog) <= cols) maxLog++;
        vector<int> lg(cols + 1, 0);
        for (int i = 2; i <= cols; i++) lg[i] = lg[i / 2] + 1;

        for (int r = 1; r < rows; r++) {
            // Build Sparse Table on previous row's dp
            vector<vector<long long>> st(maxLog, vector<long long>(cols));
            st[0] = dp;
            for (int k = 1; k < maxLog; k++) {
                for (int i = 0; i + (1 << k) <= cols; i++) {
                    st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
                }
            }

            vector<long long> nextDp(cols, INF);
            for (int c = 0; c < cols; c++) {
                int ql = max(0, L[c]), qr = min(cols - 1, R[c]);
                if (ql <= qr) {
                    int k = lg[qr - ql + 1];
                    long long minPrev = min(st[k][ql], st[k][qr - (1 << k) + 1]);
                    nextDp[c] = minPrev + grid[r][c];
                }
            }
            dp.swap(nextDp);
        }

        return *min_element(dp.begin(), dp.end());
    }

    // Approach 2: Monotonic Deque for uniform sliding window [c - W, c + W] in strict O(R * C)
    long long minCostFunnelUniform(const vector<vector<int>>& grid, int W) {
        int rows = grid.size(), cols = grid[0].size();
        vector<long long> dp(cols);
        for (int c = 0; c < cols; c++) dp[c] = grid[0][c];

        for (int r = 1; r < rows; r++) {
            vector<long long> nextDp(cols, INF);
            deque<int> dq;

            // Preload initial window [0 .. min(cols - 1, W)]
            for (int c = 0; c <= min(cols - 1, W); c++) {
                while (!dq.empty() && dp[dq.back()] >= dp[c]) dq.pop_back();
                dq.push_back(c);
            }

            for (int c = 0; c < cols; c++) {
                // Expand right boundary to c + W (when c > 0, c + W enters)
                if (c > 0 && c + W < cols) {
                    int addCol = c + W;
                    while (!dq.empty() && dp[dq.back()] >= dp[addCol]) dq.pop_back();
                    dq.push_back(addCol);
                }
                // Evict left boundary < c - W
                while (!dq.empty() && dq.front() < c - W) dq.pop_front();

                nextDp[c] = dp[dq.front()] + grid[r][c];
            }
            dp.swap(nextDp);
        }

        return *min_element(dp.begin(), dp.end());
    }
};

int main() {
    Solution sol;
    vector<vector<int>> g1 = {
        {1, 10, 2},
        {5, 3, 8},
        {2, 9, 1}
    };
    assert(sol.minCostFunnelUniform(g1, 1) == 5);
    assert(sol.minCostFunnelArbitrary(g1, {0, 0, 1}, {1, 2, 2}) == 5);
    assert(sol.minCostFunnelArbitrary({{10, 1, 10}, {100, 100, 1}}, {0, 0, 1}, {1, 2, 2}) == 2);
    cout << "16_funnel_grid_range_dp passed all tests!\n";
    return 0;
}
