#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// 1 if mid^n == m, 0 if mid^n < m, 2 if mid^n > m. Stops as soon as it passes m.
int compare(long long mid, int n, int m) {
    long long p = 1;
    for (int i = 0; i < n; i++) {
        p *= mid;                   // p <= m <= 1e9 before this, so p * mid <= 1e18: fits
        if (p > m) return 2;
    }
    return p == m ? 1 : 0;
}
int nthRootBrute(int n, int m) {
    for (int x = 1; ; x++) {
        int c = compare(x, n, m);
        if (c == 1) return x;       // exact root
        if (c == 2) return -1;      // jumped past m: no integer root
    }
}
int nthRoot(int n, int m) {
    int lo = 1, hi = m;             // the root is never bigger than m itself
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int c = compare(mid, n, m);
        if (c == 1) return mid;
        if (c == 0) lo = mid + 1;   // mid^n too small
        else hi = mid - 1;          // mid^n too big
    }
    return -1;
}
// the note's version: high = n instead of m
int noteVersion(int n, int m) {
    int low = 1, high = n;
    while (low <= high) { int mid = (low + high) / 2; int c = compare(mid, n, m);
        if (c == 1) return mid; else if (c == 0) low = mid + 1; else high = mid - 1; }
    return -1;
}
int main() {
    vector<tuple<int,int,int>> T = {{3,27,3},{4,69,-1},{3,8,2},{2,16,4},{1,14,14},{5,1,1},{30,1000000000,-1},{2,1000000000,-1},{9,1000000000,10},{2,999950884,31622}};
    for (auto [n,m,e] : T) { assert(nthRootBrute(n,m)==e); assert(nthRoot(n,m)==e); }
    assert(noteVersion(2, 16) == -1);   // the bug: should be 4
    mt19937 rng(5);
    for (int it = 0; it < 3000; it++) { int n = 1 + rng() % 6; int m = 1 + rng() % 5000; assert(nthRoot(n,m)==nthRootBrute(n,m)); }
    for (int it = 0; it < 1000; it++) { int n = 1 + rng() % 30; long long x = 1 + rng() % 40, p = 1; bool ok = true; for (int i = 0; i < n; i++) { p *= x; if (p > 1000000000) { ok = false; break; } } if (ok) assert(nthRoot(n, p) == x); }
    puts("nth-root-of-a-number ok");
}
