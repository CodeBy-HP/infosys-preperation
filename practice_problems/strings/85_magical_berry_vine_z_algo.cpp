#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static vector<int> computeZ(const string& s) {
        int n = static_cast<int>(s.size());
        vector<int> z(n, 0);
        int l = 0, r = 0;
        for (int i = 1; i < n; ++i) {
            if (i <= r) z[i] = min(r - i + 1, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }
        return z;
    }

public:
    int countMagicalPrefixes(int K, const string& S) {
        int n = static_cast<int>(S.size());
        if (K == 1) return n; // Setting P = "" makes every non-empty prefix match Q

        vector<int> z = computeZ(S);
        vector<int> diff(n + 2, 0);

        for (int L = 1; 1LL * K * L <= n; ++L) {
            long long need = 1LL * (K - 1) * L;
            if (z[L] >= need) {
                int startLen = K * L;
                int ext = (startLen < n) ? min(L, z[startLen]) : 0;
                int endLen = min(n, startLen + ext);
                diff[startLen] += 1;
                diff[endLen + 1] -= 1;
            }
        }

        int cur = 0, ans = 0;
        for (int len = 1; len <= n; ++len) {
            cur += diff[len];
            if (cur > 0) ans++;
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert(sol.countMagicalPrefixes(1, "abcd") == 4);
    assert(sol.countMagicalPrefixes(2, "xyzxyz") == 1);
    assert(sol.countMagicalPrefixes(2, "pqpqpqp") == 3);
    assert(sol.countMagicalPrefixes(2, "aaaaaa") == 5); // L=1->2..3, L=2->4..6, L=3->6 => lengths 2,3,4,5,6!
    cout << "85_magical_berry_vine_z_algo passed all tests!\n";
    return 0;
}
