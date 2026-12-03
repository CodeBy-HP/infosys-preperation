/// For Variant 1 

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int minRefuelStops(int target, int startFuel, const vector<vector<int>>& stations) {
    priority_queue<long long> maxHeap; // Fuel available at all reachable, unused stations
    long long reach = startFuel;
    int stops = 0;
    int idx = 0;
    int n = stations.size();

    while (reach < target) {
        // Add every station reachable with our current total fuel
        while (idx < n && stations[idx][0] <= reach) {
            maxHeap.push(stations[idx][1]);
            idx++;
        }

        // No reachable stations left and still haven't reached target
        if (maxHeap.empty()) return -1;

        // Retroactively refuel at the station with the most gas
        reach += maxHeap.top();
        maxHeap.pop();
        stops++;
    }

    return stops;
}


// For Variant 2 -> Reverse DP logic , with Backward iteration

// ORDINARY DP: State = (station index i, current total reach)
// Returns: minimum stops needed from station i..n-1 to reach target
int n;
long long targetDist;
const int INF = 1e9;
// IMPOSSIBLE TO ALLOCATE: `reach` can be up to 10^9 (needs ~2,000 GB RAM!)
// vector<vector<int>> memo(505, vector<int>(1000000001, -1));

int minStopsOrdinary(int i, long long reach, const vector<vector<int>>& stations) {
    // Base case 1: Current fuel already reaches target
    if (reach >= targetDist) return 0;

    // Base case 2: No stations left, still short of target
    if (i >= n) return INF;

    // Choice 1: Not-Pick station i -> move to i + 1 with same reach
    int notPick = minStopsOrdinary(i + 1, reach, stations);

    // Choice 2: Pick station i (only if reachable) -> skip i + 1, jump to i + 2
    int pick = INF;
    if (reach >= stations[i][0]) {
        pick = 1 + minStopsOrdinary(i + 2, reach + stations[i][1], stations);
    }

    return min(notPick, pick);
}


// OPTIMIZED (STATE-FLIPPED) DP: State = (station index i, exact stops k)
// Returns: MAXIMUM total reach achievable using stations 0..i with k non-consecutive stops
int n;
long long startF;
vector<vector<long long>> memo; // Size: 505 x 505 (only ~2 MB!)

long long maxReachFlipped(int i, int k, const vector<vector<int>>& stations) {
    // Base case 1: 0 stops used -> car can always reach `startF` miles
    if (k == 0) return startF;

    // Base case 2: No stations left (i < 0), but still need k > 0 stops -> impossible
    if (i < 0) return -1;

    if (memo[i][k] != -2) return memo[i][k];

    // Choice 1: Not-Pick station i -> best reach from 0..i-1 using k stops
    long long notPick = maxReachFlipped(i - 1, k, stations);

    // Choice 2: Pick station i -> best reach from 0..i-2 (skipping i-1) using k-1 stops
    long long pick = -1;
    long long prevReach = maxReachFlipped(i - 2, k - 1, stations);
    if (prevReach != -1 && prevReach >= stations[i][0]) {
        pick = prevReach + stations[i][1];
    }

    return memo[i][k] = max(notPick, pick);
}

int solveVariantB(long long target, long long startFuel, const vector<vector<int>>& stations) {
    n = stations.size();
    startF = startFuel;
    memo.assign(n, vector<long long>(n + 1, -2));

    // Try k = 0, 1, ..., n stops; the first k that reaches `target` is the minimum
    for (int k = 0; k <= n; ++k) {
        if (maxReachFlipped(n - 1, k, stations) >= target) {
            return k;
        }
    }
    return -1;
}