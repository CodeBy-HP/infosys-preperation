#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minTotalWaitingTime(const vector<long long>& t,
                                  const vector<int>& priority,
                                  int R,
                                  long long washTime) {
        vector<long long> prio, regular;
        int n = static_cast<int>(t.size());
        for (int i = 0; i < n; ++i) {
            if (priority[i] == 1) prio.push_back(t[i]);
            else regular.push_back(t[i]);
        }

        sort(prio.begin(), prio.end());
        sort(regular.begin(), regular.end());

        vector<long long> order;
        order.reserve(n);
        order.insert(order.end(), prio.begin(), prio.end());
        order.insert(order.end(), regular.begin(), regular.end());

        long long totalWait = 0;
        long long elapsed = 0;
        for (int i = 0; i < n; ++i) {
            totalWait += elapsed;
            elapsed += order[i];
            if ((i + 1) % R == 0 && i + 1 < n) {
                elapsed += washTime;
            }
        }
        return totalWait;
    }
};

int main() {
    Solution sol;
    assert(sol.minTotalWaitingTime({5, 2, 4, 1}, {0, 1, 0, 1}, 2, 3) == 17);
    assert(sol.minTotalWaitingTime({3, 1, 2}, {0, 0, 0}, 2, 5) == 9);
    assert(sol.minTotalWaitingTime({4, 2}, {0, 0}, 2, 100) == 2); // No wash break after last patient
    cout << "25_hospital_patient_scheduling_washing_breaks passed all tests!\n";
    return 0;
}
