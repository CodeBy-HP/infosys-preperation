#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    int minAlternatingParityWindow(const string& S, const string& P) {
        int n = static_cast<int>(S.size());
        int m = static_cast<int>(P.size());
        if (m == 0) return 0;

        vector<array<int, 2>> bestStart(m, {-1, -1});
        int ans = numeric_limits<int>::max();

        for (int i = 0; i < n; ++i) {
            int p = i & 1;
            for (int j = m - 1; j >= 1; --j) {
                if (S[i] == P[j] && bestStart[j - 1][p ^ 1] != -1) {
                    bestStart[j][p] = max(bestStart[j][p], bestStart[j - 1][p ^ 1]);
                }
            }
            if (S[i] == P[0]) {
                bestStart[0][p] = i;
            }
            if (bestStart[m - 1][p] != -1) {
                ans = min(ans, i - bestStart[m - 1][p] + 1);
            }
        }

        return ans == numeric_limits<int>::max() ? -1 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minAlternatingParityWindow("abcbac", "ac") == 2);
    assert(sol.minAlternatingParityWindow("aab", "ab") == 2);
    assert(sol.minAlternatingParityWindow("axb", "ab") == -1); // indices 0 ('a', even) and 2 ('b', even) share parity!
    assert(sol.minAlternatingParityWindow("a", "a") == 1);
    cout << "39_min_substring_alternating_parity_subseq passed all tests!\n";
    return 0;
}
