#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    struct MaxSegTree {
        int n;
        vector<long long> tree;
        explicit MaxSegTree(int size) : n(size), tree(4 * size, 0) {}

        void update(int node, int l, int r, int pos, long long val) {
            if (l == r) {
                tree[node] = max(tree[node], val);
                return;
            }
            int mid = l + (r - l) / 2;
            if (pos <= mid) update(2 * node, l, mid, pos, val);
            else update(2 * node + 1, mid + 1, r, pos, val);
            tree[node] = max(tree[2 * node], tree[2 * node + 1]);
        }

        long long query(int node, int l, int r, int ql, int qr) const {
            if (ql > qr || r < ql || l > qr) return 0;
            if (ql <= l && r <= qr) return tree[node];
            int mid = l + (r - l) / 2;
            return max(query(2 * node, l, mid, ql, qr),
                       query(2 * node + 1, mid + 1, r, ql, qr));
        }
    };

public:
    long long maxProfitMinDiff(const vector<long long>& profit, long long D) {
        int n = static_cast<int>(profit.size());
        if (n == 0) return 0;

        vector<long long> vals = profit;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = static_cast<int>(vals.size());

        MaxSegTree seg(m);
        vector<long long> dp(n, 0);
        long long bestAns = 0;

        for (int i = 0; i < n; ++i) {
            if (i >= 2) {
                int rPrev = static_cast<int>(lower_bound(vals.begin(), vals.end(), profit[i - 2]) - vals.begin());
                seg.update(1, 0, m - 1, rPrev, dp[i - 2]);
            }

            long long bestPrev = 0;
            int hiRank = static_cast<int>(upper_bound(vals.begin(), vals.end(), profit[i] - D) - vals.begin()) - 1;
            if (hiRank >= 0) {
                bestPrev = max(bestPrev, seg.query(1, 0, m - 1, 0, hiRank));
            }
            int loRank = static_cast<int>(lower_bound(vals.begin(), vals.end(), profit[i] + D) - vals.begin());
            if (loRank < m) {
                bestPrev = max(bestPrev, seg.query(1, 0, m - 1, loRank, m - 1));
            }

            dp[i] = bestPrev + profit[i];
            bestAns = max(bestAns, dp[i]);
        }

        return bestAns;
    }
};

static long long bruteMinDiffRob(const vector<long long>& profit, long long D) {
    int n = static_cast<int>(profit.size());
    vector<long long> dp(n, 0);
    long long best = 0;
    for (int i = 0; i < n; ++i) {
        dp[i] = profit[i];
        for (int j = 0; j <= i - 2; ++j) {
            if (llabs(profit[i] - profit[j]) >= D) {
                dp[i] = max(dp[i], dp[j] + profit[i]);
            }
        }
        best = max(best, dp[i]);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxProfitMinDiff({5, 10, 6, 12}, 5) == 17);
    assert(sol.maxProfitMinDiff({10, 1, 10, 100}, 20) == 110);

    vector<long long> p = {8, 3, 15, 2, 12, 9, 20, 4, 17};
    for (long long d : {0LL, 3LL, 6LL, 10LL, 25LL}) {
        assert(sol.maxProfitMinDiff(p, d) == bruteMinDiffRob(p, d));
    }
    cout << "75_house_robber_min_diff_segtree passed all tests!\n";
    return 0;
}
