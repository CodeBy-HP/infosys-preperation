#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    static constexpr long long INF = 1e18;

public:
    long long minCostSponsorString(const vector<vector<long long>>& cost, const string& banList, char sponsorChar) {
        int n = cost.size();
        if (n == 0) return 0;

        bool banned[4][4] = {};
        stringstream ss(banList);
        string token;
        while (getline(ss, token, ',')) {
            if (token.size() >= 2) {
                // Trim whitespace if present
                size_t p = 0;
                while (p < token.size() && token[p] == ' ') p++;
                if (p + 1 < token.size()) {
                    int u = token[p] - 'a';
                    int v = token[p + 1] - 'a';
                    if (u >= 0 && u < 4 && v >= 0 && v < 4) {
                        banned[u][v] = true;
                    }
                }
            }
        }

        int sIdx = sponsorChar - 'a';
        long long dp[4][2];
        for (int c = 0; c < 4; c++) {
            dp[c][0] = dp[c][1] = INF;
            dp[c][c == sIdx ? 1 : 0] = cost[0][c];
        }

        for (int i = 1; i < n; i++) {
            long long nextDp[4][2];
            for (int c = 0; c < 4; c++) nextDp[c][0] = nextDp[c][1] = INF;

            for (int prev = 0; prev < 4; prev++) {
                for (int hasS = 0; hasS <= 1; hasS++) {
                    if (dp[prev][hasS] >= INF) continue;
                    for (int curr = 0; curr < 4; curr++) {
                        if (banned[prev][curr]) continue;
                        int nhas = hasS | (curr == sIdx ? 1 : 0);
                        nextDp[curr][nhas] = min(nextDp[curr][nhas], dp[prev][hasS] + cost[i][curr]);
                    }
                }
            }

            for (int c = 0; c < 4; c++) {
                dp[c][0] = nextDp[c][0];
                dp[c][1] = nextDp[c][1];
            }
        }

        long long ans = INF;
        for (int c = 0; c < 4; c++) ans = min(ans, dp[c][1]);
        return ans >= INF ? -1 : ans;
    }
};

int main() {
    Solution sol;
    assert(sol.minCostSponsorString({{5, 1, 1, 1}, {5, 1, 1, 1}}, "ba,cc,dd", 'a') == 6);
    assert(sol.minCostSponsorString({{10, 1, 1, 1}, {2, 1, 1, 1}}, "aa,ab,ba,ac,ca,ad,da", 'a') == -1);
    cout << "10_min_cost_string_ban_sponsor passed all tests!\n";
    return 0;
}
