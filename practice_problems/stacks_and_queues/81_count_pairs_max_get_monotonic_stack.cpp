#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long countMaxGetPairs(const vector<long long>& arr) {
        int n = static_cast<int>(arr.size());
        if (n < 2) return 0;

        __int128 maxVal = -1;
        long long bestCount = 0;

        auto consider = [&](int l, int r) {
            long long mn = min(arr[l], arr[r]);
            __int128 cur = static_cast<__int128>(mn) * mn * (r - l);
            if (cur > maxVal) {
                maxVal = cur;
                bestCount = 1;
            } else if (cur == maxVal) {
                bestCount++;
            }
        };

        vector<int> st;
        st.reserve(n);

        for (int r = 0; r < n; ++r) {
            bool stopByEq = false;
            while (!st.empty() && arr[st.back()] <= arr[r]) {
                int l = st.back();
                st.pop_back();
                consider(l, r);
                if (arr[l] == arr[r]) {
                    stopByEq = true;
                    break;
                }
            }
            if (!stopByEq && !st.empty()) {
                consider(st.back(), r);
            }
            st.push_back(r);
        }

        if (maxVal <= 0) {
            return 1LL * n * (n - 1) / 2;
        }
        return bestCount;
    }
};

static long long bruteMaxGetCount(const vector<long long>& arr) {
    int n = static_cast<int>(arr.size());
    __int128 maxVal = -1;
    long long cnt = 0;
    for (int l = 0; l < n; ++l) {
        long long midMax = -1;
        for (int r = l + 1; r < n; ++r) {
            long long mn = min(arr[l], arr[r]);
            __int128 val = (r > l + 1 && mn <= midMax)
                               ? static_cast<__int128>(0)
                               : static_cast<__int128>(mn) * mn * (r - l);
            if (val > maxVal) {
                maxVal = val;
                cnt = 1;
            } else if (val == maxVal) {
                cnt++;
            }
            if (r > l) midMax = max(midMax, arr[r]);
        }
    }
    return cnt;
}

int main() {
    Solution sol;
    assert(sol.countMaxGetPairs({5, 2, 5}) == 1);
    assert(sol.countMaxGetPairs({0, 0, 0}) == 3);

    vector<vector<long long>> cases = {
        {7, 5, 5, 6},
        {4, 4, 4, 4},
        {1, 10, 3, 10, 2, 10, 1},
        {8, 3, 6, 3, 8, 2, 8}
    };
    for (const auto& c : cases) {
        assert(sol.countMaxGetPairs(c) == bruteMaxGetCount(c));
    }
    cout << "81_count_pairs_max_get_monotonic_stack passed all tests!\n";
    return 0;
}
