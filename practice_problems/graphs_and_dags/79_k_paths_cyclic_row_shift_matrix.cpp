#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long MOD = 1000000007LL;
    using Mat = vector<vector<long long>>;

    static Mat identity(int n) {
        Mat I(n, vector<long long>(n, 0));
        for (int i = 0; i < n; ++i) I[i][i] = 1;
        return I;
    }

    static Mat multiply(const Mat& A, const Mat& B) {
        int n = static_cast<int>(A.size());
        Mat C(n, vector<long long>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < n; ++k) {
                if (A[i][k] == 0) continue;
                for (int j = 0; j < n; ++j) {
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
                }
            }
        }
        return C;
    }

    static Mat matPow(Mat base, long long exp) {
        int n = static_cast<int>(base.size());
        Mat res = identity(n);
        while (exp > 0) {
            if (exp & 1) res = multiply(res, base);
            base = multiply(base, base);
            exp >>= 1;
        }
        return res;
    }

public:
    long long countKPathsCyclicShift(const Mat& adj, long long K) {
        int n = static_cast<int>(adj.size());
        vector<Mat> shifted(n, Mat(n, vector<long long>(n, 0)));
        for (int t = 0; t < n; ++t) {
            for (int r = 0; r < n; ++r) {
                shifted[t][r] = adj[(r - t + n) % n];
            }
        }

        Mat period = identity(n);
        for (int t = 0; t < n; ++t) {
            period = multiply(period, shifted[t]);
        }

        Mat res = matPow(period, K / n);
        int rem = static_cast<int>(K % n);
        for (int t = 0; t < rem; ++t) {
            res = multiply(res, shifted[t]);
        }
        return res[0][n - 1];
    }
};

static long long bruteCyclicShiftPaths(const vector<vector<long long>>& adj, int K) {
    int n = static_cast<int>(adj.size());
    vector<long long> ways(n, 0);
    ways[0] = 1;
    for (int t = 0; t < K; ++t) {
        vector<long long> nextWays(n, 0);
        int shift = t % n;
        for (int u = 0; u < n; ++u) {
            if (ways[u] == 0) continue;
            int srcRow = (u - shift + n) % n;
            for (int v = 0; v < n; ++v) {
                nextWays[v] = (nextWays[v] + ways[u] * adj[srcRow][v]) % 1000000007LL;
            }
        }
        ways.swap(nextWays);
    }
    return ways[n - 1];
}

int main() {
    Solution sol;
    assert(sol.countKPathsCyclicShift({{0, 1}, {1, 0}}, 2) == 1);
    assert(sol.countKPathsCyclicShift({{1, 1}, {0, 0}}, 2) == 1);

    vector<vector<long long>> adj = {
        {1, 1, 0},
        {0, 1, 1},
        {1, 0, 1}
    };
    for (int k = 1; k <= 10; ++k) {
        assert(sol.countKPathsCyclicShift(adj, k) == bruteCyclicShiftPaths(adj, k));
    }
    cout << "79_k_paths_cyclic_row_shift_matrix passed all tests!\n";
    return 0;
}
