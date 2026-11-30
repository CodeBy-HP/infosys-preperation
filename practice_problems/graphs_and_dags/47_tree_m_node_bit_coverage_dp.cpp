#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    long long maxTreeBitCoverageScore(int n,
                                      const vector<pair<int, int>>& edges,
                                      int M,
                                      int B,
                                      const vector<long long>& val,
                                      const vector<int>& nodeMask,
                                      long long pairBonus,
                                      long long perBitBonus,
                                      long long fullBonus) {
        vector<vector<int>> adj(n);
        for (const auto& [u, v] : edges) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int fullMask = (1 << B) - 1;
        int maskCount = 1 << B;

        // dp[u][t][k][mask]
        vector<array<vector<vector<long long>>, 2>> dp(n);
        vector<int> sz(n, 0);

        auto dfs = [&](auto&& self, int u, int p) -> void {
            sz[u] = 1;
            dp[u][0].assign(2, vector<long long>(maskCount, NEG_INF));
            dp[u][1].assign(2, vector<long long>(maskCount, NEG_INF));
            dp[u][0][0][0] = 0;
            dp[u][1][1][nodeMask[u]] = val[u];

            for (int v : adj[u]) {
                if (v == p) continue;
                self(self, v, u);

                int limitU = min(M, sz[u]);
                int limitV = min(M, sz[v]);
                int newLimit = min(M, sz[u] + sz[v]);

                array<vector<vector<long long>>, 2> nextDp;
                nextDp[0].assign(newLimit + 1, vector<long long>(maskCount, NEG_INF));
                nextDp[1].assign(newLimit + 1, vector<long long>(maskCount, NEG_INF));

                for (int tu = 0; tu < 2; ++tu) {
                    for (int ku = 0; ku <= limitU; ++ku) {
                        for (int mu = 0; mu < maskCount; ++mu) {
                            long long curU = dp[u][tu][ku][mu];
                            if (curU == NEG_INF) continue;

                            for (int tv = 0; tv < 2; ++tv) {
                                long long edgeAdd = (tu == 1 && tv == 1) ? pairBonus : 0LL;
                                for (int kv = 0; kv <= limitV && ku + kv <= newLimit; ++kv) {
                                    for (int mv = 0; mv < maskCount; ++mv) {
                                        long long curV = dp[v][tv][kv][mv];
                                        if (curV == NEG_INF) continue;
                                        int nk = ku + kv;
                                        int nm = mu | mv;
                                        nextDp[tu][nk][nm] = max(nextDp[tu][nk][nm], curU + curV + edgeAdd);
                                    }
                                }
                            }
                        }
                    }
                }

                dp[u] = std::move(nextDp);
                sz[u] += sz[v];
            }
        };

        dfs(dfs, 0, -1);

        long long best = NEG_INF;
        for (int mask = 0; mask < maskCount; ++mask) {
            long long covBonus = __builtin_popcount(mask) * perBitBonus + (mask == fullMask ? fullBonus : 0LL);
            for (int t = 0; t < 2; ++t) {
                if (dp[0][t][M][mask] > NEG_INF) {
                    best = max(best, dp[0][t][M][mask] + covBonus);
                }
            }
        }
        return best;
    }
};

static long long bruteTreeScore(int n,
                                const vector<pair<int, int>>& edges,
                                int M,
                                int B,
                                const vector<long long>& val,
                                const vector<int>& nodeMask,
                                long long pairBonus,
                                long long perBitBonus,
                                long long fullBonus) {
    long long best = numeric_limits<long long>::lowest();
    int fullMask = (1 << B) - 1;
    for (int sub = 0; sub < (1 << n); ++sub) {
        if (__builtin_popcount(sub) != M) continue;
        long long score = 0;
        int cov = 0;
        for (int i = 0; i < n; ++i) {
            if (sub & (1 << i)) {
                score += val[i];
                cov |= nodeMask[i];
            }
        }
        for (const auto& [u, v] : edges) {
            if ((sub & (1 << u)) && (sub & (1 << v))) score += pairBonus;
        }
        score += __builtin_popcount(cov) * perBitBonus;
        if (cov == fullMask) score += fullBonus;
        best = max(best, score);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxTreeBitCoverageScore(4, {{0, 1}, {0, 2}, {1, 3}}, 2, 2,
                                       {5, 4, 6, 3}, {1, 2, 1, 3}, 10, 2, 5) == 28);

    int n = 6, B = 3;
    vector<pair<int, int>> edges = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}};
    vector<long long> val = {4, -2, 7, 5, 3, 6};
    vector<int> masks = {1, 2, 4, 3, 5, 6};
    for (int m = 1; m <= n; ++m) {
        assert(sol.maxTreeBitCoverageScore(n, edges, m, B, val, masks, 5, 3, 12) ==
               bruteTreeScore(n, edges, m, B, val, masks, 5, 3, 12));
    }
    cout << "47_tree_m_node_bit_coverage_dp passed all tests!\n";
    return 0;
}
