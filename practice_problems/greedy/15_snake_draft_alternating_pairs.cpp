#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    pair<long long, long long> snakeDraftScores(vector<int> arr) {
        sort(arr.rbegin(), arr.rend());
        long long scoreA = 0, scoreB = 0;

        for (int i = 0; i < static_cast<int>(arr.size()); i++) {
            bool toA = (i == 0) || (((i - 1) / 2) % 2 == 1);
            if (toA) scoreA += arr[i];
            else scoreB += arr[i];
        }
        return {scoreA, scoreB};
    }

    long long snakeDraftDiff(vector<int> arr) {
        auto [a, b] = snakeDraftScores(move(arr));
        return a - b;
    }
};

int main() {
    Solution sol;
    auto [a1, b1] = sol.snakeDraftScores({1, 2, 3, 4, 5});
    assert(a1 == 8 && b1 == 7);
    assert(sol.snakeDraftDiff({1, 2, 3, 4, 5}) == 1);
    assert(sol.snakeDraftDiff({10, 20, 30}) == 0); // 30 - (20+10) = 0
    cout << "15_snake_draft_alternating_pairs passed all tests!\n";
    return 0;
}
