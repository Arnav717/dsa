#include <bits/stdc++.h>
#include <cassert>
using namespace std;
vector<int> brute(vector<int>& nums, int target) {
    int first = -1, last = -1;
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] == target) {
            if (first == -1) first = i;
            last = i;
        }
    }
    return {first, last};
}
namespace bounds {
int lowerBound(vector<int>& nums, int x) {
    int lo = 0, hi = (int)nums.size() - 1, ans = nums.size();
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] >= x) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    return ans;
}
int upperBound(vector<int>& nums, int x) {
    int lo = 0, hi = (int)nums.size() - 1, ans = nums.size();
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > x) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    return ans;
}
vector<int> searchRange(vector<int>& nums, int target) {
    int lb = lowerBound(nums, target);
    if (lb == nums.size() || nums[lb] != target) return {-1, -1};   // target absent
    return {lb, upperBound(nums, target) - 1};
}
}
int findBound(vector<int>& nums, int target, bool first) {
    int lo = 0, hi = (int)nums.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) {
            ans = mid;                  // found one, but maybe not the edge
            if (first) hi = mid - 1;    // keep looking left
            else lo = mid + 1;          // keep looking right
        } else if (nums[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}
vector<int> searchRange(vector<int>& nums, int target) {
    int first = findBound(nums, target, true);
    if (first == -1) return {-1, -1};
    return {first, findBound(nums, target, false)};
}
int main() {
    vector<tuple<vector<int>,int,vector<int>>> T = {{{5,7,7,8,8,10},8,{3,4}},{{5,7,7,8,8,10},6,{-1,-1}},{{},0,{-1,-1}},{{2,4,6,8,8,8,11,13},8,{3,5}},{{1},1,{0,0}},{{2,2,2},2,{0,2}}};
    for (auto& [a,t,e] : T) { auto x = a; assert(brute(x,t)==e); assert(bounds::searchRange(x,t)==e); assert(searchRange(x,t)==e); }
    mt19937 rng(34);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12; vector<int> v(n); for (auto& y : v) y = rng() % 6; sort(v.begin(), v.end());
        int t = (int)(rng() % 8) - 1; auto b = brute(v, t);
        assert(searchRange(v,t)==b && bounds::searchRange(v,t)==b);
    }
    puts("find-first-and-last-position-of-element-in-sorted-array ok");
}
