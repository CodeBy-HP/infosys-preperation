#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    // Part A: Maximum non-overlapping meetings with required setup gap between meetings
    int maxMeetingsWithGap(vector<pair<long long, long long>> meetings, long long gap) {
        sort(meetings.begin(), meetings.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        });

        int count = 0;
        long long readyAt = numeric_limits<long long>::min() / 2;
        for (const auto& [s, e] : meetings) {
            if (s >= readyAt) {
                count++;
                readyAt = e + gap;
            }
        }
        return count;
    }

    // Part B: Minimum makespan across two parallel machines
    int minTwoMachineMakespan(const vector<int>& tasks) {
        int total = accumulate(tasks.begin(), tasks.end(), 0);
        int half = total / 2;

        vector<char> can(half + 1, 0);
        can[0] = 1;
        for (int t : tasks) {
            for (int s = half; s >= t; --s) {
                if (can[s - t]) can[s] = 1;
            }
        }

        for (int s = half; s >= 0; --s) {
            if (can[s]) return total - s;
        }
        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.maxMeetingsWithGap({{1, 3}, {3, 5}, {4, 7}, {6, 8}, {8, 10}}, 1) == 3);
    assert(sol.maxMeetingsWithGap({{1, 3}, {3, 5}, {4, 7}, {6, 8}, {8, 10}}, 0) == 4);

    assert(sol.minTwoMachineMakespan({2, 3, 5, 7}) == 9);
    assert(sol.minTwoMachineMakespan({1, 5, 11, 5}) == 11);
    cout << "19_modified_n_meetings_two_machine_scheduling passed all tests!\n";
    return 0;
}
