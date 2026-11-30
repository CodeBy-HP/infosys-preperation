#include <iostream>
#include <vector>
#include <numeric>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countAlternatingGcdLcmArrays(int n, int m, int g, long long l) {
        if (n <= 0) return 0;

        vector<vector<int>> oddAdj(m + 1), evenAdj(m + 1);
        for (int u = 1; u <= m; ++u) {
            for (int v = 1; v <= m; ++v) {
                int gc = std::gcd(u, v);
                if (gc > g) oddAdj[u].push_back(v);
                long long lc = (1LL * u / gc) * v;
                if (lc < l) evenAdj[u].push_back(v);
            }
        }

        vector<long long> dp(m + 1, 1);
        for (int pos = 1; pos <= n - 1; ++pos) {
            vector<long long> ndp(m + 1, 0);
            const auto& adj = (pos & 1) ? oddAdj : evenAdj;
            for (int u = 1; u <= m; ++u) {
                if (dp[u] == 0) continue;
                for (int v : adj[u]) {
                    ndp[v] = (ndp[v] + dp[u]) % MOD;
                }
            }
            dp.swap(ndp);
        }

        long long total = 0;
        for (int v = 1; v <= m; ++v) {
            total = (total + dp[v]) % MOD;
        }
        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.countAlternatingGcdLcmArrays(2, 4, 1, 5) == 5);
    assert(sol.countAlternatingGcdLcmArrays(3, 4, 1, 5) == 14);
    assert(sol.countAlternatingGcdLcmArrays(1, 5, 10, 1) == 5);
    cout << "78_alternating_gcd_lcm_array_count passed all tests!\n";
    return 0;
}
