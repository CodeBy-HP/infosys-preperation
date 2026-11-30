#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxLeftMinusMiddlePlusRight(const vector<long long>& A, int L) {
        int n = static_cast<int>(A.size());
        int mCount = n - L + 1;
        vector<long long> W(mCount, 0);

        long long curr = 0;
        for (int i = 0; i < n; ++i) {
            curr += A[i];
            if (i >= L) curr -= A[i - L];
            if (i >= L - 1) W[i - L + 1] = curr;
        }

        vector<long long> prefMax(mCount), suffMax(mCount);
        prefMax[0] = W[0];
        for (int i = 1; i < mCount; ++i) prefMax[i] = max(prefMax[i - 1], W[i]);

        suffMax[mCount - 1] = W[mCount - 1];
        for (int i = mCount - 2; i >= 0; --i) suffMax[i] = max(suffMax[i + 1], W[i]);

        long long best = numeric_limits<long long>::lowest();
        for (int m = L; m <= n - 2 * L; ++m) {
            best = max(best, prefMax[m - L] - W[m] + suffMax[m + L]);
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.maxLeftMinusMiddlePlusRight({5, 1, -4, 2, 6}, 1) == 15);
    assert(sol.maxLeftMinusMiddlePlusRight({2, 3, -1, -2, 4, 5}, 2) == 17);
    assert(sol.maxLeftMinusMiddlePlusRight({1, 2, 3, 4, 5, 6}, 2) == 7); // LB=[1,2]=3, MB=[3,4]=7, RB=[5,6]=11 => 3-7+11=7
    cout << "35_three_non_overlapping_blocks passed all tests!\n";
    return 0;
}
