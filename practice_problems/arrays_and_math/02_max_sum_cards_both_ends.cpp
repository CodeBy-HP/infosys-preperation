#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxScoreFromEnds(const vector<int>& cards, int T, int R) {
        int n = cards.size();
        int maxRight = min(R, T);

        // r = 0: take all T cards from the left end
        long long currSum = 0;
        for (int i = 0; i < T; i++) {
            currSum += cards[i];
        }

        long long best = currSum;
        for (int r = 1; r <= maxRight; r++) {
            currSum -= cards[T - r];
            currSum += cards[n - r];
            best = max(best, currSum);
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.maxScoreFromEnds({1, 2, 3, 4, 5, 6, 1}, 3, 2) == 8);
    assert(sol.maxScoreFromEnds({1, 2, 3, 4, 5, 6, 1}, 3, 3) == 12);
    assert(sol.maxScoreFromEnds({10, 2, 3, 20, 5}, 3, 2) == 35);
    cout << "02_max_sum_cards_both_ends passed all tests!\n";
    return 0;
}
