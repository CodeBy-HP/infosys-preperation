#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>

using namespace std;

class Solution {
public:
    pair<int, int> directoryDepths(const vector<string>& commands) {
        int currDepth = 0;
        int maxDepth = 0;

        for (const string& cmd : commands) {
            if (cmd == "./") {
                continue;
            } else if (cmd == "~/") {
                currDepth = 0;
            } else if (cmd == "../") {
                currDepth = max(0, currDepth - 1);
            } else if (!cmd.empty() && cmd[0] == '/') {
                currDepth++;
            }
            maxDepth = max(maxDepth, currDepth);
        }

        return {maxDepth, currDepth};
    }

    int maxDirectoryDepth(const vector<string>& commands) {
        return directoryDepths(commands).first;
    }
};

int main() {
    Solution sol;
    auto res1 = sol.directoryDepths({"/alpha", "/beta", "~/", "/gamma"});
    assert(res1.first == 2 && res1.second == 1);

    assert(sol.maxDirectoryDepth({"./", "../", "/docs", "/api", "../", "/v2"}) == 2);
    assert(sol.maxDirectoryDepth({"../", "./", "~/"}) == 0);
    cout << "21_max_directory_navigation_depth passed all tests!\n";
    return 0;
}
