#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int BAD; long long CALLS;
bool isBadVersion(int v) { CALLS++; return v >= BAD; }
int brute(int n) {
    for (int v = 1; v <= n; v++)
        if (isBadVersion(v)) return v;
    return n;
}
int firstBadVersion(int n) {
    int lo = 1, hi = n;                 // the answer is always somewhere in [lo, hi]
    while (lo < hi) {                   // stop when one version is left
        int mid = lo + (hi - lo) / 2;   // (lo + hi) overflows when n is near 2^31
        if (isBadVersion(mid))
            hi = mid;                   // mid is bad: answer is mid or earlier, keep mid
        else
            lo = mid + 1;               // mid is good: answer is after mid
    }
    return lo;                          // lo == hi: the first bad version
}
int main() {
    BAD = 4; assert(brute(5) == 4); assert(firstBadVersion(5) == 4);
    BAD = 1; assert(brute(1) == 1); assert(firstBadVersion(1) == 1);
    BAD = 6; assert(firstBadVersion(8) == 6);
    BAD = INT_MAX; CALLS = 0; assert(firstBadVersion(INT_MAX) == INT_MAX); assert(CALLS <= 32);
    BAD = INT_MAX - 1; assert(firstBadVersion(INT_MAX) == INT_MAX - 1);
    BAD = 1; assert(firstBadVersion(INT_MAX) == 1);
    mt19937 rng(278);
    for (int it = 0; it < 3000; it++) { int n = 1 + rng() % 200; BAD = 1 + rng() % n; assert(firstBadVersion(n) == brute(n)); }
    puts("first-bad-version ok");
}
