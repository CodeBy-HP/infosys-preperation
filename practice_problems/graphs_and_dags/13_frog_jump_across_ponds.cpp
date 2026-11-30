#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = 1e18;

    struct Stone {
        int id;
        long long h;
        int color;
        long long cost;
    };

public:
    // Optimal O(N log N) Top-2 Distinct Color DP from Highest Stone to Lowest Stone
    long long minJumpsOrCostToBottom(const vector<long long>& height, const vector<int>& color,
                                     const vector<long long>& stoneCost = {}) {
        int n = height.size();
        if (n <= 1) return 0;

        vector<Stone> stones(n);
        for (int i = 0; i < n; i++) {
            stones[i] = {i, height[i], color[i], stoneCost.empty() ? 1LL : stoneCost[i]};
        }

        // Find highest stone (source) and lowest stone (target)
        long long maxH = *max_element(height.begin(), height.end());
        long long minH = *min_element(height.begin(), height.end());
        if (maxH == minH) return 0;

        sort(stones.begin(), stones.end(), [](const Stone& a, const Stone& b) {
            return a.h > b.h;
        });

        pair<long long, int> best1 = {INF, -1};
        pair<long long, int> best2 = {INF, -1};

        auto updateTop2 = [&](long long val, int col) {
            if (val >= INF) return;
            if (best1.second == col) {
                best1.first = min(best1.first, val);
            } else if (best2.second == col) {
                best2.first = min(best2.first, val);
                if (best2.first < best1.first) swap(best1, best2);
            } else if (val < best1.first) {
                best2 = best1;
                best1 = {val, col};
            } else if (val < best2.first) {
                best2 = {val, col};
            }
        };

        long long ans = INF;
        int idx = 0;

        while (idx < n) {
            long long curH = stones[idx].h;
            vector<pair<long long, int>> levelUpdates;

            while (idx < n && stones[idx].h == curH) {
                long long dpVal = INF;
                if (curH == maxH && stones[idx].id == 0) {
                    dpVal = 0;
                } else {
                    long long prevBest = (best1.second != stones[idx].color) ? best1.first : best2.first;
                    if (prevBest < INF) {
                        dpVal = prevBest + stones[idx].cost;
                    }
                }

                if (curH == minH) {
                    ans = min(ans, dpVal);
                }
                levelUpdates.push_back({dpVal, stones[idx].color});
                idx++;
            }

            for (const auto& u : levelUpdates) {
                updateTop2(u.first, u.second);
            }
        }

        return ans >= INF ? -1 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minJumpsOrCostToBottom({10, 8, 6, 4, 2}, {1, 2, 2, 2, 1}) == 2); // 0(c=1) -> 1(c=2) -> 4(c=1)
    assert(sol.minJumpsOrCostToBottom({10, 8, 2}, {1, 1, 1}) == -1);           // all same color -> unreachable
    assert(sol.minJumpsOrCostToBottom({10, 8, 2}, {1, 2, 1}, {0, 5, 3}) == 8); // cost 5 + 3 = 8
    cout << "13_frog_jump_across_ponds passed all tests!\n";
    return 0;
}
