#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static bool isPal(const string& s, int l, int r) {
        while (l < r) {
            if (s[l++] != s[r--]) return false;
        }
        return true;
    }

public:
    vector<int> spiralOrder(const vector<vector<int>>& matrix) {
        vector<int> res;
        if (matrix.empty() || matrix[0].empty()) return res;

        int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
        int left = 0, right = static_cast<int>(matrix[0].size()) - 1;

        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c) res.push_back(matrix[top][c]);
            top++;
            for (int r = top; r <= bottom; ++r) res.push_back(matrix[r][right]);
            right--;
            if (top <= bottom) {
                for (int c = right; c >= left; --c) res.push_back(matrix[bottom][c]);
                bottom--;
            }
            if (left <= right) {
                for (int r = bottom; r >= top; --r) res.push_back(matrix[r][left]);
                left++;
            }
        }
        return res;
    }

    vector<pair<int, int>> palindromePairs(const vector<string>& words) {
        unordered_map<string, int> revIdx;
        int n = static_cast<int>(words.size());
        for (int i = 0; i < n; ++i) {
            string rev = words[i];
            reverse(rev.begin(), rev.end());
            revIdx[rev] = i;
        }

        vector<pair<int, int>> ans;
        for (int i = 0; i < n; ++i) {
            const string& w = words[i];
            int len = static_cast<int>(w.size());
            for (int cut = 0; cut <= len; ++cut) {
                // Case 1: prefix w[0..cut-1] is palindrome -> rev(suffix) + w
                if (isPal(w, 0, cut - 1)) {
                    string suf = w.substr(cut);
                    auto it = revIdx.find(suf);
                    if (it != revIdx.end() && it->second != i) {
                        ans.push_back({it->second, i});
                    }
                }
                // Case 2: suffix w[cut..len-1] is palindrome (cut < len avoids duplicate whole-word check)
                if (cut < len && isPal(w, cut, len - 1)) {
                    string pref = w.substr(0, cut);
                    auto it = revIdx.find(pref);
                    if (it != revIdx.end() && it->second != i) {
                        ans.push_back({i, it->second});
                    }
                }
            }
        }
        return ans;
    }
};

int main() {
    Solution sol;
    assert((sol.spiralOrder({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}) == vector<int>{1, 2, 3, 6, 9, 8, 7, 4, 5}));

    auto pairs = sol.palindromePairs({"abcd", "dcba", "lls", "s", "sssll"});
    sort(pairs.begin(), pairs.end());
    vector<pair<int, int>> expected = {{0, 1}, {1, 0}, {2, 4}, {3, 2}};
    assert(pairs == expected);
    cout << "80_spiral_matrix_and_palindrome_pairs passed all tests!\n";
    return 0;
}
