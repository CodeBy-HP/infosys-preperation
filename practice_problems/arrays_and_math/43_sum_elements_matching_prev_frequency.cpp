#include <iostream>
#include <vector>
#include <unordered_map>
#include <cassert>

using namespace std;

class Solution {
public:
    long long sumMatchingPrevFreq(const vector<long long>& A) {
        unordered_map<long long, int> freq;
        freq.reserve(A.size() * 2 + 1);
        for (long long x : A) freq[x]++;

        long long total = 0;
        for (size_t i = 1; i < A.size(); ++i) {
            if (freq[A[i]] == freq[A[i - 1]]) {
                total += A[i];
            }
        }
        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.sumMatchingPrevFreq({1, 2, 1, 3, 2}) == 3);
    assert(sol.sumMatchingPrevFreq({5, 5, 5}) == 10);
    assert(sol.sumMatchingPrevFreq({1, 2, 1, 2, 1}) == 0); // freq[1]=3, freq[2]=2 -> no adjacent freq matches
    assert(sol.sumMatchingPrevFreq({10, 20, 20, 30}) == 20);
    cout << "43_sum_elements_matching_prev_frequency passed all tests!\n";
    return 0;
}
