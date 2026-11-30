#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long twoCitySchedCost(vector<array<long long, 2>> costs) {
        sort(costs.begin(), costs.end(), [](const auto& a, const auto& b) {
            return (a[0] - a[1]) < (b[0] - b[1]);
        });
        long long total = 0;
        int n = static_cast<int>(costs.size()) / 2;
        for (int i = 0; i < n; ++i) total += costs[i][0];
        for (int i = n; i < 2 * n; ++i) total += costs[i][1];
        return total;
    }

    long long maxProductStrictlyIncreasing(const vector<long long>& A) {
        if (A.empty()) return 0;
        long long ans = A[0];
        long long curMax = A[0], curMin = A[0];

        for (size_t i = 1; i < A.size(); ++i) {
            if (A[i] <= A[i - 1]) {
                curMax = curMin = A[i];
            } else {
                long long a = curMax * A[i];
                long long b = curMin * A[i];
                curMax = max({A[i], a, b});
                curMin = min({A[i], a, b});
            }
            ans = max(ans, curMax);
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.twoCitySchedCost({{10, 20}, {30, 200}, {400, 50}, {30, 20}}) == 110);
    assert(sol.maxProductStrictlyIncreasing({-4, -2, -1, 5, 3, 6}) == 18); // [3, 6] = 18
    assert(sol.maxProductStrictlyIncreasing({-3, -2, 5, 1}) == 30);       // [-3, -2, 5] = 30
    assert(sol.maxProductStrictlyIncreasing({-2, 0, -1}) == 0);
    cout << "63_two_city_and_max_product_increasing_subarray passed all tests!\n";
    return 0;
}
