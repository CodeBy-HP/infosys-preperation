#include <iostream>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    long long minTablesRequired(long long C, long long S, long long T) {
        if (C > 0 && T < 2) return -1;
        if (T <= 0) return (C == 0 && S == 0) ? 0 : -1;

        if (C == 0) {
            return (S + T - 1) / T;
        }

        long long couplesPerTable = T / 2;
        long long coupleTables = (C + couplesPerTable - 1) / couplesPerTable;

        long long spareSeats = coupleTables * T - 2 * C;
        long long remSingles = max(0LL, S - spareSeats);
        long long singleTables = (remSingles + T - 1) / T;

        return coupleTables + singleTables;
    }
};

int main() {
    Solution sol;
    assert(sol.minTablesRequired(3, 4, 4) == 3);
    assert(sol.minTablesRequired(2, 1, 5) == 1);
    assert(sol.minTablesRequired(1, 2, 1) == -1);
    assert(sol.minTablesRequired(0, 5, 3) == 2);
    assert(sol.minTablesRequired(0, 0, 4) == 0);
    cout << "06_minimum_tables_couples_singles passed all tests!\n";
    return 0;
}
