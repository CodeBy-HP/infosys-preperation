#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    // Variant A: Single topic per speaker -> Partition Matroid Greedy O(N log N)
    long long maxPanelRatingSingleTopic(vector<pair<int, int>> speakers, int L, int Q) {
        // speakers[i] = {rating, topicId}
        sort(speakers.begin(), speakers.end(), [](const auto& a, const auto& b) {
            return a.first > b.first;
        });

        unordered_map<int, int> topicCnt;
        int selected = 0;
        long long totalRating = 0;

        for (const auto& sp : speakers) {
            if (selected == L) break;
            if (sp.first <= 0) break; // do not pick negative/zero if unnecessary
            if (topicCnt[sp.second] < Q) {
                topicCnt[sp.second]++;
                totalRating += sp.first;
                selected++;
            }
        }
        return totalRating;
    }

    // Variant B: Multiple topics per speaker -> Branch & Bound Backtracking
    long long maxPanelRatingMultiTopic(vector<pair<int, vector<int>>> speakers, int L, int Q) {
        sort(speakers.begin(), speakers.end(), [](const auto& a, const auto& b) {
            return a.first > b.first;
        });

        int n = speakers.size();
        long long best = 0;
        unordered_map<int, int> topicCnt;

        auto dfs = [&](auto& self, int idx, int selected, long long currSum) -> void {
            best = max(best, currSum);
            if (idx == n || selected == L) return;

            // Upper-bound pruning
            long long optimBound = currSum;
            for (int i = idx; i < min(n, idx + (L - selected)); i++) {
                if (speakers[i].first > 0) optimBound += speakers[i].first;
            }
            if (optimBound <= best) return;

            // Try taking speaker idx
            bool ok = true;
            for (int t : speakers[idx].second) {
                if (topicCnt[t] >= Q) { ok = false; break; }
            }
            if (ok) {
                for (int t : speakers[idx].second) topicCnt[t]++;
                self(self, idx + 1, selected + 1, currSum + speakers[idx].first);
                for (int t : speakers[idx].second) topicCnt[t]--;
            }

            // Try skipping speaker idx
            self(self, idx + 1, selected, currSum);
        };

        dfs(dfs, 0, 0, 0);
        return best;
    }
};

int main() {
    Solution sol;
    assert(sol.maxPanelRatingSingleTopic({{10, 1}, {8, 1}, {7, 2}, {9, 1}}, 3, 2) == 26);
    assert(sol.maxPanelRatingMultiTopic({{10, {1, 2}}, {9, {1}}, {8, {2}}, {7, {3}}}, 2, 1) == 17); // {9,1}+{8,2}=17 or {10,{1,2}}+{7,{3}}=17
    cout << "04_panel_selection_max_rating_topic_cap passed all tests!\n";
    return 0;
}
