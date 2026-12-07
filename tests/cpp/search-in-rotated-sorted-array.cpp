#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums, int target) {
    for (int i = 0; i < nums.size(); i++)
        if (nums[i] == target) return i;
    return -1;
}
namespace pivot {
int bs(vector<int>& nums, int lo, int hi, int target) {
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}
int search(vector<int>& nums, int target) {
    int n = nums.size(), lo = 0, hi = n - 1;
    while (lo < hi) {                        // find index of the minimum
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else hi = mid;
    }
    int p = lo;                              // [0, p-1] and [p, n-1] are both sorted
    int left = bs(nums, 0, p - 1, target);
    if (left != -1) return left;
    return bs(nums, p, n - 1, target);
}
}
int search(vector<int>& nums, int target) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] <= nums[mid]) {                        // left half [lo..mid] is sorted
            if (nums[lo] <= target && target < nums[mid])
                hi = mid - 1;                               // target inside it
            else
                lo = mid + 1;                               // target in the other half
        } else {                                            // right half [mid..hi] is sorted
            if (nums[mid] < target && target <= nums[hi])
                lo = mid + 1;                               // target inside it
            else
                hi = mid - 1;
        }
    }
    return -1;
}
int main() {
    vector<tuple<vector<int>,int,int>> T = {{{4,5,6,7,0,1,2},0,4},{{4,5,6,7,0,1,2},3,-1},{{1},0,-1},{{5,6,0,1,2,3,4},0,2},{{3,1},1,1},{{1,3},3,1},{{7,8,9,1,2,3,4,5,6},8,1}};
    for (auto& [a,t,e] : T) { auto x = a; assert(brute(x,t)==e && pivot::search(x,t)==e && search(x,t)==e); }
    mt19937 rng(33);
    for (int it = 0; it < 5000; it++) {
        int n = 1 + rng() % 12; set<int> s; while (s.size() < n) s.insert((int)(rng() % 41) - 20);
        vector<int> a(s.begin(), s.end()); rotate(a.begin(), a.begin() + rng() % n, a.end());
        int t = (int)(rng() % 45) - 22; int e = brute(a, t);
        assert(search(a,t)==e && pivot::search(a,t)==e);
    }
    puts("search-in-rotated-sorted-array ok");
}
