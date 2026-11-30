#include <iostream>
#include <string>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    int minMismatchesAfterOneToggle(const string& s) {
        int n = static_cast<int>(s.size());
        if (n <= 1) return 0;

        int base = 0;
        for (int i = 0; i + 1 < n; ++i) {
            if (s[i] != s[i + 1]) base++;
        }

        int minDelta = numeric_limits<int>::max();
        for (int i = 0; i < n; ++i) {
            int delta = 0;
            if (i > 0) delta += (s[i - 1] != s[i]) ? -1 : 1;
            if (i + 1 < n) delta += (s[i] != s[i + 1]) ? -1 : 1;
            minDelta = min(minDelta, delta);
        }

        return base + minDelta;
    }
};

int main() {
    Solution sol;
    assert(sol.minMismatchesAfterOneToggle("ACA") == 0);
    assert(sol.minMismatchesAfterOneToggle("AAA") == 1);
    assert(sol.minMismatchesAfterOneToggle("AC") == 0);
    assert(sol.minMismatchesAfterOneToggle("A") == 0);
    cout << "48_single_char_toggle_min_mismatches passed all tests!\n";
    return 0;
}
