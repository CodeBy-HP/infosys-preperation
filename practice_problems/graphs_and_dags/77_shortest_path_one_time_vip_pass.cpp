#include <iostream>
#include <vector>
#include <queue>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

    struct State {
        long long d;
        int u, s;
        bool operator>(const State& other) const { return d > other.d; }
    };

public:
    long long minCostWithVipPass(int n,
                                 const vector<pair<int, int>>& edges,
                                 const vector<long long>& cost,
                                 int src,
                                 int dst,
                                 bool allowVipOnDest = false) {
        vector<vector<int>> adj(n);
        for (const auto& [u, v] : edges) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<array<long long, 3>> dist(n, {INF, INF, INF});
        priority_queue<State, vector<State>, greater<State>> pq;

        dist[src][0] = cost[src];
        pq.push({cost[src], src, 0});

        if (src != dst || allowVipOnDest) {
            dist[src][1] = 0;
            pq.push({0, src, 1});
        }

        while (!pq.empty()) {
            auto [d, u, s] = pq.top();
            pq.pop();
            if (d != dist[u][s]) continue;

            for (int v : adj[u]) {
                if (s == 0) {
                    if (d + cost[v] < dist[v][0]) {
                        dist[v][0] = d + cost[v];
                        pq.push({dist[v][0], v, 0});
                    }
                    if ((v != dst || allowVipOnDest) && d < dist[v][1]) {
                        dist[v][1] = d;
                        pq.push({dist[v][1], v, 1});
                    }
                } else if (s == 1) {
                    long long nd = d + 2LL * cost[v];
                    if (nd < dist[v][2]) {
                        dist[v][2] = nd;
                        pq.push({nd, v, 2});
                    }
                } else {
                    long long nd = d + cost[v];
                    if (nd < dist[v][2]) {
                        dist[v][2] = nd;
                        pq.push({nd, v, 2});
                    }
                }
            }
        }

        long long ans = min(dist[dst][0], dist[dst][2]);
        if (allowVipOnDest) ans = min(ans, dist[dst][1]);
        return ans >= INF / 2 ? -1 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minCostWithVipPass(4, {{0, 1}, {1, 2}, {2, 3}}, {10, 2, 10, 3}, 0, 3) == 17);
    assert(sol.minCostWithVipPass(3, {{0, 1}, {1, 2}}, {5, 100, 1}, 0, 2) == 7);
    assert(sol.minCostWithVipPass(3, {{0, 1}}, {5, 10, 100}, 0, 2) == -1);
    cout << "77_shortest_path_one_time_vip_pass passed all tests!\n";
    return 0;
}
