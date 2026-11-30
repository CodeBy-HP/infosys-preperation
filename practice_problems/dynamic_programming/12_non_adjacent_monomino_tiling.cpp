#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1e9 + 7;

    void fillCol(int r, int R, int domMask, int prevMonoMask,
                 int nextDomMask, int curMonoMask, bool prevRowMono,
                 long long ways, vector<vector<long long>>& nextDp) {
        if (r == R) {
            nextDp[nextDomMask][curMonoMask] = (nextDp[nextDomMask][curMonoMask] + ways) % MOD;
            return;
        }

        // If row r is already covered by a horizontal domino from col - 1
        if (domMask & (1 << r)) {
            fillCol(r + 1, R, domMask, prevMonoMask, nextDomMask, curMonoMask, false, ways, nextDp);
            return;
        }

        // Option 1: Place a 1x1 Monomino at (r, col)
        // Allowed only if neither (r, col - 1) nor (r - 1, col) is a monomino
        if (!prevRowMono && !(prevMonoMask & (1 << r))) {
            fillCol(r + 1, R, domMask, prevMonoMask, nextDomMask, curMonoMask | (1 << r), true, ways, nextDp);
        }

        // Option 2: Place a horizontal 1x2 Domino starting at (r, col) -> covers (r, col + 1)
        fillCol(r + 1, R, domMask, prevMonoMask, nextDomMask | (1 << r), curMonoMask, false, ways, nextDp);

        // Option 3: Place a vertical 2x1 Domino covering (r, col) and (r + 1, col)
        if (r + 1 < R && !(domMask & (1 << (r + 1)))) {
            fillCol(r + 2, R, domMask, prevMonoMask, nextDomMask, curMonoMask, false, ways, nextDp);
        }
    }

public:
    long long countMonominoDominoTilings(int R, int C) {
        int full = 1 << R;
        // dp[domMask][monoMask]
        vector<vector<long long>> dp(full, vector<long long>(full, 0));
        dp[0][0] = 1;

        for (int col = 0; col < C; col++) {
            vector<vector<long long>> nextDp(full, vector<long long>(full, 0));
            for (int dom = 0; dom < full; dom++) {
                for (int mono = 0; mono < full; mono++) {
                    if (dp[dom][mono] == 0) continue;
                    // Note: dom and mono cannot share bits, enforced naturally
                    fillCol(0, R, dom, mono, 0, 0, false, dp[dom][mono], nextDp);
                }
            }
            dp.swap(nextDp);
        }

        long long ans = 0;
        for (int mono = 0; mono < full; mono++) {
            ans = (ans + dp[0][mono]) % MOD;
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.countMonominoDominoTilings(2, 1) == 1);
    assert(sol.countMonominoDominoTilings(2, 2) == 2);
    assert(sol.countMonominoDominoTilings(2, 3) == 5);
    assert(sol.countMonominoDominoTilings(2, 4) == 11);
    cout << "12_non_adjacent_monomino_tiling passed all tests!\n";
    return 0;
}
