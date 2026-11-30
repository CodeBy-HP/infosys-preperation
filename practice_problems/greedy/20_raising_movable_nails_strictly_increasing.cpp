#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minWorkStrictlyIncreasing(const vector<long long>& height, const vector<int>& fixed) {
        int n = static_cast<int>(height.size());
        if (n <= 1) return 0;

        long long prev = height[0];
        long long work = 0;

        for (int i = 1; i < n; ++i) {
            if (fixed[i] == 1) {
                if (height[i] <= prev) return -1;
                prev = height[i];
            } else {
                long long target = max(height[i], prev + 1);
                work += target - height[i];
                prev = target;
            }
        }
        return work;
    }
};

int main() {
    Solution sol;
    assert(sol.minWorkStrictlyIncreasing({4, 3}, {1, 0}) == 2);
    assert(sol.minWorkStrictlyIncreasing({5, 4}, {1, 1}) == -1);
    assert(sol.minWorkStrictlyIncreasing({1, 1, 1, 5}, {0, 0, 0, 1}) == 3); // [1,2,3,5]
    assert(sol.minWorkStrictlyIncreasing({1, 1, 1, 3}, {0, 0, 0, 1}) == -1); // needs [1,2,3,4], conflicts with fixed 3
    cout << "20_raising_movable_nails_strictly_increasing passed all tests!\n";
    return 0;
}
