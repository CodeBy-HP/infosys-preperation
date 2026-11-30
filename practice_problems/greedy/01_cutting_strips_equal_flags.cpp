#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxFlagPieces(const vector<long long>& strip, long long L, long long C) {
        long long totalPieces = 0;
        long long remCuts = C;
        vector<long long> exactMultiples;
        long long nonMultipleCapacity = 0;

        for (long long s : strip) {
            if (s < L) continue;
            if (s == L) {
                totalPieces++;
            } else if (s % L == 0) {
                exactMultiples.push_back(s / L);
            } else {
                nonMultipleCapacity += s / L;
            }
        }

        // Complete smaller exact multiples first to claim +1 bonus pieces earlier
        sort(exactMultiples.begin(), exactMultiples.end());
        for (long long m : exactMultiples) {
            if (remCuts == 0) break;
            long long cutsNeeded = m - 1;
            if (remCuts >= cutsNeeded) {
                totalPieces += m;
                remCuts -= cutsNeeded;
            } else {
                totalPieces += remCuts;
                remCuts = 0;
            }
        }

        // Spend any remaining cuts on non-multiples (1 piece per cut)
        if (remCuts > 0) {
            totalPieces += min(remCuts, nonMultipleCapacity);
        }

        return totalPieces;
    }
};

int main() {
    Solution sol;
    assert(sol.maxFlagPieces({9, 10}, 3, 2) == 3);
    assert(sol.maxFlagPieces({3, 6, 12}, 3, 3) == 5);
    assert(sol.maxFlagPieces({7, 8, 9}, 3, 4) == 5); // 9 gives 3 for 2 cuts, remaining 2 cuts on 7/8 give 2
    cout << "01_cutting_strips_equal_flags passed all tests!\n";
    return 0;
}
