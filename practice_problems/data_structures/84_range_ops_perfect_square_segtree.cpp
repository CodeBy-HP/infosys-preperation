#include <iostream>
#include <vector>
#include <array>
#include <cmath>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

    struct SegTree {
        struct Node {
            long long sum = 0;
            long long sqSum = 0;
            int sqCnt = 0;
            bool hasAssign = false;
            long long assignVal = 0;
            long long addVal = 0;
        };

        int n;
        vector<Node> tree;

        explicit SegTree(int size) : n(size), tree(4 * size + 5) {
            build(1, 1, n);
        }

        void build(int node, int l, int r) {
            if (l == r) {
                int rt = static_cast<int>(sqrt(l));
                while (1LL * rt * rt < l) rt++;
                while (1LL * rt * rt > l) rt--;
                tree[node].sqCnt = (1LL * rt * rt == l) ? 1 : 0;
                return;
            }
            int mid = l + (r - l) / 2;
            build(2 * node, l, mid);
            build(2 * node + 1, mid + 1, r);
            tree[node].sqCnt = tree[2 * node].sqCnt + tree[2 * node + 1].sqCnt;
        }

        void applyAssign(int node, int len, long long val) {
            val %= MOD;
            tree[node].hasAssign = true;
            tree[node].assignVal = val;
            tree[node].addVal = 0;
            tree[node].sum = (val * len) % MOD;
            tree[node].sqSum = (val * tree[node].sqCnt) % MOD;
        }

        void applyAdd(int node, int len, long long val) {
            val %= MOD;
            tree[node].addVal = (tree[node].addVal + val) % MOD;
            tree[node].sum = (tree[node].sum + val * len) % MOD;
            tree[node].sqSum = (tree[node].sqSum + val * tree[node].sqCnt) % MOD;
        }

        void push(int node, int l, int r) {
            int mid = l + (r - l) / 2;
            int lenL = mid - l + 1, lenR = r - mid;
            if (tree[node].hasAssign) {
                applyAssign(2 * node, lenL, tree[node].assignVal);
                applyAssign(2 * node + 1, lenR, tree[node].assignVal);
                tree[node].hasAssign = false;
            }
            if (tree[node].addVal != 0) {
                applyAdd(2 * node, lenL, tree[node].addVal);
                applyAdd(2 * node + 1, lenR, tree[node].addVal);
                tree[node].addVal = 0;
            }
        }

        void rangeAdd(int node, int l, int r, int ql, int qr, long long v) {
            if (ql <= l && r <= qr) {
                applyAdd(node, r - l + 1, v);
                return;
            }
            push(node, l, r);
            int mid = l + (r - l) / 2;
            if (ql <= mid) rangeAdd(2 * node, l, mid, ql, qr, v);
            if (qr > mid) rangeAdd(2 * node + 1, mid + 1, r, ql, qr, v);
            tree[node].sum = (tree[2 * node].sum + tree[2 * node + 1].sum) % MOD;
            tree[node].sqSum = (tree[2 * node].sqSum + tree[2 * node + 1].sqSum) % MOD;
        }

        void rangeAssign(int node, int l, int r, int ql, int qr, long long p) {
            if (ql <= l && r <= qr) {
                applyAssign(node, r - l + 1, p);
                return;
            }
            push(node, l, r);
            int mid = l + (r - l) / 2;
            if (ql <= mid) rangeAssign(2 * node, l, mid, ql, qr, p);
            if (qr > mid) rangeAssign(2 * node + 1, mid + 1, r, ql, qr, p);
            tree[node].sum = (tree[2 * node].sum + tree[2 * node + 1].sum) % MOD;
            tree[node].sqSum = (tree[2 * node].sqSum + tree[2 * node + 1].sqSum) % MOD;
        }

        long long rangeSum(int node, int l, int r, int ql, int qr) {
            if (ql <= l && r <= qr) return tree[node].sum;
            push(node, l, r);
            int mid = l + (r - l) / 2;
            long long res = 0;
            if (ql <= mid) res = (res + rangeSum(2 * node, l, mid, ql, qr)) % MOD;
            if (qr > mid) res = (res + rangeSum(2 * node + 1, mid + 1, r, ql, qr)) % MOD;
            return res;
        }
    };

public:
    long long processQueries(int N, int K, const vector<array<long long, 4>>& queries) {
        SegTree seg(N);
        long long total = 0;

        for (size_t qi = 0; qi < queries.size(); ++qi) {
            long long type = queries[qi][0];
            int l = static_cast<int>(queries[qi][1]);
            int r = static_cast<int>(queries[qi][2]);
            long long val = queries[qi][3];

            if (type == 1) {
                seg.rangeAdd(1, 1, N, l, r, val);
            } else if (type == 2) {
                seg.rangeAssign(1, 1, N, l, r, val);
            } else if (type == 3) {
                total = (total + seg.rangeSum(1, 1, N, l, r)) % MOD;
            }

            if ((static_cast<int>(qi) + 1) % K == 0) {
                total = (total + seg.tree[1].sqSum) % MOD;
            }
        }

        return total;
    }
};

int main() {
    Solution sol;
    vector<array<long long, 4>> q = {
        {1, 1, 4, 3},
        {3, 1, 2, 0},
        {2, 4, 5, 10},
        {3, 1, 5, 0}
    };
    assert(sol.processQueries(5, 2, q) == 54);
    cout << "84_range_ops_perfect_square_segtree passed all tests!\n";
    return 0;
}
