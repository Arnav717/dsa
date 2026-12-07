#include <bits/stdc++.h>
#include <cassert>
using namespace std;
pair<int, int> brute(vector<int>& arr, int x) {
    int fl = -1, ce = -1;
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] <= x) fl = i;                  // keeps the last one <= x
        if (arr[i] >= x && ce == -1) ce = i;      // first one >= x
    }
    return {fl, ce};
}
int findFloor(vector<int>& arr, int x) {
    int lo = 0, hi = (int)arr.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] <= x) {
            ans = mid;          // a floor candidate, look for a bigger one
            lo = mid + 1;
        } else {
            hi = mid - 1;       // too big to be a floor
        }
    }
    return ans;
}
int findCeil(vector<int>& arr, int x) {
    int lo = 0, hi = (int)arr.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] >= x) {
            ans = mid;          // a ceil candidate, look for a smaller one
            hi = mid - 1;
        } else {
            lo = mid + 1;       // too small to be a ceil
        }
    }
    return ans;
}
pair<int, int> stlFloorCeil(vector<int>& arr, int x) {
    int ub = upper_bound(arr.begin(), arr.end(), x) - arr.begin();
    int lb = lower_bound(arr.begin(), arr.end(), x) - arr.begin();
    int fl = ub - 1;                              // last index with arr[i] <= x, or -1
    int ce = lb < arr.size() ? lb : -1;           // first index with arr[i] >= x, or -1
    return {fl, ce};
}
int main() {
    vector<int> a = {3, 4, 4, 7, 8, 10};
    vector<tuple<int,int,int>> T = {{5,2,3},{8,4,4},{4,2,1},{2,-1,0},{11,5,-1},{10,5,5}};
    for (auto [x, f, c] : T) {
        assert(brute(a,x)==make_pair(f,c)); assert(findFloor(a,x)==f); assert(findCeil(a,x)==c); assert(stlFloorCeil(a,x)==make_pair(f,c));
    }
    vector<int> g = {1, 2, 8, 10, 10, 12, 19}; assert(findFloor(g, 5) == 1 && findCeil(g, 5) == 2);
    mt19937 rng(7);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 12; vector<int> v(n); for (auto& y : v) y = rng() % 15; sort(v.begin(), v.end());
        int x = (int)(rng() % 18) - 1; auto b = brute(v, x);
        assert(findFloor(v,x)==b.first && findCeil(v,x)==b.second && stlFloorCeil(v,x)==b);
    }
    puts("floor-and-ceil-in-a-sorted-array ok");
}
