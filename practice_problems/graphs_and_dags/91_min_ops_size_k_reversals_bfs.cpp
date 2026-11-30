#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Uses 1-based P and banned indices matching the verbatim OA examples
    vector<int> minReverseOperations(int N, int K, int P, const vector<int>& banned) {
        vector<bool> isBanned(N + 1, false);
        for (int b : banned) isBanned[b] = true;

        set<int> unvisited[2];
        for (int i = 1; i <= N; ++i) {
            if (i != P && !isBanned[i]) {
                unvisited[i & 1].insert(i);
            }
        }

        vector<int> dist(N + 1, -1);
        queue<int> q;
        dist[P] = 0;
        q.push(P);

        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            int lLo = max(1, cur - K + 1);
            int lHi = min(N - K + 1, cur);
            int low = 2 * lLo + K - 1 - cur;
            int high = 2 * lHi + K - 1 - cur;

            auto& S = unvisited[low & 1];
            auto it = S.lower_bound(low);
            while (it != S.end() && *it <= high) {
                int nxt = *it;
                dist[nxt] = dist[cur] + 1;
                it = S.erase(it);
                q.push(nxt);
            }
        }

        return vector<int>(dist.begin() + 1, dist.end());
    }
};

int main() {
    Solution sol;
    assert((sol.minReverseOperations(6, 2, 1, {}) == vector<int>{0, 1, 2, 3, 4, 5}));
    assert((sol.minReverseOperations(10, 4, 3, {2, 5, 10}) == vector<int>{2, -1, 0, 1, -1, 1, 2, 3, 2, -1}));
    cout << "91_min_ops_size_k_reversals_bfs passed all tests!\n";
    return 0;
}
