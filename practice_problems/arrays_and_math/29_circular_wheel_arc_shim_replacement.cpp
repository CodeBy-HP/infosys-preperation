#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>
#include <limits>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minWheelPenalty(const vector<long long>& arc,
                              const vector<long long>& shim,
                              long long rate) {
        long long totalSum = accumulate(arc.begin(), arc.end(), 0LL);
        long long best = numeric_limits<long long>::max();

        for (size_t i = 0; i < arc.size(); ++i) {
            long long newTotal = totalSum - arc[i] + shim[i];
            long long cost = llabs(360LL - newTotal) * rate;
            best = min(best, cost);
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.minWheelPenalty({100, 120, 130}, {115, 130, 100}, 5) == 0);
    assert(sol.minWheelPenalty({200, 150}, {180, 165}, 4) == 20);
    assert(sol.minWheelPenalty({360}, {350}, 10) == 100);
    cout << "29_circular_wheel_arc_shim_replacement passed all tests!\n";
    return 0;
}
