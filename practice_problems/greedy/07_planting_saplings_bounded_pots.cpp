#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int maxSeedsPlanted(vector<int> seeds, vector<int> pots, bool strictUpper = true) {
        sort(seeds.begin(), seeds.end());
        sort(pots.begin(), pots.end());

        size_t i = 0, j = 0;
        int planted = 0;

        while (i < seeds.size() && j < pots.size()) {
            long long r = seeds[i];
            long long p = pots[j];

            if (p < r) {
                j++; // Pot too small for current seed and all larger seeds
            } else if ((strictUpper && p >= 2 * r) || (!strictUpper && p > 2 * r)) {
                i++; // Seed too small for current pot and all larger pots
            } else {
                planted++;
                i++;
                j++;
            }
        }
        return planted;
    }
};

int main() {
    Solution sol;
    assert(sol.maxSeedsPlanted({2, 3, 4}, {3, 5, 8}, true) == 2);
    assert(sol.maxSeedsPlanted({2, 3, 4}, {3, 5, 8}, false) == 3);
    assert(sol.maxSeedsPlanted({5, 10}, {1, 2, 3}, true) == 0);
    cout << "07_planting_saplings_bounded_pots passed all tests!\n";
    return 0;
}
