#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    struct Entry {
        long long val;
        int idx;
        int op;
    };

public:
    long long minRangeAfterFloorDiv3(const vector<long long>& A, const vector<int>& C) {
        int n = static_cast<int>(A.size());
        if (n <= 1) return 0;

        vector<Entry> entries;
        entries.reserve(n * 21);

        for (int i = 0; i < n; ++i) {
            int maxOps = 20;
            if (i > 0) maxOps = min(maxOps, C[i - 1]);
            if (i + 1 < n) maxOps = min(maxOps, C[i]);

            long long v = A[i];
            for (int op = 0; op <= maxOps; ++op) {
                entries.push_back({v, i, op});
                if (v == 0) break;
                v /= 3;
            }
        }

        sort(entries.begin(), entries.end(), [](const Entry& x, const Entry& y) {
            return x.val < y.val;
        });

        vector<unsigned int> activeMask(n, 0);
        int invalidIndices = n;
        int badEdges = 0;

        auto edgeBad = [&](int e) -> bool {
            if (e < 0 || e >= n - 1) return false;
            if (activeMask[e] == 0 || activeMask[e + 1] == 0) return false;
            int opL = __builtin_ctz(activeMask[e]);
            int opR = __builtin_ctz(activeMask[e + 1]);
            return opL + opR > C[e];
        };

        auto toggleBit = [&](int idx, int op, bool add) {
            if (edgeBad(idx - 1)) badEdges--;
            if (edgeBad(idx)) badEdges--;
            if (activeMask[idx] == 0) invalidIndices--;

            if (add) activeMask[idx] |= (1u << op);
            else activeMask[idx] &= ~(1u << op);

            if (activeMask[idx] == 0) invalidIndices++;
            if (edgeBad(idx - 1)) badEdges++;
            if (edgeBad(idx)) badEdges++;
        };

        long long ans = numeric_limits<long long>::max();
        int m = static_cast<int>(entries.size());
        int l = 0;

        for (int r = 0; r < m; ++r) {
            toggleBit(entries[r].idx, entries[r].op, true);
            while (r + 1 < m && entries[r + 1].val == entries[r].val) {
                r++;
                toggleBit(entries[r].idx, entries[r].op, true);
            }

            while (l <= r && invalidIndices == 0 && badEdges == 0) {
                ans = min(ans, entries[r].val - entries[l].val);
                long long curL = entries[l].val;
                while (l <= r && entries[l].val == curL) {
                    toggleBit(entries[l].idx, entries[l].op, false);
                    l++;
                }
            }
        }

        return ans;
    }
};

static long long bruteDiv3(const vector<long long>& A, const vector<int>& C) {
    int n = static_cast<int>(A.size());
    long long best = numeric_limits<long long>::max();
    vector<long long> cur = A;
    vector<int> ops(n, 0);

    auto dfs = [&](auto&& self, int idx) -> void {
        if (idx == n) {
            long long mn = *min_element(cur.begin(), cur.end());
            long long mx = *max_element(cur.begin(), cur.end());
            best = min(best, mx - mn);
            return;
        }
        int limit = 20;
        if (idx > 0) limit = min(limit, C[idx - 1] - ops[idx - 1]);
        if (idx + 1 < n) limit = min(limit, C[idx]);

        long long orig = cur[idx];
        long long v = orig;
        for (int op = 0; op <= limit; ++op) {
            ops[idx] = op;
            cur[idx] = v;
            self(self, idx + 1);
            if (v == 0) break;
            v /= 3;
        }
        cur[idx] = orig;
        ops[idx] = 0;
    };
    dfs(dfs, 0);
    return best;
}

int main() {
    Solution sol;
    assert(sol.minRangeAfterFloorDiv3({9, 3, 27}, {1, 2}) == 0);
    assert(sol.minRangeAfterFloorDiv3({9, 81}, {1}) == 18);
    assert(sol.minRangeAfterFloorDiv3({10, 81, 27, 4}, {1, 2, 1}) == bruteDiv3({10, 81, 27, 4}, {1, 2, 1}));
    assert(sol.minRangeAfterFloorDiv3({100, 12, 35, 90}, {2, 2, 1}) == bruteDiv3({100, 12, 35, 90}, {2, 2, 1}));
    cout << "49_array_floor_div3_adjacent_capacities passed all tests!\n";
    return 0;
}
