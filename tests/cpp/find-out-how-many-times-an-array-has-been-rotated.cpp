#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& arr) {
    int idx = 0;
    for (int i = 1; i < arr.size(); i++)
        if (arr[i] < arr[idx]) idx = i;
    return idx;          // index of the smallest = number of rotations
}
int findKRotation(vector<int>& arr) {
    int lo = 0, hi = (int)arr.size() - 1;
    int ans = INT_MAX, idx = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[lo] <= arr[hi]) {               // sorted range: arr[lo] is its min
            if (arr[lo] < ans) { ans = arr[lo]; idx = lo; }
            break;
        }
        if (arr[lo] <= arr[mid]) {              // left half sorted
            if (arr[lo] < ans) { ans = arr[lo]; idx = lo; }
            lo = mid + 1;
        } else {                                // right half sorted
            if (arr[mid] < ans) { ans = arr[mid]; idx = mid; }
            hi = mid - 1;
        }
    }
    return idx;
}
int findKRotationShort(vector<int>& arr) {
    int lo = 0, hi = (int)arr.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] > arr[hi]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}
int main() {
    vector<pair<vector<int>,int>> T = {{{5,1,2,3,4},1},{{1,2,3,4,5},0},{{3,4,5,1,2},3},{{4,5,6,7,0,1,2,3},4},{{7},0},{{2,1},1}};
    for (auto& [a,e] : T) { auto x = a; assert(brute(x)==e && findKRotation(x)==e && findKRotationShort(x)==e); }
    mt19937 rng(99);
    for (int it = 0; it < 5000; it++) {
        int n = 1 + rng() % 12; set<int> s; while (s.size() < n) s.insert((int)(rng() % 41) - 20);
        vector<int> a(s.begin(), s.end()); int k = rng() % n; rotate(a.begin(), a.begin() + (n - k) % n, a.end());
        assert(brute(a)==k && findKRotation(a)==k && findKRotationShort(a)==k);
    }
    puts("find-out-how-many-times-an-array-has-been-rotated ok");
}
