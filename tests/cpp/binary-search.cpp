#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int search(vector<int>& nums, int target) {
    for (int i = 0; i < nums.size(); i++)
        if (nums[i] == target) return i;
    return -1;
}
}
namespace iter {
int search(vector<int>& nums, int target) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;      // same as (lo + hi) / 2, but cannot overflow
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1;   // target is to the right of mid
        else hi = mid - 1;                      // target is to the left of mid
    }
    return -1;   // lo passed hi: nothing left to search
}
}
namespace rec {
int bs(vector<int>& nums, int lo, int hi, int target) {
    if (lo > hi) return -1;                    // empty range: not here
    int mid = lo + (hi - lo) / 2;
    if (nums[mid] == target) return mid;
    if (nums[mid] < target) return bs(nums, mid + 1, hi, target);
    return bs(nums, lo, mid - 1, target);
}
int search(vector<int>& nums, int target) {
    return bs(nums, 0, (int)nums.size() - 1, target);
}
}
int main() {
    vector<tuple<vector<int>, int, int>> T = {{{-1,0,3,5,9,12},9,4},{{-1,0,3,5,9,12},2,-1},{{5},5,0},{{5},-5,-1},{{3,4,6,7,9,12,16,17},6,2},{{3,4,6,7,9,12,16,17},12,5}};
    for (auto& [a, t, e] : T) { auto x = a; assert(brute::search(x,t)==e); assert(iter::search(x,t)==e); assert(rec::search(x,t)==e); }
    mt19937 rng(704);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12; set<int> s; while (s.size() < n) s.insert((int)(rng() % 41) - 20);
        vector<int> a(s.begin(), s.end()); int t = (int)(rng() % 45) - 22;
        int e = brute::search(a, t); assert(iter::search(a,t)==e); assert(rec::search(a,t)==e);
    }
    puts("binary-search ok");
}
