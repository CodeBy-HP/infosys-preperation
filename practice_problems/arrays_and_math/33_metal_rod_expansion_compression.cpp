#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    int rodDominantCount(const vector<int>& readings) {
        int exp = 0, comp = 0;
        for (int x : readings) {
            if (x > 0) exp++;
            else if (x < 0) comp++;
        }
        if (exp == comp) return 0;
        return max(exp, comp);
    }
};

int main() {
    Solution sol;
    assert(sol.rodDominantCount({3, -1, 0, 5, 2, -4}) == 3);
    assert(sol.rodDominantCount({1, -1, 0, 0}) == 0);
    assert(sol.rodDominantCount({-5, -2, -1, 4}) == 3);
    assert(sol.rodDominantCount({0, 0, 0}) == 0);
    cout << "33_metal_rod_expansion_compression passed all tests!\n";
    return 0;
}
