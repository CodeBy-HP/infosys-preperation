#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

    struct Fenwick {
        int n;
        vector<long long> bit;
        explicit Fenwick(int size) : n(size), bit(size + 1, 0) {}

        void add(int idx, long long delta) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
        }

        long long prefix(int idx) const {
            long long s = 0;
            for (; idx > 0; idx -= idx & -idx) s += bit[idx];
            return s;
        }

        long long rangeSum(int l, int r) const {
            if (l > r) return 0;
            return prefix(r) - prefix(l - 1);
        }
    };

public:
    long long minCyclicExtractionCost(const vector<int>& deck) {
        int n = static_cast<int>(deck.size());
        vector<int> pos(n + 1);
        Fenwick bit(n);
        long long totalActive = 0;

        for (int i = 1; i <= n; ++i) {
            pos[deck[i - 1]] = i;
            bit.add(i, deck[i - 1]);
            totalActive += deck[i - 1];
        }

        long long cost = 0;
        int cur = 1;
        for (int x = 1; x <= n; ++x) {
            int target = pos[x];
            long long cw = (cur <= target)
                               ? bit.rangeSum(cur, target - 1)
                               : bit.rangeSum(cur, n) + bit.rangeSum(1, target - 1);
            long long ccw = totalActive - cw;
            cost += min(cw, ccw);

            bit.add(target, -x);
            totalActive -= x;
            cur = target;
        }

        return cost % MOD;
    }
};

int main() {
    Solution sol;
    assert(sol.minCyclicExtractionCost({3, 5, 1, 4, 2}) == 15);
    assert(sol.minCyclicExtractionCost({1, 2, 3, 4}) == 0);
    assert(sol.minCyclicExtractionCost({4, 3, 2, 1}) == 6); // 1+2+3 = 6 back-to-front rotations
    cout << "92_cyclic_card_extraction_bit passed all tests!\n";
    return 0;
}
