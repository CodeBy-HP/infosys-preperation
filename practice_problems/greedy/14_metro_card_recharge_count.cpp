#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Variant A: Fixed Card Cap Top-Up with Global Available Funds (O(N))
    int minRechargesFixedCap(const vector<long long>& fare, long long initBalance, long long cap, long long funds) {
        long long balance = initBalance;
        long long remFunds = funds;
        int recharges = 0;

        for (long long f : fare) {
            if (f > cap) return -1;
            if (balance < f) {
                long long maxAdd = min(cap - balance, remFunds);
                if (balance + maxAdd < f) return -1;
                balance += maxAdd;
                remFunds -= maxAdd;
                recharges++;
            }
            balance -= f;
        }
        return recharges;
    }

    // Variant B: Variable Station Top-Ups (Max-Heap Greedy O(N log N))
    int minRechargesVariableStations(const vector<long long>& fare, const vector<long long>& topUp,
                                     long long initBalance, long long cap) {
        priority_queue<long long> pq;
        long long balance = initBalance;
        int recharges = 0;

        for (size_t i = 0; i < fare.size(); i++) {
            if (fare[i] > cap) return -1;
            pq.push(topUp[i]); // recharge available at/before station i

            while (balance < fare[i]) {
                if (pq.empty()) return -1;
                long long bestTopUp = pq.top();
                pq.pop();
                long long add = min(bestTopUp, cap - balance);
                if (add <= 0) return -1;
                balance += add;
                recharges++;
            }
            balance -= fare[i];
        }
        return recharges;
    }
};

int main() {
    Solution sol;
    assert(sol.minRechargesFixedCap({3, 4, 3}, 4, 6, 10) == 2);
    assert(sol.minRechargesFixedCap({7, 4}, 4, 6, 10) == -1);
    assert(sol.minRechargesVariableStations({5, 5, 5}, {4, 2, 10}, 6, 20) == 2);
    cout << "14_metro_card_recharge_count passed all tests!\n";
    return 0;
}
