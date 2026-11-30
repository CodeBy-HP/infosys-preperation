#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

class Solution {
public:
    int maxNonOverlappingSyncs(vector<long long> audio, vector<long long> video) {
        sort(audio.begin(), audio.end());
        sort(video.begin(), video.end());

        int m = static_cast<int>(audio.size());
        int n = static_cast<int>(video.size());
        int i = 0, j = 0, count = 0;
        long long lastEnd = numeric_limits<long long>::lowest();

        while (i < m && j < n) {
            while (i < m && audio[i] < lastEnd) ++i;
            while (j < n && video[j] < lastEnd) ++j;
            if (i < m && j < n) {
                lastEnd = max(audio[i], video[j]);
                count++;
                ++i;
                ++j;
            }
        }
        return count;
    }
};

int main() {
    Solution sol;
    assert(sol.maxNonOverlappingSyncs({1, 5, 9}, {5, 7, 10}) == 3);
    assert(sol.maxNonOverlappingSyncs({2, 10}, {4, 6}) == 2);
    assert(sol.maxNonOverlappingSyncs({1, 2, 3}, {4, 5, 6}) == 1); // [1,4] leaves only a=[2,3]<4, so 1 interval
    cout << "68_audio_video_sync_intervals passed all tests!\n";
    return 0;
}
