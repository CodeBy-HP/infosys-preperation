#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long countOptimalPermutationSwaps(const vector<int>& P) {
        int n = static_cast<int>(P.size());
        vector<bool> vis(n, false);
        vector<long long> cycs;

        for (int i = 0; i < n; ++i) {
            if (vis[i]) continue;
            long long len = 0;
            int cur = i;
            while (!vis[cur]) {
                vis[cur] = true;
                cur = P[cur];
                len++;
            }
            cycs.push_back(len);
        }

        sort(cycs.rbegin(), cycs.rend());
        if (cycs.size() == 1) {
            return (n == 2) ? 1LL : static_cast<long long>(n);
        }

        long long L1 = cycs[0], L2 = cycs[1];
        if (L1 > L2) {
            long long cnt2 = count(cycs.begin(), cycs.end(), L2);
            return L1 * cnt2 * L2;
        }
        long long cnt1 = count(cycs.begin(), cycs.end(), L1);
        return (cnt1 * (cnt1 - 1) / 2) * L1 * L1;
    }
};

static long long bruteOptimalSwaps(vector<int> P) {
    int n = static_cast<int>(P.size());
    int bestLen = -1;
    long long bestCnt = 0;

    auto maxCycle = [&](const vector<int>& arr) {
        vector<bool> vis(n, false);
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            if (vis[i]) continue;
            int len = 0, cur = i;
            while (!vis[cur]) {
                vis[cur] = true;
                cur = arr[cur];
                len++;
            }
            mx = max(mx, len);
        }
        return mx;
    };

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            swap(P[i], P[j]);
            int cur = maxCycle(P);
            if (cur > bestLen) {
                bestLen = cur;
                bestCnt = 1;
            } else if (cur == bestLen) {
                bestCnt++;
            }
            swap(P[i], P[j]);
        }
    }
    return bestCnt;
}

int main() {
    Solution sol;
    assert(sol.countOptimalPermutationSwaps({1, 0, 3, 2, 4}) == 4);
    assert(sol.countOptimalPermutationSwaps({1, 2, 0}) == 3);

    vector<vector<int>> cases = {
        {1, 0},
        {1, 2, 3, 0},
        {1, 0, 3, 4, 2, 5, 6},
        {0, 1, 2, 3, 4},
        {1, 2, 0, 4, 5, 3, 7, 8, 6}
    };
    for (const auto& p : cases) {
        assert(sol.countOptimalPermutationSwaps(p) == bruteOptimalSwaps(p));
    }
    cout << "89_permutation_swaps_longest_simple_path passed all tests!\n";
    return 0;
}
