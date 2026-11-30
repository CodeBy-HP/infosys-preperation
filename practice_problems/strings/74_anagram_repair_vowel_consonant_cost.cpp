#include <iostream>
#include <string>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static bool isVowel(int c) {
        return c == ('a' - 'a') || c == ('e' - 'a') || c == ('i' - 'a') ||
               c == ('o' - 'a') || c == ('u' - 'a');
    }

public:
    long long minAnagramRepairCost(const string& S, const string& T) {
        array<int, 26> fs{}, ft{};
        for (char ch : S) fs[ch - 'a']++;
        for (char ch : T) ft[ch - 'a']++;

        long long surV = 0, surC = 0, defV = 0, defC = 0;
        for (int c = 0; c < 26; ++c) {
            if (fs[c] > ft[c]) {
                if (isVowel(c)) surV += fs[c] - ft[c];
                else surC += fs[c] - ft[c];
            } else if (ft[c] > fs[c]) {
                if (isVowel(c)) defV += ft[c] - fs[c];
                else defC += ft[c] - fs[c];
            }
        }

        long long cross1 = min(surV, defC);
        long long cross2 = min(surC, defV);
        long long sameClass = (surV - cross1) + (surC - cross2);
        return cross1 + cross2 + 2LL * sameClass;
    }
};

int main() {
    Solution sol;
    assert(sol.minAnagramRepairCost("abe", "cdf") == 4);
    assert(sol.minAnagramRepairCost("abc", "bca") == 0);
    assert(sol.minAnagramRepairCost("ae", "bc") == 2); // 2 cross swaps = 2
    assert(sol.minAnagramRepairCost("aa", "ee") == 4); // 2 same-class vowel replacements = 4
    cout << "74_anagram_repair_vowel_consonant_cost passed all tests!\n";
    return 0;
}
