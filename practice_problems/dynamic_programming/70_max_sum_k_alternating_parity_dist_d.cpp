#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    pair<bool, long long> maxAlternatingParitySumDistD(const vector<long long>& A, int K, int D) {
        int n = static_cast<int>(A.size());
        long long best = numeric_limits<long long>::lowest();
        bool found = false;

        for (int rem = 0; rem < D && rem < n; ++rem) {
            int altLen = 0;
            long long winSum = 0;
            int stepCount = 0;

            for (int pos = rem; pos < n; pos += D) {
                stepCount++;
                winSum += A[pos];
                if (stepCount > K) {
                    winSum -= A[pos - K * D];
                }

                if (pos == rem || ((A[pos] & 1LL) != (A[pos - D] & 1LL))) {
                    altLen++;
                } else {
                    altLen = 1;
                }

                if (stepCount >= K && altLen >= K) {
                    best = max(best, winSum);
                    found = true;
                }
            }
        }
        return {found, found ? best : -1LL};
    }
};

int main() {
    Solution sol;
    auto r1 = sol.maxAlternatingParitySumDistD({2, 10, 3, 20, 4, 5, 6}, 3, 2);
    assert(r1.first && r1.second == 9); // [2, 3, 4] at indices 0, 2, 4
    auto r2 = sol.maxAlternatingParitySumDistD({1, 2, 4, 5, 7, 8}, 3, 2);
    assert(r2.first && r2.second == 15); // [2, 5, 8] at indices 1, 3, 5
    auto r3 = sol.maxAlternatingParitySumDistD({2, 4, 6, 8}, 2, 1);
    assert(!r3.first && r3.second == -1);
    cout << "70_max_sum_k_alternating_parity_dist_d passed all tests!\n";
    return 0;
}
