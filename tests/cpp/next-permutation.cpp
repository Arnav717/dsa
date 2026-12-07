#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
void build(vector<int>& nums, vector<bool>& used, vector<int>& cur, set<vector<int>>& all) {
    if (cur.size() == nums.size()) { all.insert(cur); return; }
    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;
        used[i] = true; cur.push_back(nums[i]);
        build(nums, used, cur, all);
        used[i] = false; cur.pop_back();
    }
}
void nextPermutation(vector<int>& nums) {
    set<vector<int>> all;                    // every arrangement, sorted, no repeats
    vector<bool> used(nums.size(), false);
    vector<int> cur;
    build(nums, used, cur, all);
    auto it = all.find(nums);                // where are we now?
    ++it;
    nums = (it == all.end()) ? *all.begin() : *it;   // next one, or wrap to the first
}
}
namespace better {
void nextPermutation(vector<int>& nums) {
    next_permutation(nums.begin(), nums.end());   // wraps to sorted order by itself
}
}
namespace optimal {
void nextPermutation(vector<int>& nums) {
    int n = nums.size(), ind = -1;
    for (int i = n - 2; i >= 0; i--) {       // 1. break point from the right
        if (nums[i] < nums[i + 1]) { ind = i; break; }
    }
    if (ind == -1) {                         // fully descending: last permutation
        reverse(nums.begin(), nums.end());
        return;
    }
    for (int i = n - 1; i > ind; i--) {      // 2. smallest bigger value on the right
        if (nums[i] > nums[ind]) { swap(nums[i], nums[ind]); break; }
    }
    reverse(nums.begin() + ind + 1, nums.end());   // 3. make the suffix smallest
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{1, 2, 3}, {1, 3, 2}}, {{3, 2, 1}, {1, 2, 3}}, {{1, 1, 5}, {1, 5, 1}}, {{3, 1, 2}, {3, 2, 1}}, {{1, 2, 4, 5, 3}, {1, 2, 5, 3, 4}}, {{2, 1, 5, 4, 3, 0, 0}, {2, 3, 0, 0, 1, 4, 5}}, {{1}, {1}}, {{1, 5, 1}, {5, 1, 1}}};
    for (auto& [a, e] : T) { auto x = a; brute::nextPermutation(x); assert(x == e); x = a; better::nextPermutation(x); assert(x == e); x = a; optimal::nextPermutation(x); assert(x == e); }
    mt19937 rng(16);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 6 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 4;
        auto x = a, y = a, z = a; brute::nextPermutation(x); better::nextPermutation(y); optimal::nextPermutation(z);
        assert(x == y && y == z);
    }
    puts("next-permutation ok");
}
