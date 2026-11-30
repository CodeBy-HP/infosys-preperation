#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long maxFreeCoffees(long long R, long long B, const vector<pair<long long, long long>>& customers) {
        long long coffees = 0;
        long long totalFullChunks = 0;
        vector<long long> partialNeeds;

        for (const auto& c : customers) {
            long long s = c.first;
            long long cap = c.second;

            coffees += s / R;
            long long rem = s % R;

            if (rem > 0) {
                long long need = R - rem;
                if (cap >= need) {
                    partialNeeds.push_back(need);
                    cap -= need;
                }
            }
            totalFullChunks += cap / R;
        }

        // Greedily fund cheapest partial cards first (each < R stamps)
        sort(partialNeeds.begin(), partialNeeds.end());
        long long remB = B;
        for (long long need : partialNeeds) {
            if (remB >= need) {
                remB -= need;
                coffees++;
            } else {
                break;
            }
        }

        // Convert remaining budget into full R-stamp chunks
        coffees += min(totalFullChunks, remB / R);
        return coffees;
    }
};

int main() {
    Solution sol;
    assert(sol.maxFreeCoffees(5, 12, {{4, 11}}) == 3);
    assert(sol.maxFreeCoffees(5, 12, {{4, 11}, {2, 2}, {8, 6}}) == 4);
    assert(sol.maxFreeCoffees(4, 6, {{3, 5}, {3, 5}, {3, 5}}) == 3);
    cout << "08_coffee_loyalty_stamps passed all tests!\n";
    return 0;
}
