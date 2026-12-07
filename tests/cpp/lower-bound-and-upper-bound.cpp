#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int lowerBound(vector<int>& arr, int x) {
    for (int i = 0; i < arr.size(); i++)
        if (arr[i] >= x) return i;
    return arr.size();
}
int upperBound(vector<int>& arr, int x) {
    for (int i = 0; i < arr.size(); i++)
        if (arr[i] > x) return i;
    return arr.size();
}
}
namespace opt {
int lowerBound(vector<int>& arr, int x) {
    int lo = 0, hi = (int)arr.size() - 1;
    int ans = arr.size();              // if nothing is >= x, answer is n
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] >= x) {
            ans = mid;                 // mid could be the answer
            hi = mid - 1;              // look for an earlier one
        } else {
            lo = mid + 1;              // arr[mid] too small, go right
        }
    }
    return ans;
}
int upperBound(vector<int>& arr, int x) {
    int lo = 0, hi = (int)arr.size() - 1;
    int ans = arr.size();
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] > x) {            // the only change: > instead of >=
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}
}
namespace stl {
int lowerBound(vector<int>& arr, int x) {
    return lower_bound(arr.begin(), arr.end(), x) - arr.begin();
}
int upperBound(vector<int>& arr, int x) {
    return upper_bound(arr.begin(), arr.end(), x) - arr.begin();
}
}
int main() {
    vector<int> a = {1, 2, 2, 3, 3, 3, 7};
    vector<tuple<int,int,int>> T = {{3,3,6},{2,1,3},{0,0,0},{7,6,7},{9,7,7},{5,6,6}};
    for (auto [x, lb, ub] : T) {
        assert(brute::lowerBound(a,x)==lb && opt::lowerBound(a,x)==lb && stl::lowerBound(a,x)==lb);
        assert(brute::upperBound(a,x)==ub && opt::upperBound(a,x)==ub && stl::upperBound(a,x)==ub);
    }
    vector<int> b = {3, 5, 8, 15, 19}; assert(opt::lowerBound(b, 9) == 3); assert(opt::upperBound(b, 8) == 3);
    vector<int> e; assert(opt::lowerBound(e, 1) == 0 && opt::upperBound(e, 1) == 0);
    mt19937 rng(42);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12; vector<int> v(n); for (auto& y : v) y = rng() % 10; sort(v.begin(), v.end());
        int x = (int)(rng() % 12) - 1;
        assert(opt::lowerBound(v,x)==brute::lowerBound(v,x) && stl::lowerBound(v,x)==brute::lowerBound(v,x));
        assert(opt::upperBound(v,x)==brute::upperBound(v,x) && stl::upperBound(v,x)==brute::upperBound(v,x));
    }
    puts("lower-bound-and-upper-bound ok");
}
