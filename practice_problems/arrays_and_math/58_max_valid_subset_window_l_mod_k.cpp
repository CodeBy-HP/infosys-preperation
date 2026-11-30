#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int maxValidPointSubset(const vector<long long>& pts, long long L, long long K) {
        unordered_map<long long, vector<long long>> buckets;
        for (long long p : pts) {
            long long rem = ((p % K) + K) % K;
            buckets[rem].push_back(p);
        }

        int best = 0;
        for (auto& [rem, group] : buckets) {
            sort(group.begin(), group.end());
            int l = 0;
            for (int r = 0; r < static_cast<int>(group.size()); ++r) {
                while (group[r] - group[l] > L) {
                    l++;
                }
                best = max(best, r - l + 1);
            }
        }
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.maxValidPointSubset({1, 2, 4, 7, 10, 13}, 6, 3) == 3);
    assert(sol.maxValidPointSubset({-5, -1, 3, 7, 11}, 8, 4) == 3);
    assert(sol.maxValidPointSubset({10, 10, 10}, 0, 5) == 3);
    cout << "58_max_valid_subset_window_l_mod_k passed all tests!\n";
    return 0;
}
