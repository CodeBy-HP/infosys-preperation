#include <iostream>
#include <vector>
#include <numeric>
#include <unordered_set>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    struct Block {
        long long g;
        int lMin;
        int lMax;
    };

public:
    int countDistinctGcdsDivisibleByK(const vector<long long>& arr, int K) {
        int n = static_cast<int>(arr.size());
        vector<vector<int>> posByRem(K);
        posByRem[0].push_back(0); // prefixSum[0] = 0 at l = 0

        vector<Block> blocks;
        unordered_set<long long> distinctGcds;
        int prefRem = 0;

        for (int r = 0; r < n; ++r) {
            vector<Block> nextBlocks;
            for (const auto& b : blocks) {
                long long ng = std::gcd(b.g, arr[r]);
                if (!nextBlocks.empty() && nextBlocks.back().g == ng) {
                    nextBlocks.back().lMax = b.lMax;
                } else {
                    nextBlocks.push_back({ng, b.lMin, b.lMax});
                }
            }
            if (!nextBlocks.empty() && nextBlocks.back().g == arr[r]) {
                nextBlocks.back().lMax = r;
            } else {
                nextBlocks.push_back({arr[r], r, r});
            }
            blocks.swap(nextBlocks);

            prefRem = static_cast<int>((prefRem + (arr[r] % K)) % K);
            const auto& list = posByRem[prefRem];
            for (const auto& b : blocks) {
                auto it = lower_bound(list.begin(), list.end(), b.lMin);
                if (it != list.end() && *it <= b.lMax) {
                    distinctGcds.insert(b.g);
                }
            }

            if (r + 1 < n) {
                posByRem[prefRem].push_back(r + 1);
            }
        }

        return static_cast<int>(distinctGcds.size());
    }
};

static int bruteDistinctGcds(const vector<long long>& arr, int K) {
    int n = static_cast<int>(arr.size());
    unordered_set<long long> s;
    for (int l = 0; l < n; ++l) {
        long long sum = 0, g = 0;
        for (int r = l; r < n; ++r) {
            sum += arr[r];
            g = std::gcd(g, arr[r]);
            if (sum % K == 0) s.insert(g);
        }
    }
    return static_cast<int>(s.size());
}

int main() {
    Solution sol;
    assert(sol.countDistinctGcdsDivisibleByK({6, 4, 2, 3}, 3) == 4);
    assert(sol.countDistinctGcdsDivisibleByK({2, 2, 2}, 5) == 0);
    assert(sol.countDistinctGcdsDivisibleByK({12, 18, 6, 4, 8}, 6) == bruteDistinctGcds({12, 18, 6, 4, 8}, 6));
    assert(sol.countDistinctGcdsDivisibleByK({5, 10, 15, 3, 6, 9, 12}, 5) == bruteDistinctGcds({5, 10, 15, 3, 6, 9, 12}, 5));
    cout << "28_distinct_gcds_subarrays_divisible_by_k passed all tests!\n";
    return 0;
}
