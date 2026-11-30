#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxNetGcdScore(const vector<long long>& L,
                             const vector<long long>& R,
                             const vector<long long>& flip) {
        int n = static_cast<int>(L.size());
        if (n == 0) return 0;

        auto getLeft = [&](int i, int s) { return s == 0 ? L[i] : R[i]; };
        auto getRight = [&](int i, int s) { return s == 0 ? R[i] : L[i]; };

        long long dp0 = 0;
        long long dp1 = -flip[0];

        for (int i = 1; i < n; ++i) {
            long long next0 = max(
                dp0 + std::gcd(getRight(i - 1, 0), getLeft(i, 0)),
                dp1 + std::gcd(getRight(i - 1, 1), getLeft(i, 0))
            );
            long long next1 = max(
                dp0 + std::gcd(getRight(i - 1, 0), getLeft(i, 1)),
                dp1 + std::gcd(getRight(i - 1, 1), getLeft(i, 1))
            ) - flip[i];
            dp0 = next0;
            dp1 = next1;
        }

        return max(dp0, dp1);
    }
};

int main() {
    Solution sol;
    assert(sol.maxNetGcdScore({4, 5}, {3, 6}, {1, 1}) == 2);
    assert(sol.maxNetGcdScore({12, 18, 24}, {7, 7, 7}, {1, 1, 1}) == 12); // flip middle (L1=7,R1=18 or keep -> wait L=[12,18,24], R=[7,7,7]: flip 0 -> R0=12, unflip 1 -> L1=18, R1=7, unflip 2 -> gcd(12,18)+gcd(7,24)-1=6+1-1=6; flip 0 & 1 & 2 -> gcd(12,7)+gcd(18,7)=2-3; best flip 1? R0=7, L1=7, R1=18, L2=24 -> gcd(7,7)+gcd(18,24)-1 = 7+6-1 = 12!)
    assert(sol.maxNetGcdScore({10}, {20}, {5}) == 0);
    cout << "23_maximize_adjacent_gcd_flipping_machines passed all tests!\n";
    return 0;
}
