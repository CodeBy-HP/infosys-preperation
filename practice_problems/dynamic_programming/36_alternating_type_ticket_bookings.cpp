#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
    struct Booking {
        long long start, end;
        int type;
    };

public:
    int maxAlternatingBookings(vector<Booking> bookings) {
        int n = static_cast<int>(bookings.size());
        if (n == 0) return 0;

        sort(bookings.begin(), bookings.end(), [](const Booking& a, const Booking& b) {
            if (a.end != b.end) return a.end < b.end;
            return a.start < b.start;
        });

        vector<long long> ends(n);
        for (int i = 0; i < n; ++i) ends[i] = bookings[i].end;

        vector<array<int, 2>> dp(n + 1, {0, 0});
        for (int i = 0; i < n; ++i) {
            dp[i + 1] = dp[i];
            int p = static_cast<int>(upper_bound(ends.begin(), ends.begin() + i, bookings[i].start) - ends.begin());
            int t = bookings[i].type;
            dp[i + 1][t] = max(dp[i + 1][t], 1 + dp[p][1 - t]);
        }

        return max(dp[n][0], dp[n][1]);
    }
};

int main() {
    Solution sol;
    assert(sol.maxAlternatingBookings({{1, 3, 0}, {2, 4, 1}, {3, 5, 1}, {5, 7, 0}}) == 3);
    assert(sol.maxAlternatingBookings({{1, 2, 0}, {2, 3, 0}, {3, 4, 0}}) == 1);
    assert(sol.maxAlternatingBookings({{1, 5, 0}, {2, 3, 1}, {3, 4, 0}, {4, 6, 1}}) == 3);
    cout << "36_alternating_type_ticket_bookings passed all tests!\n";
    return 0;
}
