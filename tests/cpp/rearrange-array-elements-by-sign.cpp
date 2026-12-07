#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
vector<int> rearrangeArray(vector<int>& nums) {
    vector<int> pos, neg;
    for (int x : nums) (x > 0 ? pos : neg).push_back(x);   // split, order kept
    for (int i = 0; i < pos.size(); i++) {
        nums[2 * i] = pos[i];                // even slots: positives
        nums[2 * i + 1] = neg[i];            // odd slots: negatives
    }
    return nums;
}
}
namespace optimal {
vector<int> rearrangeArray(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n);
    int pos = 0, neg = 1;                    // next even / next odd slot
    for (int x : nums) {
        if (x > 0) { ans[pos] = x; pos += 2; }
        else       { ans[neg] = x; neg += 2; }
    }
    return ans;
}
}
namespace unequal {
vector<int> rearrangeUnequal(vector<int>& nums) {
    vector<int> pos, neg;
    for (int x : nums) (x > 0 ? pos : neg).push_back(x);
    int pairs = min(pos.size(), neg.size()), k = 0;
    for (int i = 0; i < pairs; i++) {        // alternate while both have items
        nums[k++] = pos[i];
        nums[k++] = neg[i];
    }
    for (int i = pairs; i < pos.size(); i++) nums[k++] = pos[i];   // leftovers
    for (int i = pairs; i < neg.size(); i++) nums[k++] = neg[i];
    return nums;
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{3, 1, -2, -5, 2, -4}, {3, -2, 1, -5, 2, -4}}, {{-1, 1}, {1, -1}}, {{-3, -1, 2, 4}, {2, -3, 4, -1}}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::rearrangeArray(x) == e); x = a; assert(optimal::rearrangeArray(x) == e); x = a; assert(unequal::rearrangeUnequal(x) == e); }
    vector<int> u = {-1, 2, 3, 4, -3, 1}; assert((unequal::rearrangeUnequal(u) == vector<int>{2, -1, 3, -3, 4, 1}));
    vector<int> u2 = {-1, -2, 5, -3}; assert((unequal::rearrangeUnequal(u2) == vector<int>{5, -1, -2, -3}));
    mt19937 rng(15);
    for (int t = 0; t < 2000; t++) {
        int h = rng() % 6 + 1; vector<int> a; for (int i = 0; i < h; i++) { a.push_back(rng() % 9 + 1); a.push_back(-(int)(rng() % 9 + 1)); }
        shuffle(a.begin(), a.end(), rng);
        auto x = a, y = a, z = a; auto r1 = brute::rearrangeArray(x), r2 = optimal::rearrangeArray(y), r3 = unequal::rearrangeUnequal(z);
        assert(r1 == r2 && r2 == r3);
    }
    puts("rearrange-array-elements-by-sign ok");
}
