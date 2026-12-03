



int n;
const long long INF = 1e15;
vector<vector<long long>> memo;

// Returns MINIMUM weight needed using items 0..i to get exact value `v`
long long minWeight(int i, int v, const vector<long long>& wt, const vector<int>& val) {
    if (v == 0) return 0;      // Base case 1: 0 value costs 0 weight (MUST come first!)
    if (i < 0)  return INF;    // Base case 2: no items left, still need value -> impossible

    if (memo[i][v] != -1) return memo[i][v];

    // Choice 1: Not-Pick item i
    long long notPick = minWeight(i - 1, v, wt, val);

    // Choice 2: Pick item i (only if its value doesn't exceed `v`)
    long long pick = INF;
    if (val[i] <= v) {
        pick = wt[i] + minWeight(i - 1, v - val[i], wt, val);
    }

    return memo[i][v] = min(notPick, pick);
}

int knapsackGiantW(long long W, const vector<long long>& wt, const vector<int>& val) {
    n = wt.size();
    int maxV = n * 1000;
    memo.assign(n, vector<long long>(maxV + 1, -1));

    // Scan from highest possible value down; first one that fits in W is the answer!
    for (int v = maxV; v >= 0; --v) {
        if (minWeight(n - 1, v, wt, val) <= W) return v;
    }
    return 0;
}