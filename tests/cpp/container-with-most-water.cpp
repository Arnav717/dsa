#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
int maxArea(vector<int>& height) {
    int n = height.size(), best = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            best = max(best, min(height[i], height[j]) * (j - i));
    return best;
}
}  // namespace a1
namespace a2 {
int maxArea(vector<int>& height) {
    int l = 0, r = height.size() - 1, best = 0;
    while (l < r) {
        int area = min(height[l], height[r]) * (r - l);
        best = max(best, area);
        if (height[l] < height[r]) l++;   // shorter line limits the water: move it
        else r--;
    }
    return best;
}
}  // namespace a2
int moveTaller(vector<int>& h) {
    int l = 0, r = h.size() - 1, best = 0;
    while (l < r) {
        best = max(best, min(h[l], h[r]) * (r - l));
        if (h[l] > h[r]) l++; else r--;
    }
    return best;
}
int main() {
    mt19937 rng(11);
    vector<pair<vector<int>,int>> T = {{{1,8,6,2,5,4,8,3,7},49}, {{1,1},1}, {{4,3,2,1,4},16}, {{0,0},0}};
    for (auto& [a, e] : T) { auto x = a; assert(a1::maxArea(x) == e); x = a; assert(a2::maxArea(x) == e); }
    vector<int> ex = {1,8,6,2,5,4,8,3,7}; assert(moveTaller(ex) == 8);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12 + 2;
        vector<int> a(n);
        for (auto& v : a) v = rng() % 11;
        assert(a1::maxArea(a) == a2::maxArea(a));
    }
    puts("container-with-most-water ok");
}
