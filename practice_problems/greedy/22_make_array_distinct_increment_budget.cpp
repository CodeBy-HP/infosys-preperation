#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minIncrementsDistinct(vector<long long> A, long long M) {
        sort(A.begin(), A.end());
        long long cost = 0;

        for (size_t i = 1; i < A.size(); ++i) {
            if (A[i] <= A[i - 1]) {
                long long need = A[i - 1] + 1 - A[i];
                cost += need;
                if (cost > M) return -1;
                A[i] = A[i - 1] + 1;
            }
        }
        return cost <= M ? cost : -1;
    }
};

int main() {
    Solution sol;
    assert(sol.minIncrementsDistinct({1, 1, 1}, 5) == 3);
    assert(sol.minIncrementsDistinct({3, 3}, 5) == 1);
    assert(sol.minIncrementsDistinct({2, 2, 2}, 2) == -1);
    assert(sol.minIncrementsDistinct({3, 2, 1, 2, 1, 7}, 20) == 6);
    cout << "22_make_array_distinct_increment_budget passed all tests!\n";
    return 0;
}
