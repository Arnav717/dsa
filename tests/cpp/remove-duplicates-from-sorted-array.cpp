#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int removeDuplicates(vector<int>& nums) {
    set<int> st(nums.begin(), nums.end());   // keeps one copy of each, sorted
    int k = 0;
    for (int x : st) nums[k++] = x;          // write them back to the front
    return k;
}
}
namespace optimal {
int removeDuplicates(vector<int>& nums) {
    int i = 0;                               // last unique value is at i
    for (int j = 1; j < nums.size(); j++) {
        if (nums[j] != nums[i]) {            // found a new value
            i++;
            nums[i] = nums[j];               // place it right after the last unique
        }
    }
    return i + 1;
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{1, 1, 2}, {1, 2}}, {{0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4}}, {{1, 1, 2, 2, 3, 4, 4}, {1, 2, 3, 4}}, {{5}, {5}}, {{2, 2, 2}, {2}}, {{-3, -1, 0, 7}, {-3, -1, 0, 7}}};
    for (auto& [a, e] : T) {
        auto x = a; int k = brute::removeDuplicates(x); assert(vector<int>(x.begin(), x.begin() + k) == e);
        x = a; k = optimal::removeDuplicates(x); assert(vector<int>(x.begin(), x.begin() + k) == e);
    }
    mt19937 rng(4);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 7) - 3; sort(a.begin(), a.end());
        auto x = a, y = a; int k1 = brute::removeDuplicates(x), k2 = optimal::removeDuplicates(y);
        assert(k1 == k2); assert(equal(x.begin(), x.begin() + k1, y.begin()));
    }
    puts("remove-duplicates-from-sorted-array ok");
}
