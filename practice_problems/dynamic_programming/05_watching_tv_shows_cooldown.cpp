#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Variant A: Bounded by at most K shows, gap D
    long long maxEnjoymentBoundedK(const vector<int>& arr, int D, int K) {
        int n = arr.size();
        if (n == 0 || K <= 0) return 0;

        vector<long long> prevDp(n, 0);
        long long globalMax = 0;

        for (int k = 1; k <= K; k++) {
            vector<long long> currDp(n, 0);
            for (int i = 0; i < n; i++) {
                long long skip = (i > 0) ? currDp[i - 1] : 0;
                long long prevValid = (i - D - 1 >= 0) ? prevDp[i - D - 1] : 0;
                long long take = arr[i] + prevValid;
                currDp[i] = max(skip, take);
            }
            globalMax = max(globalMax, currDp[n - 1]);
            prevDp.swap(currDp);
        }
        return globalMax;
    }

    // Variant B: Unlimited shows, gap D -> Strict O(N) time
    long long maxEnjoymentUnlimited(const vector<int>& arr, int D) {
        int n = arr.size();
        if (n == 0) return 0;

        vector<long long> dp(n, 0);
        for (int i = 0; i < n; i++) {
            long long skip = (i > 0) ? dp[i - 1] : 0;
            long long prevValid = (i - D - 1 >= 0) ? dp[i - D - 1] : 0;
            dp[i] = max(skip, arr[i] + prevValid);
        }
        return dp[n - 1];
    }
};

int main() {
    Solution sol;
    assert(sol.maxEnjoymentBoundedK({10, 20, 30, 40, 50}, 2, 2) == 70);
    assert(sol.maxEnjoymentUnlimited({5, 1, 1, 5}, 2) == 10);
    assert(sol.maxEnjoymentUnlimited({-5, -2, -10}, 1) == 0);
    cout << "05_watching_tv_shows_cooldown passed all tests!\n";
    return 0;
}
