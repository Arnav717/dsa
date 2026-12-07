#include <bits/stdc++.h>
#include <cassert>
using namespace std;
long long sumAt(vector<int>& nums, int d) {
    long long s = 0;                       // n * max = 5 * 10^10 at d = 1: needs long long
    for (int x : nums) s += x / d + (x % d != 0);   // ceil(x / d), no floats
    return s;
}
int brute(vector<int>& nums, int threshold) {
    int mx = *max_element(nums.begin(), nums.end());
    for (int d = 1; d <= mx; d++)
        if (sumAt(nums, d) <= threshold) return d;
    return mx;
}
int smallestDivisor(vector<int>& nums, int threshold) {
    int lo = 1, hi = *max_element(nums.begin(), nums.end());
    int ans = hi;                          // d = max always works: every term is 1
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (sumAt(nums, mid) <= threshold) {
            ans = mid;                     // fits, try a smaller divisor
            hi = mid - 1;
        } else {
            lo = mid + 1;                  // sum too big, divide by more
        }
    }
    return ans;
}
int main() {
    vector<tuple<vector<int>,int,int>> T = {{{1,2,5,9},6,5},{{44,22,33,11,1},5,44},{{21212,10101,12121},1000000,1},{{1,2,3},6,1},{{2,3,5,7,11},11,3}};
    for (auto& [a,t,e] : T) { auto x = a; assert(brute(x,t)==e); assert(smallestDivisor(x,t)==e); }
    vector<int> big(50000, 1000000); assert(smallestDivisor(big, 1000000) == 50000); assert(sumAt(big, 1) == 50000000000LL);
    mt19937 rng(1283);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 8; vector<int> v(n); for (auto& y : v) y = 1 + rng() % 30;
        int t = n + rng() % 60; assert(smallestDivisor(v,t)==brute(v,t));
    }
    puts("find-the-smallest-divisor-given-a-threshold ok");
}
