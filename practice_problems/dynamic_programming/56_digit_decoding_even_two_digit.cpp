#include <iostream>
#include <string>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;

public:
    long long numEvenDecodings(const string& s) {
        int n = static_cast<int>(s.size());
        if (n == 0 || s[0] == '0') return 0;

        long long prev2 = 1; // dp[0]
        long long prev1 = 1; // dp[1]

        for (int i = 2; i <= n; ++i) {
            long long curr = 0;
            if (s[i - 1] != '0') {
                curr = prev1;
            }
            int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
            if (two >= 10 && two <= 26 && (two % 2 == 0)) {
                curr = (curr + prev2) % MOD;
            }
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1;
    }
};

int main() {
    Solution sol;
    assert(sol.numEvenDecodings("12") == 2);
    assert(sol.numEvenDecodings("23") == 1);
    assert(sol.numEvenDecodings("206") == 1);
    assert(sol.numEvenDecodings("106") == 1); // "10" is even
    assert(sol.numEvenDecodings("2626") == 4); // ("2"|"6")*2, ("26")*2 -> 4 ways ("2,6,2,6", "26,2,6", "2,6,26", "26,26"; wait "62" > 26 invalid!)
    cout << "56_digit_decoding_even_two_digit passed all tests!\n";
    return 0;
}
