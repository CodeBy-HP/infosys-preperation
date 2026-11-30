#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minApSumAfterOneSwap(const vector<long long>& A, int K, int D) {
        int n = static_cast<int>(A.size());
        multiset<long long> outside(A.begin(), A.end());
        long long best = numeric_limits<long long>::max();

        for (int rem = 0; rem < D && rem < n; ++rem) {
            multiset<long long> window;
            long long winSum = 0;
            int cnt = 0;

            for (int pos = rem; pos < n; pos += D) {
                long long x = A[pos];
                outside.erase(outside.find(x));
                window.insert(x);
                winSum += x;
                cnt++;

                if (cnt > K) {
                    long long oldVal = A[pos - K * D];
                    window.erase(window.find(oldVal));
                    outside.insert(oldVal);
                    winSum -= oldVal;
                }

                if (cnt >= K) {
                    long long candidate = winSum;
                    if (!outside.empty()) {
                        long long maxIn = *window.rbegin();
                        long long minOut = *outside.begin();
                        candidate -= max(0LL, maxIn - minOut);
                    }
                    best = min(best, candidate);
                }
            }

            // Restore elements of current window back to outside before next residue class
            for (long long v : window) {
                outside.insert(v);
            }
        }
        return best;
    }
};

static long long bruteApSwap(const vector<long long>& A, int K, int D) {
    int n = static_cast<int>(A.size());
    long long best = numeric_limits<long long>::max();
    for (int s = 0; s + (K - 1) * D < n; ++s) {
        vector<char> inWin(n, 0);
        long long sum = 0;
        for (int t = 0; t < K; ++t) {
            inWin[s + t * D] = 1;
            sum += A[s + t * D];
        }
        best = min(best, sum);
        for (int i = 0; i < n; ++i) {
            if (!inWin[i]) continue;
            for (int j = 0; j < n; ++j) {
                if (!inWin[j]) best = min(best, sum - A[i] + A[j]);
            }
        }
    }
    return best;
}

int main() {
    Solution sol;
    assert(sol.minApSumAfterOneSwap({10, 2, 8, 1, 9}, 2, 2) == 3);
    assert(sol.minApSumAfterOneSwap({10, 20, 30, 5}, 2, 2) == 15);
    assert(sol.minApSumAfterOneSwap({15, 7, 12, 3, 20, 1, 9, 14}, 3, 2) ==
           bruteApSwap({15, 7, 12, 3, 20, 1, 9, 14}, 3, 2));
    cout << "73_min_sum_k_ap_one_swap passed all tests!\n";
    return 0;
}
