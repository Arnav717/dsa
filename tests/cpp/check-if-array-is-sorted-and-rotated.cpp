#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace plain {
bool isSorted(vector<int>& a) {
    for (int i = 1; i < a.size(); i++)
        if (a[i] < a[i - 1]) return false;   // a step down breaks the order
    return true;
}
}
namespace brute {
bool check(vector<int>& nums) {
    int n = nums.size();
    for (int r = 0; r < n; r++) {            // try every starting point
        bool ok = true;
        for (int i = 1; i < n && ok; i++)
            if (nums[(r + i) % n] < nums[(r + i - 1) % n]) ok = false;
        if (ok) return true;
    }
    return false;
}
}
namespace optimal {
bool check(vector<int>& nums) {
    int n = nums.size(), drops = 0;
    for (int i = 0; i < n; i++)
        if (nums[i] > nums[(i + 1) % n])     // compare with next, wrapping around
            drops++;
    return drops <= 1;
}
}
int main() {
    vector<pair<vector<int>, bool>> T = {{{3, 4, 5, 1, 2}, true}, {{2, 1, 3, 4}, false}, {{1, 2, 3}, true}, {{1, 1, 1}, true}, {{1}, true}, {{2, 1}, true}, {{6, 10, 6}, true}, {{3, 4, 5, 1, 2, 3}, true}, {{3, 4, 5, 1, 2, 4}, false}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::check(x) == e); x = a; assert(optimal::check(x) == e); }
    vector<int> s1 = {1, 2, 2, 5}, s2 = {1, 3, 2}, s3 = {};
    assert(plain::isSorted(s1) && !plain::isSorted(s2) && plain::isSorted(s3));
    mt19937 rng(3);
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 7 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 4;
        if (rng() % 2) { sort(a.begin(), a.end()); rotate(a.begin(), a.begin() + rng() % n, a.end()); }
        auto x = a, y = a; assert(brute::check(x) == optimal::check(y));
        auto z = a; assert(plain::isSorted(z) == is_sorted(a.begin(), a.end()));
    }
    puts("check-if-array-is-sorted-and-rotated ok");
}
