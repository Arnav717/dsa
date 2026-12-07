#include <bits/stdc++.h>
#include <cassert>
using namespace std;
bool canMake(vector<int>& bloomDay, int day, int m, int k) {
    int run = 0, bouquets = 0;          // run = bloomed flowers in a row
    for (int b : bloomDay) {
        if (b <= day) {
            run++;
            if (run == k) { bouquets++; run = 0; }   // cut one bouquet
        } else {
            run = 0;                    // not bloomed: the row breaks
        }
    }
    return bouquets >= m;
}
int brute(vector<int>& bloomDay, int m, int k) {
    if ((long long)m * k > (long long)bloomDay.size()) return -1;   // m * k can reach 10^11
    int lo = *min_element(bloomDay.begin(), bloomDay.end());
    int hi = *max_element(bloomDay.begin(), bloomDay.end());
    for (int day = lo; day <= hi; day++)
        if (canMake(bloomDay, day, m, k)) return day;
    return -1;
}
int minDays(vector<int>& bloomDay, int m, int k) {
    if ((long long)m * k > (long long)bloomDay.size()) return -1;   // not enough flowers at all
    int lo = *min_element(bloomDay.begin(), bloomDay.end());
    int hi = *max_element(bloomDay.begin(), bloomDay.end());
    int ans = hi;                       // by the last bloom every flower is open
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canMake(bloomDay, mid, m, k)) {
            ans = mid;                  // possible, try an earlier day
            hi = mid - 1;
        } else {
            lo = mid + 1;               // wait longer
        }
    }
    return ans;
}
int main() {
    vector<tuple<vector<int>,int,int,int>> T = {{{1,10,3,10,2},3,1,3},{{1,10,3,10,2},3,2,-1},{{7,7,7,7,12,7,7},2,3,12},{{1000000000,1000000000},1,1,1000000000},{{1,10,2,9,3,8,4,7,5,6},4,2,9},{{5},1,1,5}};
    for (auto& [a,m,k,e] : T) { auto x = a; if (e < 1000) assert(brute(x,m,k)==e); assert(minDays(x,m,k)==e); }
    vector<int> h(100000, 1); assert(minDays(h, 1000000, 100000) == -1);   // m*k = 10^11
    mt19937 rng(1482);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 10; vector<int> v(n); for (auto& y : v) y = 1 + rng() % 20;
        int m = 1 + rng() % 5, k = 1 + rng() % 4; assert(minDays(v,m,k)==brute(v,m,k));
    }
    puts("minimum-number-of-days-to-make-m-bouquets ok");
}
