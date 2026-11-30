#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

    struct Fenwick {
        int n;
        vector<int> bit;
        int total = 0;
        explicit Fenwick(int size) : n(size), bit(size + 1, 0) {}

        void add(int idx, int delta) {
            total += delta;
            for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
        }

        int prefixSum(int idx) const {
            int s = 0;
            for (; idx > 0; idx -= idx & -idx) s += bit[idx];
            return s;
        }

        int countLess(int val) const { return prefixSum(val - 1); }
        int countGreater(int val) const { return total - prefixSum(val); }
    };

public:
    long long minInversionsAfterDeletion(const vector<int>& p, int K) {
        int n = static_cast<int>(p.size());
        if (K >= n) return 0;

        Fenwick leftBit(n), rightBit(n);
        long long inv = 0;

        for (int i = n - 1; i >= K; --i) {
            inv += rightBit.countLess(p[i]);
            rightBit.add(p[i], 1);
        }

        long long best = inv;
        for (int l = 0; l + K < n; ++l) {
            int addVal = p[l];
            inv += leftBit.countGreater(addVal) + rightBit.countLess(addVal);
            leftBit.add(addVal, 1);

            int remVal = p[l + K];
            rightBit.add(remVal, -1);
            inv -= leftBit.countGreater(remVal) + rightBit.countLess(remVal);

            best = min(best, inv);
        }

        return best % MOD;
    }
};

static long long bruteMinInv(const vector<int>& p, int K) {
    int n = static_cast<int>(p.size());
    if (K >= n) return 0;
    long long best = 1LL * n * n;
    for (int l = 0; l + K <= n; ++l) {
        vector<int> rem;
        for (int i = 0; i < l; ++i) rem.push_back(p[i]);
        for (int i = l + K; i < n; ++i) rem.push_back(p[i]);
        long long inv = 0;
        for (size_t i = 0; i < rem.size(); ++i) {
            for (size_t j = i + 1; j < rem.size(); ++j) {
                if (rem[i] > rem[j]) inv++;
            }
        }
        best = min(best, inv);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.minInversionsAfterDeletion({4, 3, 2, 1}, 2) == 1);
    assert(sol.minInversionsAfterDeletion({1, 5, 4, 3, 2}, 3) == 0);

    vector<int> perm = {5, 1, 6, 3, 7, 2, 4};
    for (int k = 1; k <= 7; ++k) {
        assert(sol.minInversionsAfterDeletion(perm, k) == bruteMinInv(perm, k));
    }
    cout << "82_min_inversions_delete_subarray_k passed all tests!\n";
    return 0;
}
