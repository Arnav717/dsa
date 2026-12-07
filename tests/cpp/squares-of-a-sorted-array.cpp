#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
vector<int> sortedSquares(vector<int>& nums) {
    for (int& x : nums) x = x * x;
    sort(nums.begin(), nums.end());
    return nums;
}
}  // namespace a1
namespace a2 {
vector<int> sortedSquares(vector<int>& nums) {
    vector<int> neg, pos;
    for (int x : nums) {
        if (x < 0) neg.push_back(x);
        else pos.push_back(x);
    }
    vector<int> res;
    int m = neg.size() - 1, p = 0;          // m walks neg backwards: -1 before -4
    while (m >= 0 && p < pos.size()) {
        if (neg[m] * neg[m] <= pos[p] * pos[p]) { res.push_back(neg[m] * neg[m]); m--; }
        else { res.push_back(pos[p] * pos[p]); p++; }
    }
    while (m >= 0) { res.push_back(neg[m] * neg[m]); m--; }
    while (p < pos.size()) { res.push_back(pos[p] * pos[p]); p++; }
    return res;
}
}  // namespace a2
namespace a3 {
vector<int> sortedSquares(vector<int>& nums) {
    int n = nums.size();
    vector<int> res(n);
    int l = 0, r = n - 1;
    for (int k = n - 1; k >= 0; k--) {         // fill from the biggest square down
        if (abs(nums[l]) > abs(nums[r])) {
            res[k] = nums[l] * nums[l];
            l++;
        } else {
            res[k] = nums[r] * nums[r];
            r--;
        }
    }
    return res;
}
}  // namespace a3
int main() {
    mt19937 rng(977);
    vector<pair<vector<int>,vector<int>>> T = {{{-4,-1,0,3,10},{0,1,9,16,100}}, {{-7,-3,2,3,11},{4,9,9,49,121}},
                                               {{1,2,3},{1,4,9}}, {{-5,-3,-1},{1,9,25}}, {{-10000,10000},{100000000,100000000}}};
    for (auto& [a, e] : T) {
        auto x = a; assert(a1::sortedSquares(x) == e);
        x = a; assert(a2::sortedSquares(x) == e);
        x = a; assert(a3::sortedSquares(x) == e);
    }
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12 + 1;
        vector<int> a(n);
        for (auto& v : a) v = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end());
        auto x = a; auto want = a1::sortedSquares(x);
        x = a; assert(a2::sortedSquares(x) == want);
        x = a; assert(a3::sortedSquares(x) == want);
    }
    puts("squares-of-a-sorted-array ok");
}
