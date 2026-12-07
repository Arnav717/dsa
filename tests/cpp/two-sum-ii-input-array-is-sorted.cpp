#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
vector<int> twoSum(vector<int>& numbers, int target) {
    int n = numbers.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (numbers[i] + numbers[j] == target) return {i + 1, j + 1};
    return {};
}
}  // namespace a1
namespace a2 {
vector<int> twoSum(vector<int>& numbers, int target) {
    int n = numbers.size();
    for (int i = 0; i < n; i++) {
        int need = target - numbers[i];
        int lo = i + 1, hi = n - 1;            // search only right of i
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (numbers[mid] == need) return {i + 1, mid + 1};
            if (numbers[mid] < need) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return {};
}
}  // namespace a2
namespace a3 {
vector<int> twoSum(vector<int>& numbers, int target) {
    int l = 0, r = numbers.size() - 1;
    while (l < r) {
        int sum = numbers[l] + numbers[r];
        if (sum == target) return {l + 1, r + 1};   // 1-indexed
        if (sum < target) l++;                     // need bigger: drop the smallest
        else r--;                                  // need smaller: drop the largest
    }
    return {};
}
}  // namespace a3
int main() {
    mt19937 rng(167);
    vector<tuple<vector<int>,int,vector<int>>> T = {{{2,7,11,15},9,{1,2}}, {{2,3,4},6,{1,3}}, {{-1,0},-1,{1,2}},
                                                   {{1,3,4,6,8,11},10,{3,4}}, {{3,3},6,{1,2}}};
    for (auto& [a, t, e] : T) {
        auto x = a; assert(a1::twoSum(x, t) == e);
        x = a; assert(a2::twoSum(x, t) == e);
        x = a; assert(a3::twoSum(x, t) == e);
    }
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 10 + 2;
        vector<int> a(n);
        for (auto& v : a) v = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end());
        int t = (int)(rng() % 41) - 20;
        auto ok = [&](vector<int> r) {
            if (r.empty()) return true;
            return r.size() == 2 && r[0] < r[1] && r[0] >= 1 && r[1] <= n && a[r[0]-1] + a[r[1]-1] == t;
        };
        auto b = a1::twoSum(a, t), c = a2::twoSum(a, t), d = a3::twoSum(a, t);
        assert(ok(b) && ok(c) && ok(d));
        assert(b.empty() == c.empty() && b.empty() == d.empty());
    }
    puts("two-sum-ii-input-array-is-sorted ok");
}
