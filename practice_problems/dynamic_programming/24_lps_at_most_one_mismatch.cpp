#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int longestAlmostPalindromicSubseq(const string& s) {
        int n = static_cast<int>(s.size());
        if (n <= 1) return n;

        vector<vector<int>> dp0(n, vector<int>(n, 0));
        vector<vector<int>> dp1(n, vector<int>(n, 0));

        for (int i = 0; i < n; ++i) {
            dp0[i][i] = 1;
            dp1[i][i] = 1;
        }

        for (int len = 2; len <= n; ++len) {
            for (int l = 0; l + len - 1 < n; ++l) {
                int r = l + len - 1;
                dp0[l][r] = max(dp0[l + 1][r], dp0[l][r - 1]);
                dp1[l][r] = max(dp1[l + 1][r], dp1[l][r - 1]);

                if (s[l] == s[r]) {
                    int inner0 = (l + 1 <= r - 1) ? dp0[l + 1][r - 1] : 0;
                    int inner1 = (l + 1 <= r - 1) ? dp1[l + 1][r - 1] : 0;
                    dp0[l][r] = max(dp0[l][r], 2 + inner0);
                    dp1[l][r] = max(dp1[l][r], 2 + inner1);
                } else {
                    int inner0 = (l + 1 <= r - 1) ? dp0[l + 1][r - 1] : 0;
                    dp1[l][r] = max(dp1[l][r], 2 + inner0);
                }
            }
        }

        return dp1[0][n - 1];
    }
};

static int bruteAlmostPal(const string& s) {
    int n = static_cast<int>(s.size());
    int best = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        string sub;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) sub.push_back(s[i]);
        }
        int mismatches = 0;
        for (int i = 0, j = static_cast<int>(sub.size()) - 1; i < j; ++i, --j) {
            if (sub[i] != sub[j]) mismatches++;
        }
        if (mismatches <= 1) best = max(best, static_cast<int>(sub.size()));
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.longestAlmostPalindromicSubseq("abca") == 4);
    assert(sol.longestAlmostPalindromicSubseq("abcd") == 3);
    assert(sol.longestAlmostPalindromicSubseq("abacaba") == 7);

    vector<string> tests = {"a", "ab", "abcde", "aabbc", "xyzyx", "abba", "abcdefa"};
    for (const string& t : tests) {
        assert(sol.longestAlmostPalindromicSubseq(t) == bruteAlmostPal(t));
    }
    cout << "24_lps_at_most_one_mismatch passed all tests!\n";
    return 0;
}
