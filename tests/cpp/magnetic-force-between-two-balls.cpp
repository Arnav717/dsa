#include <bits/stdc++.h>
#include <cassert>
using namespace std;
bool canPlace(vector<int>& pos, int m, int dist) {
    int balls = 1, last = pos[0];       // first ball always goes in the first basket
    for (int i = 1; i < (int)pos.size(); i++) {
        if (pos[i] - last >= dist) {    // far enough from the previous ball
            balls++;
            last = pos[i];
            if (balls == m) return true;
        }
    }
    return false;
}
int brute(vector<int>& position, int m) {
    sort(position.begin(), position.end());
    int best = 0;
    for (int d = 1; d <= position.back() - position[0]; d++) {
        if (canPlace(position, m, d)) best = d;
        else break;                     // once a gap fails, every bigger gap fails
    }
    return best;
}
int maxDistance(vector<int>& position, int m) {
    sort(position.begin(), position.end());
    int lo = 1, hi = position.back() - position[0];   // fits in int: at most 10^9 - 1
    int ans = 1;                        // gap 1 always works (positions are distinct)
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canPlace(position, m, mid)) {
            ans = mid;                  // works, try a bigger gap
            lo = mid + 1;
        } else {
            hi = mid - 1;               // too greedy, shrink the gap
        }
    }
    return ans;
}
int main() {
    vector<tuple<vector<int>,int,int>> T = {{{1,2,3,4,7},3,3},{{5,4,3,2,1,1000000000},2,999999999},{{1,2,8,12,17},3,7},{{12,1,17,8,2},3,7},{{1,2},2,1},{{1,2,4,8,9},3,3}};
    for (auto& [a,m,e] : T) { auto x = a; auto y = a; if (e < 1000) assert(brute(x,m)==e); assert(maxDistance(y,m)==e); }
    mt19937 rng(1552);
    for (int it = 0; it < 3000; it++) {
        int n = 2 + rng() % 9; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 40);
        vector<int> v(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng); auto w = v;
        int m = 2 + rng() % (n - 1); assert(maxDistance(v,m)==brute(w,m));
    }
    puts("magnetic-force-between-two-balls ok");
}
