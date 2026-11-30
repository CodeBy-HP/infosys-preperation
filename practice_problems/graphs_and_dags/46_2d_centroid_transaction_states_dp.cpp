#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <cstdlib>
#include <numeric>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    // Computes maximum sequence score over transaction state DAG with 2D centroid distance term
    long long maxCentroidStateSequence(const vector<pair<long long, long long>>& coords,
                                       const vector<long long>& reward,
                                       const vector<array<long long, 3>>& edges, // {u, v, edgeBonus}
                                       long long centroidPenaltyPerDist) {
        int n = static_cast<int>(coords.size());
        if (n == 0) return 0;

        // Exact integer centroid scaling: centroid = (sumX / n, sumY / n)
        long long sumX = 0, sumY = 0;
        for (const auto& [px, py] : coords) {
            sumX += px;
            sumY += py;
        }
        long long cx = sumX / n;
        long long cy = sumY / n;

        vector<long long> nodeScore(n);
        for (int i = 0; i < n; ++i) {
            long long manhattan = llabs(coords[i].first - cx) + llabs(coords[i].second - cy);
            nodeScore[i] = reward[i] - centroidPenaltyPerDist * manhattan;
        }

        vector<vector<pair<int, long long>>> adj(n);
        vector<int> indeg(n, 0);
        for (const auto& e : edges) {
            int u = static_cast<int>(e[0]);
            int v = static_cast<int>(e[1]);
            adj[u].push_back({v, e[2]});
            indeg[v]++;
        }

        vector<long long> dp(n, NEG_INF);
        dp[0] = nodeScore[0];

        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indeg[i] == 0) q.push(i);
        }

        long long best = dp[0];
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (dp[u] > NEG_INF) best = max(best, dp[u]);

            for (const auto& [v, bonus] : adj[u]) {
                if (dp[u] > NEG_INF) {
                    dp[v] = max(dp[v], dp[u] + bonus + nodeScore[v]);
                }
                if (--indeg[v] == 0) q.push(v);
            }
        }

        return best;
    }
};

int main() {
    Solution sol;
    // Centroid = (sumX/4, sumY/4) = (2, 1)
    // Manhattan distances to (2,1): [3, 1, 1, 3]
    // With reward = [10, 8, 12, 15], penalty = 1 -> nodeScore = [7, 7, 11, 12]
    // 0 -> 1 -> 3: 7 + (-2 + 7) + (-3 + 12) = 21
    // 0 -> 2 -> 3: 7 + (-5 + 11) + (-1 + 12) = 24
    vector<pair<long long, long long>> coords = {{0, 0}, {2, 0}, {2, 2}, {4, 2}};
    vector<long long> reward = {10, 8, 12, 15};
    vector<array<long long, 3>> edges = {{0, 1, -2}, {0, 2, -5}, {1, 3, -3}, {2, 3, -1}};
    assert(sol.maxCentroidStateSequence(coords, reward, edges, 1) == 24);
    cout << "46_2d_centroid_transaction_states_dp passed all tests!\n";
    return 0;
}
