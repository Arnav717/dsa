#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// brute
vector<int> brute(vector<int>& nums, int target) {
    int n = nums.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (nums[i] + nums[j] == target) return {i, j};
    return {};
}
// optimal
vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> seen;   // value -> index
    for (int i = 0; i < nums.size(); i++) {
        int need = target - nums[i];
        if (seen.count(need))
            return {seen[need], i};
        seen[nums[i]] = i;
    }
    return {};
}
// sort + two pointers (indices kept)
vector<int> twoPointer(vector<int>& nums, int target) {
    int n = nums.size();
    vector<pair<int,int>> v(n);              // {value, original index}
    for (int i = 0; i < n; i++) v[i] = {nums[i], i};
    sort(v.begin(), v.end());
    int l = 0, r = n - 1;
    while (l < r) {
        int sum = v[l].first + v[r].first;
        if (sum == target) return {min(v[l].second, v[r].second), max(v[l].second, v[r].second)};
        if (sum < target) l++;
        else r--;
    }
    return {};
}
int main(){
    vector<tuple<vector<int>,int,vector<int>>> T={{{2,7,11,15},9,{0,1}},{{3,2,4},6,{1,2}},{{3,3},6,{0,1}},{{2,6,5,8,11},14,{1,3}}};
    for(auto&[a,t,e]:T){ auto x=a; assert(brute(x,t)==e); x=a; assert(twoSum(x,t)==e); x=a; assert(twoPointer(x,t)==e);}
    puts("two-sum ok");
}
