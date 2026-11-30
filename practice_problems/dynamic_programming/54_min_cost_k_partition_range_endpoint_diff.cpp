#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = numeric_limits<long long>::max() / 4;

public:
    long long minKPartitionCost(const vector<long long>& A, int K) {
        int n = static_cast<int>(A.size());
        vector<vector<long long>> segCost(n, vector<long long>(n, 0));

        for (int l = 0; l < n; ++l) {
            long long mn = A[l], mx = A[l];
            for (int r = l; r < n; ++r) {
                mn = min(mn, A[r]);
                mx = max(mx, A[r]);
                segCost[l][r] = (mx - mn) + llabs(A[l] - A[r]);
            }
        }

        vector<long long> prevDp(n + 1, INF);
        prevDp[0] = 0;

        for (int k = 1; k <= K; ++k) {
            vector<long long> currDp(n + 1, INF);
            for (int i = k; i <= n; ++i) {
                for (int j = k - 1; j < i; ++j) {
                    if (prevDp[j] < INF) {
                        currDp[i] = min(currDp[i], prevDp[j] + segCost[j][i - 1]);
                    }
                }
            }
            prevDp.swap(currDp);
        }

        return prevDp[n];
    }
};

int main() {
    Solution sol;
    assert(sol.minKPartitionCost({1, 5, 2, 8}, 2) == 5);
    assert(sol.minKPartitionCost({3, 3, 3}, 2) == 0);
    assert(sol.minKPartitionCost({10, 1, 10, 1}, 4) == 0);
    assert(sol.minKPartitionCost({1, 10, 2}, 1) == 10); // (10-1) + |1-2| = 10
    cout << "54_min_cost_k_partition_range_endpoint_diff passed all tests!\n";
    return 0;
}
