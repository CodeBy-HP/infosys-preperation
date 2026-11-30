#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <numeric>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr int LOG = 19;

    int findRoot(vector<int>& dsu, int x) {
        return dsu[x] == x ? x : (dsu[x] = findRoot(dsu, dsu[x]));
    }

public:
    vector<int> earliestWalkTimestamps(int n,
                                       const vector<pair<int, int>>& edges,
                                       const vector<array<int, 3>>& queries) {
        int baseNodes = 2 * n;
        int maxNodes = baseNodes + 2 * static_cast<int>(edges.size()) + 1;

        vector<int> dsu(baseNodes);
        iota(dsu.begin(), dsu.end(), 0);
        vector<int> rep(baseNodes);
        iota(rep.begin(), rep.end(), 0);

        vector<vector<int>> children(maxNodes);
        vector<int> nodeTime(maxNodes, 0);
        vector<int> parent(maxNodes, -1);
        int nextNode = baseNodes;

        auto addEdge = [&](int a, int b, int t) {
            int ra = findRoot(dsu, a);
            int rb = findRoot(dsu, b);
            if (ra == rb) return;

            int w = nextNode++;
            nodeTime[w] = t;
            children[w].push_back(rep[ra]);
            children[w].push_back(rep[rb]);
            parent[rep[ra]] = w;
            parent[rep[rb]] = w;

            dsu[rb] = ra;
            rep[ra] = w;
        };

        for (int t = 0; t < static_cast<int>(edges.size()); ++t) {
            auto [u, v] = edges[t];
            addEdge(2 * u, 2 * v + 1, t + 1);
            addEdge(2 * u + 1, 2 * v, t + 1);
        }

        vector<vector<int>> up(LOG, vector<int>(nextNode, -1));
        vector<int> depth(nextNode, 0);

        for (int r = nextNode - 1; r >= 0; --r) {
            if (parent[r] == -1) {
                // BFS from root r to fill depth and parent
                queue<int> q;
                q.push(r);
                up[0][r] = r;
                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();
                    for (int ch : children[curr]) {
                        depth[ch] = depth[curr] + 1;
                        up[0][ch] = curr;
                        q.push(ch);
                    }
                }
            }
        }

        for (int k = 1; k < LOG; ++k) {
            for (int v = 0; v < nextNode; ++v) {
                up[k][v] = up[k - 1][up[k - 1][v]];
            }
        }

        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            int diff = depth[a] - depth[b];
            for (int k = 0; k < LOG; ++k) {
                if (diff & (1 << k)) a = up[k][a];
            }
            if (a == b) return a;
            for (int k = LOG - 1; k >= 0; --k) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int u = q[0], v = q[1], p = q[2];
            if (u == v && p == 0) {
                ans.push_back(0);
                continue;
            }
            int a = 2 * u;
            int b = 2 * v + p;
            if (findRoot(dsu, a) != findRoot(dsu, b)) {
                ans.push_back(-1);
            } else {
                ans.push_back(nodeTime[lca(a, b)]);
            }
        }
        return ans;
    }
};

static vector<int> bruteParityQueries(int n,
                                      const vector<pair<int, int>>& edges,
                                      const vector<array<int, 3>>& queries) {
    vector<int> ans(queries.size(), -1);
    vector<vector<int>> adj(n);
    for (int t = 0; t <= static_cast<int>(edges.size()); ++t) {
        if (t > 0) {
            auto [u, v] = edges[t - 1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for (size_t qi = 0; qi < queries.size(); ++qi) {
            if (ans[qi] != -1) continue;
            int u = queries[qi][0], v = queries[qi][1], p = queries[qi][2];
            vector<array<bool, 2>> vis(n, {false, false});
            queue<pair<int, int>> q;
            vis[u][0] = true;
            q.push({u, 0});
            while (!q.empty()) {
                auto [cur, cp] = q.front();
                q.pop();
                for (int nxt : adj[cur]) {
                    if (!vis[nxt][cp ^ 1]) {
                        vis[nxt][cp ^ 1] = true;
                        q.push({nxt, cp ^ 1});
                    }
                }
            }
            if (vis[v][p]) ans[qi] = t;
        }
    }
    return ans;
}

int main() {
    Solution sol;
    int n = 4;
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {0, 2}, {2, 3}};
    vector<array<int, 3>> queries = {
        {0, 2, 0}, {0, 2, 1}, {0, 0, 0}, {0, 0, 1}, {0, 3, 0}, {0, 3, 1}
    };
    auto got = sol.earliestWalkTimestamps(n, edges, queries);
    auto exp = bruteParityQueries(n, edges, queries);
    assert(got == exp);
    assert(got == vector<int>({2, 3, 0, 3, 4, 4}));
    cout << "42_edge_parity_graph_queries passed all tests!\n";
    return 0;
}
