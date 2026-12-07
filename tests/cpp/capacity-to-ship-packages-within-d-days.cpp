#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int daysNeeded(vector<int>& weights, int cap) {
    int days = 1, load = 0;
    for (int w : weights) {
        if (load + w > cap) {   // this box doesn't fit today
            days++;             // ship today's load, start a new day
            load = 0;
        }
        load += w;
    }
    return days;
}
int brute(vector<int>& weights, int days) {
    int lo = *max_element(weights.begin(), weights.end());
    int hi = accumulate(weights.begin(), weights.end(), 0);
    for (int cap = lo; cap <= hi; cap++)
        if (daysNeeded(weights, cap) <= days) return cap;
    return hi;
}
int shipWithinDays(vector<int>& weights, int days) {
    int lo = *max_element(weights.begin(), weights.end());   // must lift the heaviest box
    int hi = accumulate(weights.begin(), weights.end(), 0);  // everything in one day
    int ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (daysNeeded(weights, mid) <= days) {
            ans = mid;          // fits in time, try a smaller ship
            hi = mid - 1;
        } else {
            lo = mid + 1;       // too many days, need a bigger ship
        }
    }
    return ans;
}
int main() {
    vector<tuple<vector<int>,int,int>> T = {{{1,2,3,4,5,6,7,8,9,10},5,15},{{3,2,2,4,1,4},3,6},{{1,2,3,1,1},4,3},{{5},1,5},{{1,2,3},1,6},{{1,2,3},3,3}};
    for (auto& [a,d,e] : T) { auto x = a; assert(brute(x,d)==e); assert(shipWithinDays(x,d)==e); }
    vector<int> big(50000, 500); assert(shipWithinDays(big, 1) == 25000000); assert(shipWithinDays(big, 50000) == 500);
    mt19937 rng(1011);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 10; vector<int> v(n); for (auto& y : v) y = 1 + rng() % 20;
        int d = 1 + rng() % n; assert(shipWithinDays(v,d)==brute(v,d));
    }
    puts("capacity-to-ship-packages-within-d-days ok");
}
