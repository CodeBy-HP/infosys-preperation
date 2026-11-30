#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

    struct Fenwick {
        int n;
        vector<long long> bit;
        explicit Fenwick(int size) : n(size), bit(size + 2, 0) {}

        void add(int idx, long long delta) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
        }

        void rangeAdd(int l, int r, long long delta) {
            add(l, delta);
            add(r + 1, -delta);
        }

        long long pointQuery(int idx) const {
            long long s = 0;
            for (; idx > 0; idx -= idx & -idx) s += bit[idx];
            return s;
        }
    };

public:
    long long totalHeightAfterOperations(const vector<long long>& A,
                                         const vector<long long>& B,
                                         const vector<array<long long, 4>>& queries) {
        int n = static_cast<int>(A.size());
        Fenwick bit(n);
        vector<__int128> baseOffset(n + 1, 0);
        for (int i = 1; i <= n; ++i) baseOffset[i] = A[i - 1];

        for (const auto& q : queries) {
            long long T = q[0];
            int L = static_cast<int>(q[1]);
            int R = static_cast<int>(q[2]);
            long long K = q[3];

            if (T == 1) {
                bit.rangeAdd(L, R, K);
            } else {
                int j = R - L + 1;
                long long fert = bit.pointQuery(j);
                __int128 h = baseOffset[j] + static_cast<__int128>(B[j - 1]) * fert;
                if (h > K) {
                    baseOffset[j] = static_cast<__int128>(K) - static_cast<__int128>(B[j - 1]) * fert;
                }
            }
        }

        long long totalMod = 0;
        for (int j = 1; j <= n; ++j) {
            long long fert = bit.pointQuery(j);
            __int128 h = baseOffset[j] + static_cast<__int128>(B[j - 1]) * fert;
            long long hMod = static_cast<long long>((h % MOD + MOD) % MOD);
            totalMod = (totalMod + hMod) % MOD;
        }
        return totalMod;
    }
};

int main() {
    Solution sol;
    assert(sol.totalHeightAfterOperations({2, 3, 4}, {1, 2, 3}, {{1, 1, 3, 2}, {2, 1, 2, 5}}) == 19);
    // Further fertilization after trimming must still use B[j] properly!
    // After trim: [4, 5, 10]. Apply +1 fertilizer to [1..3]: [5, 7, 13] -> sum = 25!
    assert(sol.totalHeightAfterOperations({2, 3, 4}, {1, 2, 3}, {{1, 1, 3, 2}, {2, 1, 2, 5}, {1, 1, 3, 1}}) == 25);
    cout << "94_tractor_fertilizer_bit passed all tests!\n";
    return 0;
}
