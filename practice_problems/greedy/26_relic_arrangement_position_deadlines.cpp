#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxRelicValue(const vector<long long>& value, const vector<int>& c) {
        int n = static_cast<int>(value.size());
        vector<pair<int, long long>> relics;
        relics.reserve(n);
        for (int i = 0; i < n; ++i) {
            if (value[i] > 0 && c[i] > 0) {
                relics.push_back({min(c[i], n), value[i]});
            }
        }

        sort(relics.begin(), relics.end(), [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

        priority_queue<long long, vector<long long>, greater<long long>> minHeap;
        long long totalValue = 0;

        for (const auto& [deadline, val] : relics) {
            minHeap.push(val);
            totalValue += val;
            if (static_cast<int>(minHeap.size()) > deadline) {
                totalValue -= minHeap.top();
                minHeap.pop();
            }
        }
        return totalValue;
    }
};

int main() {
    Solution sol;
    assert(sol.maxRelicValue({20, 15, 10, 5, 1}, {2, 2, 1, 3, 3}) == 40);
    assert(sol.maxRelicValue({100, 19, 27, 25, 15}, {2, 1, 2, 1, 3}) == 142);
    assert(sol.maxRelicValue({50, 40, 30}, {1, 1, 1}) == 50);
    cout << "26_relic_arrangement_position_deadlines passed all tests!\n";
    return 0;
}
