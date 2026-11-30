#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    struct Unit {
        long long a, b;
    };

public:
    long long minMakespanOneErasure(const vector<long long>& a, const vector<long long>& b) {
        int n = static_cast<int>(a.size());
        if (n == 0) return 0;

        vector<Unit> g1, g2;
        for (int i = 0; i < n; ++i) {
            if (a[i] <= b[i]) g1.push_back({a[i], b[i]});
            else g2.push_back({a[i], b[i]});
        }

        sort(g1.begin(), g1.end(), [](const Unit& x, const Unit& y) {
            return x.a < y.a;
        });
        sort(g2.begin(), g2.end(), [](const Unit& x, const Unit& y) {
            return x.b > y.b;
        });

        vector<Unit> seq;
        seq.reserve(n);
        seq.insert(seq.end(), g1.begin(), g1.end());
        seq.insert(seq.end(), g2.begin(), g2.end());

        vector<long long> prefA(n), suffB(n), val(n);
        for (int i = 0; i < n; ++i) {
            prefA[i] = seq[i].a + (i > 0 ? prefA[i - 1] : 0LL);
        }
        for (int i = n - 1; i >= 0; --i) {
            suffB[i] = seq[i].b + (i + 1 < n ? suffB[i + 1] : 0LL);
        }
        for (int i = 0; i < n; ++i) {
            val[i] = prefA[i] + suffB[i];
        }

        vector<long long> prefMax(n), suffMax(n);
        prefMax[0] = val[0];
        for (int i = 1; i < n; ++i) prefMax[i] = max(prefMax[i - 1], val[i]);
        suffMax[n - 1] = val[n - 1];
        for (int i = n - 2; i >= 0; --i) suffMax[i] = max(suffMax[i + 1], val[i]);

        long long totalA = prefA[n - 1];
        long long best = numeric_limits<long long>::max();
        for (int p = 0; p < n; ++p) {
            long long m = totalA;
            if (p > 0) m = max(m, prefMax[p - 1] - seq[p].b);
            if (p + 1 < n) m = max(m, suffMax[p + 1] - seq[p].a);
            best = min(best, m);
        }
        return best;
    }
};

static long long bruteMakespanOneErasure(const vector<long long>& a, const vector<long long>& b) {
    int n = static_cast<int>(a.size());
    long long best = numeric_limits<long long>::max();
    for (int k = 0; k < n; ++k) {
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        do {
            long long t1 = 0, t2 = 0;
            for (int idx : perm) {
                t1 += a[idx];
                long long bi = (idx == k ? 0LL : b[idx]);
                t2 = max(t1, t2) + bi;
            }
            best = min(best, t2);
        } while (next_permutation(perm.begin(), perm.end()));
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.minMakespanOneErasure({5, 2, 4}, {1, 6, 3}) == 11);
    assert(sol.minMakespanOneErasure({3, 8, 5}, {7, 2, 6}) == 16);

    vector<pair<vector<long long>, vector<long long>>> tests = {
        {{4, 2, 7, 1, 5}, {3, 8, 2, 6, 4}},
        {{10, 1, 1}, {1, 10, 10}},
        {{2, 2, 2}, {2, 2, 2}},
        {{7}, {100}}
    };
    for (const auto& [a, b] : tests) {
        assert(sol.minMakespanOneErasure(a, b) == bruteMakespanOneErasure(a, b));
    }
    cout << "30_two_station_johnsons_rule_one_erasure passed all tests!\n";
    return 0;
}
