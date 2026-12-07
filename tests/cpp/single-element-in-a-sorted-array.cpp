#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums) {
    for (int i = 0; i + 1 < nums.size(); i += 2)
        if (nums[i] != nums[i + 1]) return nums[i];   // pair broken: nums[i] is alone
    return nums.back();                               // every pair matched: last one
}
int better(vector<int>& nums) {
    int x = 0;
    for (int v : nums) x ^= v;     // a ^ a = 0, so pairs cancel out
    return x;
}
int singleNonDuplicate(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    if (nums[0] != nums[1]) return nums[0];              // single at the very start
    if (nums[n - 1] != nums[n - 2]) return nums[n - 1];  // single at the very end
    int lo = 1, hi = n - 2;            // now mid - 1 and mid + 1 are always valid
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] != nums[mid - 1] && nums[mid] != nums[mid + 1])
            return nums[mid];
        // pairs still start at even indexes here, so the single is to the right
        if ((mid % 2 == 1 && nums[mid] == nums[mid - 1]) ||
            (mid % 2 == 0 && nums[mid] == nums[mid + 1]))
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return -1;   // never reached on valid input
}
// my original note's version, with .at() to catch any out-of-range read
int noteVersion(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    if (nums[0] != nums[1]) return nums[0];
    if (nums[n-1] != nums[n-2]) return nums[n-1];
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (high + low) / 2;
        if (nums.at(mid) != nums.at(mid-1) && nums.at(mid) != nums.at(mid+1)) return nums[mid];
        else if ((mid%2==1 && nums.at(mid)==nums.at(mid-1)) || (mid%2==0 && nums.at(mid)==nums.at(mid+1))) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}
int main() {
    vector<pair<vector<int>,int>> T = {{{1,1,2,3,3,4,4,8,8},2},{{3,3,7,7,10,11,11},10},{{1},1},{{1,1,2,2,3,4,4,5,5},3},{{1,1,2,2,3,3,4,5,5},4},{{2,3,3},2},{{1,1,2},2}};
    for (auto& [a,e] : T) { auto x = a; assert(brute(x)==e && better(x)==e && singleNonDuplicate(x)==e && noteVersion(x)==e); }
    mt19937 rng(540);
    for (int it = 0; it < 5000; it++) {
        int k = rng() % 7; set<int> s; while (s.size() < k + 1) s.insert(rng() % 50);
        vector<int> vals(s.begin(), s.end()); int single = vals[rng() % vals.size()]; vector<int> v;
        for (int y : vals) { v.push_back(y); if (y != single) v.push_back(y); }
        assert(singleNonDuplicate(v)==single && brute(v)==single && better(v)==single && noteVersion(v)==single);
    }
    puts("single-element-in-a-sorted-array ok");
}
