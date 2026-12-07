#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
vector<vector<int>> threeSum(vector<int>& nums) {
    int n = nums.size();
    set<vector<int>> found;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++)
                if (nums[i] + nums[j] + nums[k] == 0) {
                    vector<int> t = {nums[i], nums[j], nums[k]};
                    sort(t.begin(), t.end());          // same triplet, same order
                    found.insert(t);
                }
    return vector<vector<int>>(found.begin(), found.end());
}
}  // namespace a1
namespace a2 {
vector<vector<int>> threeSum(vector<int>& nums) {
    int n = nums.size();
    set<vector<int>> found;
    for (int i = 0; i < n; i++) {
        unordered_set<int> seen;                    // values strictly between i and j
        for (int j = i + 1; j < n; j++) {
            int third = -(nums[i] + nums[j]);
            if (seen.count(third)) {
                vector<int> t = {nums[i], nums[j], third};
                sort(t.begin(), t.end());
                found.insert(t);
            }
            seen.insert(nums[j]);
        }
    }
    return vector<vector<int>>(found.begin(), found.end());
}
}  // namespace a2
namespace a3 {
vector<vector<int>> threeSum(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    vector<vector<int>> res;
    for (int i = 0; i + 2 < n; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;   // same first number as before
        if (nums[i] > 0) break;                          // smallest is positive: no more zeros
        int l = i + 1, r = n - 1;
        while (l < r) {
            int sum = nums[i] + nums[l] + nums[r];
            if (sum < 0) l++;
            else if (sum > 0) r--;
            else {
                res.push_back({nums[i], nums[l], nums[r]});
                l++;
                r--;
                while (l < r && nums[l] == nums[l - 1]) l++;   // skip duplicate l
                while (l < r && nums[r] == nums[r + 1]) r--;   // skip duplicate r
            }
        }
    }
    return res;
}
}  // namespace a3
vector<vector<int>> norm(vector<vector<int>> v) { for (auto& t : v) sort(t.begin(), t.end()); sort(v.begin(), v.end()); return v; }
// look-ahead duplicate skip, warned about on the page
vector<vector<int>> lookAhead(vector<int> nums) {
    sort(nums.begin(), nums.end());
    int n = nums.size(); vector<vector<int>> res;
    for (int i = 0; i + 2 < n; i++) {
        if (i + 1 < n && nums[i] == nums[i + 1]) continue;
        int l = i + 1, r = n - 1;
        while (l < r) { int s = nums[i] + nums[l] + nums[r];
            if (s < 0) l++; else if (s > 0) r--; else { res.push_back({nums[i], nums[l], nums[r]}); l++; r--;
                while (l < r && nums[l] == nums[l-1]) l++;
                while (l < r && nums[r] == nums[r+1]) r--; } }
    }
    return res;
}
int main() {
    mt19937 rng(15);
    vector<pair<vector<int>,vector<vector<int>>>> T = {{{-1,0,1,2,-1,-4},{{-1,-1,2},{-1,0,1}}}, {{0,1,1},{}}, {{0,0,0},{{0,0,0}}},
                                                       {{0,0,0,0},{{0,0,0}}}, {{-1,-1,2},{{-1,-1,2}}}};
    for (auto& [a, e] : T) {
        auto x = a; assert(norm(a1::threeSum(x)) == norm(e));
        x = a; assert(norm(a2::threeSum(x)) == norm(e));
        x = a; assert(a3::threeSum(x) == e);
    }
    assert(lookAhead({-1,-1,2}).empty());
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 10 + 3;
        vector<int> a(n);
        for (auto& v : a) v = (int)(rng() % 11) - 5;
        auto x = a; auto want = norm(a1::threeSum(x));
        x = a; assert(norm(a2::threeSum(x)) == want);
        x = a; auto got = a3::threeSum(x); assert(norm(got) == want && got.size() == want.size());
    }
    puts("3sum ok");
}
