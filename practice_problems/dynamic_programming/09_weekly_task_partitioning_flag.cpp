#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1e9 + 7;

public:
    // Variant A: Minimize number of weeks (O(N))
    int minWeeksPartition(const vector<pair<long long, int>>& tasks, long long H) {
        int n = tasks.size();
        if (n == 0) return 0;
        if (tasks[n - 1].second == 1) return -1;

        vector<long long> P(n + 1, 0);
        for (int i = 0; i < n; i++) {
            if (tasks[i].first > H) return -1;
            P[i + 1] = P[i] + tasks[i].first;
        }

        int weeks = 0;
        int start = 0;
        while (start < n) {
            int j = start;
            int farthestValid = -1;
            while (j < n && P[j + 1] - P[start] <= H) {
                if (tasks[j].second == 0) {
                    farthestValid = j;
                }
                j++;
            }
            if (farthestValid == -1) return -1;
            weeks++;
            start = farthestValid + 1;
        }
        return weeks;
    }

    // Variant B: Count valid partitions modulo 10^9 + 7 (O(N) sliding window prefix DP)
    long long countValidWeeklyPartitions(const vector<pair<long long, int>>& tasks, long long H) {
        int n = tasks.size();
        if (n == 0) return 1;
        if (tasks[n - 1].second == 1) return 0;

        vector<long long> P(n + 1, 0);
        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + tasks[i].first;
        }

        vector<long long> dp(n + 1, 0), prefDp(n + 1, 0);
        dp[0] = 1;
        prefDp[0] = 1;

        int L = 0;
        for (int j = 1; j <= n; j++) {
            while (L < j && P[j] - P[L] > H) {
                L++;
            }
            if (tasks[j - 1].second == 0 && L < j) {
                long long sumUpToPrev = prefDp[j - 1];
                long long sumBeforeL = (L > 0) ? prefDp[L - 1] : 0;
                dp[j] = (sumUpToPrev - sumBeforeL + MOD) % MOD;
            } else {
                dp[j] = 0;
            }
            prefDp[j] = (prefDp[j - 1] + dp[j]) % MOD;
        }
        return dp[n];
    }
};

int main() {
    Solution sol;
    assert(sol.minWeeksPartition({{3, 1}, {4, 0}, {5, 0}}, 8) == 2);
    assert(sol.countValidWeeklyPartitions({{3, 1}, {4, 0}, {5, 0}}, 8) == 1);
    assert(sol.minWeeksPartition({{3, 0}, {2, 1}}, 10) == -1);
    assert(sol.countValidWeeklyPartitions({{3, 0}, {2, 1}}, 10) == 0);
    // Count ways with all flags = 0 and H = 5: [[2,0],[2,0],[2,0]] -> [2,2],[2] or [2],[2,2] or [2],[2],[2] = 3 ways
    assert(sol.countValidWeeklyPartitions({{2, 0}, {2, 0}, {2, 0}}, 5) == 3);
    assert(sol.minWeeksPartition({{2, 0}, {2, 0}, {2, 0}}, 5) == 2);
    cout << "09_weekly_task_partitioning_flag passed all tests!\n";
    return 0;
}
