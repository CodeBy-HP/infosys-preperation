#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long countSameParityPartitions(const vector<long long>& A, int K) {
        int n = static_cast<int>(A.size());
        if (n < K || K <= 0) return 0;

        vector<long long> dpPrev(n, 0);
        for (int k = 1; k <= K; ++k) {
            vector<long long> dpCurr(n, 0);
            array<long long, 2> sumParity{0, 0};

            for (int i = 0; i < n; ++i) {
                long long enter = (i == 0) ? (k == 1 ? 1LL : 0LL) : dpPrev[i - 1];
                int p = static_cast<int>(A[i] & 1LL);
                sumParity[p] = (sumParity[p] + enter) % MOD;
                dpCurr[i] = sumParity[p];
            }
            dpPrev.swap(dpCurr);
        }

        return dpPrev[n - 1];
    }
};

static long long bruteSameParity(const vector<long long>& A, int K) {
    int n = static_cast<int>(A.size());
    long long cnt = 0;
    auto dfs = [&](auto&& self, int start, int partsLeft) -> void {
        if (partsLeft == 0) {
            if (start == n) cnt++;
            return;
        }
        for (int end = start; end <= n - partsLeft; ++end) {
            if ((A[start] & 1LL) == (A[end] & 1LL)) {
                self(self, end + 1, partsLeft - 1);
            }
        }
    };
    dfs(dfs, 0, K);
    return cnt % 1000000007LL;
}

int main() {
    Solution sol;
    assert(sol.countSameParityPartitions({2, 4, 6}, 2) == 2);
    assert(sol.countSameParityPartitions({2, 3, 4}, 2) == 0);
    assert(sol.countSameParityPartitions({1, 2, 1, 2}, 2) == 2);

    vector<long long> arr = {1, 2, 4, 3, 5, 6, 8};
    for (int k = 1; k <= 5; ++k) {
        assert(sol.countSameParityPartitions(arr, k) == bruteSameParity(arr, k));
    }
    cout << "67_same_parity_k_partitions passed all tests!\n";
    return 0;
}
