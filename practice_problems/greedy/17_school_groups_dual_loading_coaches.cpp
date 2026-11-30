#include <iostream>
#include <vector>
#include <array>
#include <cassert>

using namespace std;

class Solution {
    struct Coach {
        long long load = 0;
        long long id = -1; // -1 means slot is empty
    };

public:
    long long minCoachesUsed(const vector<int>& groups, long long C) {
        array<Coach, 2> slots;
        long long totalCoaches = 0;
        long long nextId = 0;

        for (int g : groups) {
            if (g > C) return -1;

            int bestFit = -1;
            for (int k = 0; k < 2; ++k) {
                if (slots[k].id != -1 && slots[k].load + g <= C) {
                    if (bestFit == -1 ||
                        slots[k].load > slots[bestFit].load ||
                        (slots[k].load == slots[bestFit].load && slots[k].id < slots[bestFit].id)) {
                        bestFit = k;
                    }
                }
            }

            if (bestFit != -1) {
                slots[bestFit].load += g;
                continue;
            }

            // Neither active coach has enough space
            int targetSlot = -1;
            if (slots[0].id == -1) {
                targetSlot = 0;
            } else if (slots[1].id == -1) {
                targetSlot = 1;
            } else {
                // Evict fuller coach; tie-break by older coach (smaller id)
                if (slots[0].load > slots[1].load ||
                    (slots[0].load == slots[1].load && slots[0].id < slots[1].id)) {
                    targetSlot = 0;
                } else {
                    targetSlot = 1;
                }
            }

            slots[targetSlot] = {g, nextId++};
            totalCoaches++;
        }

        return totalCoaches;
    }
};

int main() {
    Solution sol;
    assert(sol.minCoachesUsed({6, 5, 4, 6}, 10) == 3);
    assert(sol.minCoachesUsed({4, 6, 4, 6}, 10) == 2);
    assert(sol.minCoachesUsed({5, 5, 5, 5}, 5) == 4);
    assert(sol.minCoachesUsed({3, 3, 4}, 5) == 3);
    assert(sol.minCoachesUsed({11}, 10) == -1);
    cout << "17_school_groups_dual_loading_coaches passed all tests!\n";
    return 0;
}
