#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(int x) {
    long long i = 0;
    while ((i + 1) * (i + 1) <= x) i++;   // long long: (i+1)^2 can pass INT_MAX
    return i;
}
int mySqrt(int x) {
    int lo = 1, hi = x, ans = 0;          // ans = 0 covers x = 0
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;     // (lo + hi) overflows int when x is near 2^31
        if ((long long)mid * mid <= x) {  // mid * mid in int overflows for mid > 46340
            ans = mid;                    // mid fits, try bigger
            lo = mid + 1;
        } else {
            hi = mid - 1;                 // mid too big
        }
    }
    return ans;
}
int main() {
    vector<pair<int,int>> T = {{4,2},{8,2},{0,0},{1,1},{2,1},{15,3},{16,4},{28,5},{2147395599,46339},{INT_MAX,46340}};
    for (auto [x,e] : T) { assert(brute(x)==e); assert(mySqrt(x)==e); }
    mt19937 rng(69);
    for (int it = 0; it < 3000; it++) { int x = rng() % 100000; assert(mySqrt(x)==brute(x)); }
    for (int it = 0; it < 1000; it++) { int x = rng() % INT_MAX; long long r = mySqrt(x); assert(r*r <= x && (r+1)*(r+1) > x); }
    puts("sqrtx ok");
}
