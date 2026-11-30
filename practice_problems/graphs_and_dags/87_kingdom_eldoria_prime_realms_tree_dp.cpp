#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countPrimeRealmSubsets(int N, const vector<int>& parentArr) {
        vector<vector<int>> children(N + 1);
        for (int i = 2; i <= N; ++i) {
            children[parentArr[i - 1]].push_back(i);
        }

        // Iterative post-order traversal to avoid deep recursion on N <= 5000 paths
        vector<int> order;
        order.reserve(N);
        vector<int> stk{1};
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            order.push_back(u);
            for (int v : children[u]) stk.push_back(v);
        }

        vector<array<vector<long long>, 2>> dp(N + 1);
        vector<int> sz(N + 1, 0);

        for (int idx = N - 1; idx >= 0; --idx) {
            int u = order[idx];
            sz[u] = 1;
            dp[u][0].assign(2, 0);
            dp[u][1].assign(2, 0);
            dp[u][0][0] = 1;
            dp[u][1][1] = 1;

            for (int v : children[u]) {
                int newSz = sz[u] + sz[v];
                array<vector<long long>, 2> ndp;
                ndp[0].assign(newSz + 1, 0);
                ndp[1].assign(newSz + 1, 0);

                for (int cu = 0; cu <= sz[u]; ++cu) {
                    long long u0 = dp[u][0][cu];
                    long long u1 = dp[u][1][cu];
                    if (u0 == 0 && u1 == 0) continue;

                    for (int cv = 0; cv <= sz[v]; ++cv) {
                        long long v0 = dp[v][0][cv];
                        long long v1 = dp[v][1][cv];
                        if (v0 == 0 && v1 == 0) continue;

                        long long vSum = (v0 + v1) % MOD;
                        if (u0 > 0) {
                            ndp[0][cu + cv] = (ndp[0][cu + cv] + u0 * vSum) % MOD;
                        }
                        if (u1 > 0) {
                            if (v0 > 0) {
                                ndp[1][cu + cv] = (ndp[1][cu + cv] + u1 * v0) % MOD;
                            }
                            if (v1 > 0) {
                                // Edge (u, v) merges two realms into one!
                                ndp[1][cu + cv - 1] = (ndp[1][cu + cv - 1] + u1 * v1) % MOD;
                            }
                        }
                    }
                }

                dp[u] = std::move(ndp);
                sz[u] = newSz;
            }
        }

        vector<bool> isPrime(N + 1, true);
        if (N >= 0) isPrime[0] = false;
        if (N >= 1) isPrime[1] = false;
        for (int p = 2; 1LL * p * p <= N; ++p) {
            if (isPrime[p]) {
                for (int m = p * p; m <= N; m += p) isPrime[m] = false;
            }
        }

        long long ans = 0;
        for (int p = 2; p <= N; ++p) {
            if (isPrime[p]) {
                ans = (ans + dp[1][0][p] + dp[1][1][p]) % MOD;
            }
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.countPrimeRealmSubsets(3, {-1, 1, 1}) == 1);
    assert(sol.countPrimeRealmSubsets(4, {-1, 1, 1, 1}) == 4);
    assert(sol.countPrimeRealmSubsets(4, {-1, 1, 2, 1}) == 5);
    cout << "87_kingdom_eldoria_prime_realms_tree_dp passed all tests!\n";
    return 0;
}
