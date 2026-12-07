#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums, int target) {
    for (int i = 0; i < nums.size(); i++)
        if (nums[i] >= target) return i;
    return nums.size();
}
int searchInsert(vector<int>& nums, int target) {
    int lo = 0, hi = (int)nums.size() - 1;
    int ans = nums.size();             // bigger than everything: insert at the end
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] >= target) {
            ans = mid;                 // target fits here or earlier
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}
int main() {
    vector<tuple<vector<int>,int,int>> T = {{{1,3,5,6},5,2},{{1,3,5,6},2,1},{{1,3,5,6},7,4},{{1,3,5,6},0,0},{{1},1,0},{{1,3,5,6,8,10},7,4}};
    for (auto& [a,t,e] : T) { auto x = a; assert(brute(x,t)==e); assert(searchInsert(x,t)==e); }
    mt19937 rng(35);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 12; set<int> s; while (s.size() < n) s.insert((int)(rng() % 41) - 20);
        vector<int> a(s.begin(), s.end()); int t = (int)(rng() % 45) - 22;
        assert(searchInsert(a,t)==brute(a,t));
    }
    puts("search-insert-position ok");
}
