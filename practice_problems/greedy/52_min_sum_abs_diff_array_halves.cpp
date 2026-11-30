#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minHalfPairingCost(const vector<long long>& A) {
        int m = static_cast<int>(A.size()) / 2;
        vector<long long> h1(A.begin(), A.begin() + m);
        vector<long long> h2(A.begin() + m, A.end());

        sort(h1.begin(), h1.end());
        sort(h2.begin(), h2.end());

        long long cost = 0;
        for (int i = 0; i < m; ++i) {
            cost += llabs(h1[i] - h2[i]);
        }
        return cost;
    }
};

int main() {
    Solution sol;
    assert(sol.minHalfPairingCost({4, 1, 2, 3}) == 2);
    assert(sol.minHalfPairingCost({10, 20, 5, 15}) == 10);
    assert(sol.minHalfPairingCost({7, 7}) == 0);
    cout << "52_min_sum_abs_diff_array_halves passed all tests!\n";
    return 0;
}
