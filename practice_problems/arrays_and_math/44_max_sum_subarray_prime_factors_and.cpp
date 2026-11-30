#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static vector<int> buildOmega(int maxVal) {
        vector<int> spf(maxVal + 1, 0), omega(maxVal + 1, 0);
        for (int i = 2; i <= maxVal; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= maxVal; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
            omega[i] = omega[i / spf[i]] + 1;
        }
        return omega;
    }

public:
    long long maxSubarrayPrimeAnd(const vector<int>& A, int M, int X) {
        int n = static_cast<int>(A.size());
        if (n == 0) return -1;

        int maxVal = *max_element(A.begin(), A.end());
        vector<int> omega = buildOmega(max(2, maxVal));

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + A[i];

        // Maintain three independent left pointers for fixed right endpoint r:
        // 1) lMin: smallest l <= r+1 with pf(l..r) <= M
        // 2) lMax: largest l <= r+1 with pf(l..r) >= M  -> valid pf == M is [lMin .. lMax - 1]
        // 3) lAnd: largest l <= r such that AND(l..r) <= X -> valid AND <= X is [0 .. lAnd]
        int lMin = 0, pfMin = 0;
        int lMax = 0, pfMax = 0;

        array<int, 30> zeroCnt{};
        int lAnd = -1; // window [lAnd + 1 .. r] currently tracked, or track [l..r] cleanly below

        // Helper: track window [0 .. r] vs incremental AND with a 30-bit window
        // Specifically track zeroCnt over [lAnd .. r] where we expand/shrink lAnd directly:
        // Wait: as r increases, AND([0..r]) shrinks, so valid l prefix [0..lAnd(r)] can only expand RIGHT.
        // Maintain zeroCnt for [lAnd .. r], initialized cleanly before loop.
        zeroCnt.fill(0);
        auto addBitVal = [&](int v, int delta) {
            for (int b = 0; b < 30; ++b) {
                if (((v >> b) & 1) == 0) zeroCnt[b] += delta;
            }
        };
        auto evalAnd = [&]() -> int {
            int res = 0;
            for (int b = 0; b < 30; ++b) {
                if (zeroCnt[b] == 0) res |= (1 << b);
            }
            return res;
        };

        long long best = -1;
        lAnd = 0;

        for (int r = 0; r < n; ++r) {
            int pfR = omega[A[r]];
            pfMin += pfR;
            while (lMin <= r && pfMin > M) {
                pfMin -= omega[A[lMin++]];
            }

            pfMax += pfR;
            while (lMax < r && pfMax - omega[A[lMax]] >= M) {
                pfMax -= omega[A[lMax++]];
            }

            // Include A[r] into AND window [lAnd .. r], or advance lAnd while next window still satisfies AND <= X
            addBitVal(A[r], +1);
            // If even [0..r] > X? That means [0..r] is invalid. Actually lAnd only moves right when lAnd <= r AND current > X is impossible,
            // wait: if [lAnd..r] already has AND <= X, can lAnd advance right?
            while (lAnd < r) {
                addBitVal(A[lAnd], -1);
                if (evalAnd() <= X) {
                    lAnd++;
                } else {
                    addBitVal(A[lAnd], +1);
                    break;
                }
            }
            // Note: [lAnd..r] has AND <= X iff evalAnd() <= X (if false, no l <= r satisfies AND <= X)
            int upperAnd = (evalAnd() <= X) ? lAnd : -1;
            int upperPf = (pfMax >= M) ? lMax : -1;

            int upper = min(upperAnd, upperPf);
            if (lMin <= r && pfMin == M && lMin <= upper) {
                best = max(best, pref[r + 1] - pref[lMin]);
            }
        }

        return best;
    }
};

static long long brutePrimeAnd(const vector<int>& A, int M, int X) {
    auto countPf = [](int v) {
        int c = 0;
        for (int p = 2; p * p <= v; ++p) {
            while (v % p == 0) {
                c++;
                v /= p;
            }
        }
        if (v > 1) c++;
        return c;
    };
    int n = static_cast<int>(A.size());
    long long best = -1;
    for (int l = 0; l < n; ++l) {
        int pf = 0;
        int curAnd = A[l];
        long long sum = 0;
        for (int r = l; r < n; ++r) {
            pf += countPf(A[r]);
            curAnd &= A[r];
            sum += A[r];
            if (pf == M && curAnd <= X) {
                best = max(best, sum);
            }
        }
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.maxSubarrayPrimeAnd({6, 3, 2, 5}, 3, 2) == 10);
    assert(sol.maxSubarrayPrimeAnd({7, 7}, 2, 6) == -1);

    vector<vector<int>> tests = {
        {1, 6, 1, 5, 1, 2, 3},
        {4, 8, 2, 1, 1, 6, 9, 10},
        {12, 7, 3, 5, 6},
        {1, 1, 1, 1}
    };
    for (const auto& t : tests) {
        for (int m = 0; m <= 5; ++m) {
            for (int x : {0, 1, 2, 3, 6, 15}) {
                assert(sol.maxSubarrayPrimeAnd(t, m, x) == brutePrimeAnd(t, m, x));
            }
        }
    }
    cout << "44_max_sum_subarray_prime_factors_and passed all tests!\n";
    return 0;
}
