#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int longestAlternatingSignSubarray(const vector<int>& A, const vector<int>& B) {
        int posLen = 0, negLen = 0, best = 0;
        for (size_t i = 0; i < A.size(); ++i) {
            bool hasPos = (A[i] > 0) || (B[i] > 0);
            bool hasNeg = (A[i] < 0) || (B[i] < 0);

            int nextPos = hasPos ? (negLen + 1) : 0;
            int nextNeg = hasNeg ? (posLen + 1) : 0;

            posLen = nextPos;
            negLen = nextNeg;
            best = max({best, posLen, negLen});
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.longestAlternatingSignSubarray({1, 2, -3, 4}, {-5, -1, 2, -6}) == 4);
    assert(sol.longestAlternatingSignSubarray({1, 2, 3}, {4, 5, 6}) == 1);
    assert(sol.longestAlternatingSignSubarray({1, 2, -3, -4, 5}, {2, -1, 4, 6, -2}) == 5); // [1, -1, 4, -4, 5]
    cout << "71_longest_alternating_sign_two_arrays passed all tests!\n";
    return 0;
}
