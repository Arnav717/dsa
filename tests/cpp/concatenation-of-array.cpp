#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace pushback {
vector<int> getConcatenation(vector<int>& nums) {
    vector<int> ans;
    for (int round = 0; round < 2; round++)    // copy the whole array twice
        for (int x : nums) ans.push_back(x);
    return ans;
}
}
namespace optimal {
vector<int> getConcatenation(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(2 * n);
    for (int i = 0; i < n; i++) {
        ans[i] = nums[i];          // first copy
        ans[i + n] = nums[i];      // second copy, n places later
    }
    return ans;
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{1, 2, 1}, {1, 2, 1, 1, 2, 1}}, {{1, 3, 2, 1}, {1, 3, 2, 1, 1, 3, 2, 1}}, {{5}, {5, 5}}};
    for (auto& [a, e] : T) { auto x = a; assert(pushback::getConcatenation(x) == e); assert(optimal::getConcatenation(x) == e); }
    mt19937 rng(9);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 100;
        assert(pushback::getConcatenation(a) == optimal::getConcatenation(a));
    }
    puts("concatenation-of-array ok");
}
