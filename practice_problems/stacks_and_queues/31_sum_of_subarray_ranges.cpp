#include <iostream>
#include <vector>
#include <stack>
#include <cassert>

using namespace std;

class Solution {
public:
    long long subArrayRanges(const vector<long long>& nums) {
        int n = static_cast<int>(nums.size());
        long long total = 0;
        stack<int> st;

        // Contribution as subarray minimum (subtracted)
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                long long count = 1LL * (mid - left) * (i - mid);
                total -= nums[mid] * count;
            }
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Contribution as subarray maximum (added)
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                long long count = 1LL * (mid - left) * (i - mid);
                total += nums[mid] * count;
            }
            st.push(i);
        }

        return total;
    }
};

int main() {
    Solution sol;
    assert(sol.subArrayRanges({1, 2, 3}) == 4);
    assert(sol.subArrayRanges({1, 3, 3}) == 4);
    assert(sol.subArrayRanges({4, -2, -3, 4, 1}) == 59);
    cout << "31_sum_of_subarray_ranges passed all tests!\n";
    return 0;
}
