#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minIncrementsDivisibleByIndex(const vector<long long>& A) {
        long long totalOps = 0;
        long long prev = 0;

        for (size_t idx = 0; idx < A.size(); ++idx) {
            long long pos = static_cast<long long>(idx + 1);
            long long minValid = max(A[idx], prev + 1);
            long long val = ((minValid + pos - 1) / pos) * pos;
            totalOps += val - A[idx];
            prev = val;
        }
        return totalOps;
    }
};

int main() {
    Solution sol;
    assert(sol.minIncrementsDivisibleByIndex({2, 1, 4}) == 5);
    assert(sol.minIncrementsDivisibleByIndex({3, 4, 5}) == 1);
    assert(sol.minIncrementsDivisibleByIndex({1, 2, 3, 4}) == 0);
    cout << "55_strictly_increasing_divisible_by_index passed all tests!\n";
    return 0;
}
