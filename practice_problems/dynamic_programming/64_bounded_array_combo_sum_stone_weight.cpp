#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static long long sideSum(long long peak, long long len) {
        if (len <= peak - 1) {
            // Sum of (peak-1), (peak-2), ..., (peak-len)
            long long first = peak - len;
            long long last = peak - 1;
            return (first + last) * len / 2;
        }
        long long desc = (peak - 1) * peak / 2;
        long long ones = len - (peak - 1);
        return desc + ones;
    }

public:
    long long maxValueBoundedArray(long long n, long long index, long long maxSum) {
        long long lo = 1, hi = maxSum, ans = 1;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            long long total = mid + sideSum(mid, index) + sideSum(mid, n - 1 - index);
            if (total <= maxSum) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return ans;
    }

    long long combinationSum4(const vector<int>& nums, int target) {
        vector<unsigned long long> dp(target + 1, 0);
        dp[0] = 1;
        for (int s = 1; s <= target; ++s) {
            for (int x : nums) {
                if (x <= s) dp[s] += dp[s - x];
            }
        }
        return static_cast<long long>(dp[target]);
    }

    int lastStoneWeightII(const vector<int>& stones) {
        int total = accumulate(stones.begin(), stones.end(), 0);
        int half = total / 2;
        vector<char> can(half + 1, 0);
        can[0] = 1;
        for (int w : stones) {
            for (int s = half; s >= w; --s) {
                if (can[s - w]) can[s] = 1;
            }
        }
        for (int s = half; s >= 0; --s) {
            if (can[s]) return total - 2 * s;
        }
        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.maxValueBoundedArray(4, 2, 6) == 2);
    assert(sol.maxValueBoundedArray(6, 1, 10) == 3);
    assert(sol.combinationSum4({1, 2, 3}, 4) == 7);
    assert(sol.lastStoneWeightII({2, 7, 4, 1, 8, 1}) == 1);
    cout << "64_bounded_array_combo_sum_stone_weight passed all tests!\n";
    return 0;
}
