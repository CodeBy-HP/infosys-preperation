#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Variant 1: Sorted contiguous window [l..r] containing K with sum(A[l..r]) <= L
    long long maxRangeWithinSumBudget(vector<long long> A, long long K, long long L) {
        sort(A.begin(), A.end());
        int n = static_cast<int>(A.size());
        auto it = find(A.begin(), A.end(), K);
        if (it == A.end() || K > L) return -1;

        int firstK = static_cast<int>(it - A.begin());
        int lastK = static_cast<int>(upper_bound(A.begin(), A.end(), K) - A.begin()) - 1;

        long long best = 0;
        // Anchor window across occurrences of K using sliding left/right pointers
        int l = 0;
        long long currSum = 0;
        for (int i = 0; i < firstK; ++i) currSum += A[i];

        for (int r = firstK; r < n; ++r) {
            currSum += A[r];
            while (l <= min(r, lastK) && currSum > L) {
                currSum -= A[l++];
            }
            if (l <= lastK && currSum <= L) {
                best = max(best, A[r] - A[l]);
            }
        }
        return best;
    }

    // Variant 2: Maximum range expandable from K with adjacent gap <= L
    long long maxRangeWithAdjacentGap(vector<long long> A, long long K, long long L) {
        sort(A.begin(), A.end());
        int n = static_cast<int>(A.size());
        auto it = find(A.begin(), A.end(), K);
        if (it == A.end()) return -1;

        int l = static_cast<int>(it - A.begin());
        int r = l;
        while (l > 0 && A[l] - A[l - 1] <= L) --l;
        while (r + 1 < n && A[r + 1] - A[r] <= L) ++r;
        return A[r] - A[l];
    }
};

int main() {
    Solution sol;
    assert(sol.maxRangeWithinSumBudget({2, 5, 8, 12, 3}, 5, 20) == 6);   // [2, 3, 5, 8] -> 8 - 2 = 6
    assert(sol.maxRangeWithinSumBudget({1, 4, 5, 10}, 5, 19) == 6);      // [4, 5, 10] -> sum 19, 10 - 4 = 6
    assert(sol.maxRangeWithAdjacentGap({1, 10, 12, 15, 25}, 12, 3) == 5); // [10, 12, 15] -> 15 - 10 = 5
    cout << "37_subset_containing_key_k_max_minus_min passed all tests!\n";
    return 0;
}
