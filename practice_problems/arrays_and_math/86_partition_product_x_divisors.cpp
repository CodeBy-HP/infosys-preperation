#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countValidPartitions(const vector<int>& A, long long X) {
        int n = static_cast<int>(A.size());
        int maxVal = max(2, *max_element(A.begin(), A.end()));

        vector<int> spf(maxVal + 1, 0);
        for (int i = 2; i <= maxVal; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= maxVal; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }

        auto factorize = [&](int v) {
            vector<pair<int, int>> pf;
            while (v > 1) {
                int p = spf[v], cnt = 0;
                while (v % p == 0) {
                    v /= p;
                    cnt++;
                }
                pf.push_back({p, cnt});
            }
            return pf;
        };

        vector<long long> exp(maxVal + 1, 0);
        long long divCount = 1;

        auto applyFactors = [&](const vector<pair<int, int>>& pf, int sign) {
            for (const auto& [p, c] : pf) {
                divCount /= (exp[p] + 1);
                exp[p] += sign * c;
                divCount *= (exp[p] + 1);
            }
        };

        auto canRemove = [&](const vector<pair<int, int>>& pf) -> bool {
            long long nextDiv = divCount;
            for (const auto& [p, c] : pf) {
                nextDiv /= (exp[p] + 1);
                nextDiv *= (exp[p] - c + 1);
            }
            return nextDiv >= X;
        };

        vector<vector<pair<int, int>>> facs(n);
        for (int i = 0; i < n; ++i) facs[i] = factorize(A[i]);

        vector<long long> prefDp(n + 1, 0);
        prefDp[0] = 1; // dp[0] = 1

        int l = 0;
        long long lastDp = 0;
        for (int r = 0; r < n; ++r) {
            applyFactors(facs[r], +1);
            while (l < r && canRemove(facs[l])) {
                applyFactors(facs[l], -1);
                l++;
            }

            long long dpVal = (divCount >= X) ? prefDp[l] : 0;
            lastDp = dpVal;
            prefDp[r + 1] = (prefDp[r] + dpVal) % MOD;
        }
        return lastDp;
    }
};

int main() {
    Solution sol;
    assert(sol.countValidPartitions({2, 2}, 2) == 2);
    assert(sol.countValidPartitions({2, 6, 8}, 5) == 1);
    assert(sol.countValidPartitions({2, 2, 3, 2, 2}, 3) == 3);
    cout << "86_partition_product_x_divisors passed all tests!\n";
    return 0;
}
