#include <iostream>
#include <vector>
#include <unordered_map>
#include <deque>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest() / 4;

public:
    // Part A: 0-1 BFS finding minimum jump-increase fatigue from stone 0 to stone N-1
    int minFrogFatigue(const vector<int>& stones) {
        int n = static_cast<int>(stones.size());
        if (n <= 1) return 0;

        unordered_map<int, int> posToIdx;
        for (int i = 0; i < n; ++i) posToIdx[stones[i]] = i;

        vector<unordered_map<int, int>> dist(n);
        deque<pair<int, int>> dq; // {stoneIdx, lastJump}
        dist[0][0] = 0;
        dq.push_front({0, 0});

        int best = numeric_limits<int>::max();
        while (!dq.empty()) {
            auto [i, k] = dq.front();
            dq.pop_front();
            int curF = dist[i][k];
            if (curF >= best) continue;
            if (i == n - 1) {
                best = min(best, curF);
                continue;
            }

            for (int delta = -1; delta <= 1; ++delta) {
                int nk = k + delta;
                if (nk <= 0) continue;
                auto it = posToIdx.find(stones[i] + nk);
                if (it == posToIdx.end()) continue;
                int ni = it->second;
                int w = (delta == 1) ? 1 : 0;
                int nf = curF + w;

                auto jt = dist[ni].find(nk);
                if (jt == dist[ni].end() || nf < jt->second) {
                    dist[ni][nk] = nf;
                    if (w == 0) dq.push_front({ni, nk});
                    else dq.push_back({ni, nk});
                }
            }
        }

        return best == numeric_limits<int>::max() ? -1 : best;
    }

    // Part B: Opposite-parity stock trading with fee
    long long maxOppositeParityStockProfit(const vector<long long>& prices, long long fee) {
        long long cash = 0;
        long long holdEven = NEG_INF;
        long long holdOdd = NEG_INF;

        for (long long p : prices) {
            long long prevCash = cash;
            if ((p & 1LL) == 0) {
                if (holdOdd > NEG_INF) cash = max(cash, holdOdd + p - fee);
                holdEven = max(holdEven, prevCash - p);
            } else {
                if (holdEven > NEG_INF) cash = max(cash, holdEven + p - fee);
                holdOdd = max(holdOdd, prevCash - p);
            }
        }
        return cash;
    }
};

int main() {
    Solution sol;
    assert(sol.minFrogFatigue({0, 1, 3, 5, 6, 8, 12, 17}) == 5);
    assert(sol.minFrogFatigue({0, 1, 2, 3, 4, 5}) == 1); // k jumps from 0 -> 1 (1 fatigue), then stays 1
    assert(sol.minFrogFatigue({0, 2}) == -1);

    assert(sol.maxOppositeParityStockProfit({2, 7, 3, 8}, 1) == 8);
    assert(sol.maxOppositeParityStockProfit({2, 4, 6, 8}, 0) == 0); // all even -> cannot sell
    assert(sol.maxOppositeParityStockProfit({1, 6, 2, 9}, 2) == 8); // (6-1-2) + (9-2-2) = 3 + 5 = 8
    cout << "65_frog_fatigue_and_opposite_parity_stocks passed all tests!\n";
    return 0;
}
