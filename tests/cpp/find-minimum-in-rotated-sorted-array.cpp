#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums) {
    int mn = nums[0];
    for (int v : nums) mn = min(mn, v);
    return mn;
}
int findMin(vector<int>& nums) {
    int lo = 0, hi = (int)nums.size() - 1;
    int ans = INT_MAX;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[lo] <= nums[hi]) {          // whole range sorted: nums[lo] is its min
            ans = min(ans, nums[lo]);
            break;
        }
        if (nums[lo] <= nums[mid]) {         // left half sorted: its min is nums[lo]
            ans = min(ans, nums[lo]);
            lo = mid + 1;                    // drop it, the dip is on the right
        } else {                             // right half sorted: its min is nums[mid]
            ans = min(ans, nums[mid]);
            hi = mid - 1;                    // drop it, the dip is on the left
        }
    }
    return ans;
}
int findMinRight(vector<int>& nums) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi])
            lo = mid + 1;     // dip is strictly right of mid
        else
            hi = mid;         // mid is on the low part: min is mid or left of it
    }
    return nums[lo];
}
int noteVersion(vector<int>& nums) {
    int low = 0, high = nums.size() - 1; int lowest = INT_MAX;
    while (low <= high) { int mid = (low + high) / 2;
        if (nums[low] <= nums[mid]) { lowest = min(lowest, nums[low]); low = mid + 1; }
        else { high = mid - 1; lowest = min(lowest, nums[mid]); } }
    return lowest;
}
int main() {
    vector<pair<vector<int>,int>> T = {{{3,4,5,1,2},1},{{4,5,6,7,0,1,2},0},{{11,13,15,17},11},{{1},1},{{2,1},1},{{5,6,7,0,1,2,3,4},0},{{INT_MAX},INT_MAX}};
    for (auto& [a,e] : T) { auto x = a; assert(brute(x)==e && findMin(x)==e && findMinRight(x)==e && noteVersion(x)==e); }
    mt19937 rng(153);
    for (int it = 0; it < 5000; it++) {
        int n = 1 + rng() % 12; set<int> s; while (s.size() < n) s.insert((int)(rng() % 41) - 20);
        vector<int> a(s.begin(), s.end()); rotate(a.begin(), a.begin() + rng() % n, a.end());
        int e = brute(a); assert(findMin(a)==e && findMinRight(a)==e && noteVersion(a)==e);
    }
    puts("find-minimum-in-rotated-sorted-array ok");
}
