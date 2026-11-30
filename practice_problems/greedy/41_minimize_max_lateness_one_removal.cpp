#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    struct Task {
        long long p, d;
    };

public:
    long long minMaxLatenessWithOneRemoval(const vector<long long>& p, const vector<long long>& d) {
        int n = static_cast<int>(p.size());
        if (n <= 1) return 0;

        vector<Task> tasks(n);
        for (int i = 0; i < n; ++i) tasks[i] = {p[i], d[i]};
        sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
            if (a.d != b.d) return a.d < b.d;
            return a.p < b.p;
        });

        vector<long long> L(n);
        long long C = 0;
        for (int i = 0; i < n; ++i) {
            C += tasks[i].p;
            L[i] = max(0LL, C - tasks[i].d);
        }

        vector<long long> pref(n), suff(n);
        pref[0] = L[0];
        for (int i = 1; i < n; ++i) pref[i] = max(pref[i - 1], L[i]);

        suff[n - 1] = L[n - 1];
        for (int i = n - 2; i >= 0; --i) suff[i] = max(suff[i + 1], L[i]);

        long long best = suff[0]; // option: delete nothing
        for (int k = 0; k < n; ++k) {
            long long leftMax = (k > 0) ? pref[k - 1] : 0LL;
            long long rightMax = (k + 1 < n) ? max(0LL, suff[k + 1] - tasks[k].p) : 0LL;
            best = min(best, max(leftMax, rightMax));
        }
        return best;
    }
};

static long long bruteMinMaxLateness(const vector<long long>& p, const vector<long long>& d) {
    int n = static_cast<int>(p.size());
    if (n <= 1) return 0;
    vector<pair<long long, long long>> tasks(n);
    for (int i = 0; i < n; ++i) tasks[i] = {d[i], p[i]};
    sort(tasks.begin(), tasks.end());

    long long best = numeric_limits<long long>::max();
    for (int skip = 0; skip < n; ++skip) {
        long long c = 0, mx = 0;
        for (int i = 0; i < n; ++i) {
            if (i == skip) continue;
            c += tasks[i].second;
            mx = max(mx, c - tasks[i].first);
        }
        best = min(best, mx);
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.minMaxLatenessWithOneRemoval({3, 4, 2}, {4, 5, 7}) == 0);
    assert(sol.minMaxLatenessWithOneRemoval({5, 5, 5}, {5, 6, 7}) == 3);
    assert(sol.minMaxLatenessWithOneRemoval({10, 2, 3, 4}, {5, 4, 8, 9}) == bruteMinMaxLateness({10, 2, 3, 4}, {5, 4, 8, 9}));
    cout << "41_minimize_max_lateness_one_removal passed all tests!\n";
    return 0;
}
