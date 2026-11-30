#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static char applyRot(char c, int rot) {
        return rot ? static_cast<char>('a' + (c - 'a' + 13) % 26) : c;
    }

public:
    int minRot13EditDistance(const string& w1, const string& w2) {
        int n = static_cast<int>(w1.size());
        int m = static_cast<int>(w2.size());

        vector<vector<array<int, 2>>> dp(n + 1, vector<array<int, 2>>(m + 1, {0, 0}));
        for (int i = 0; i <= n; ++i) {
            dp[i][m][0] = dp[i][m][1] = n - i;
        }
        for (int j = 0; j <= m; ++j) {
            dp[n][j][0] = dp[n][j][1] = m - j;
        }

        for (int i = n - 1; i >= 0; --i) {
            for (int j = m - 1; j >= 0; --j) {
                for (int rot = 0; rot < 2; ++rot) {
                    int subCost = (applyRot(w1[i], rot) == w2[j]) ? 0 : 1;
                    int best = subCost + dp[i + 1][j + 1][rot];
                    best = min(best, 1 + dp[i + 1][j][rot ^ 1]); // delete toggles rot
                    best = min(best, 1 + dp[i][j + 1][rot ^ 1]); // insert toggles rot
                    dp[i][j][rot] = best;
                }
            }
        }

        return dp[0][0][0];
    }
};

int main() {
    Solution sol;
    // Insert 'x' (cost 1, rot -> 1), then "na" -> "an" matches "an" cleanly for 0 cost!
    assert(sol.minRot13EditDistance("na", "xan") == 1);
    assert(sol.minRot13EditDistance("abc", "abc") == 0);
    assert(sol.minRot13EditDistance("uryyb", "xhello") == 1); // rot13("uryyb") == "hello"!
    cout << "66_rot13_toggling_edit_distance passed all tests!\n";
    return 0;
}
