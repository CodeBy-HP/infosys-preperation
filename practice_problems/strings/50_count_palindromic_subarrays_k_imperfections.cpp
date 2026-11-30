#include <iostream>
#include <string>
#include <cassert>

using namespace std;

class Solution {
public:
    long long countAlmostPalindromicSubstrings(const string& s, int K) {
        int n = static_cast<int>(s.size());
        long long total = 0;

        for (int c = 0; c < 2 * n - 1; ++c) {
            int l = c / 2;
            int r = l + (c & 1);
            int mismatches = 0;
            while (l >= 0 && r < n) {
                if (s[l] != s[r]) mismatches++;
                if (mismatches > K) break;
                total++;
                l--;
                r++;
            }
        }
        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.countAlmostPalindromicSubstrings("abcd", 1) == 9);
    assert(sol.countAlmostPalindromicSubstrings("abca", 1) == 10);
    assert(sol.countAlmostPalindromicSubstrings("aaa", 0) == 6);
    assert(sol.countAlmostPalindromicSubstrings("abc", 0) == 3);
    cout << "50_count_palindromic_subarrays_k_imperfections passed all tests!\n";
    return 0;
}
