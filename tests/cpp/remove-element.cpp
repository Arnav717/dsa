#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int removeElement(vector<int>& nums, int val) {
    vector<int> keep;
    for (int x : nums)
        if (x != val) keep.push_back(x);
    for (int i = 0; i < keep.size(); i++) nums[i] = keep[i];
    return keep.size();
}
}
namespace optimal {
int removeElement(vector<int>& nums, int val) {
    int j = 0;                       // next slot for a kept value
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] != val) {
            nums[j] = nums[i];
            j++;
        }
    }
    return j;
}
}
namespace swapend {
int removeElement(vector<int>& nums, int val) {
    int i = 0, n = nums.size();      // [0, n) is the part still in play
    while (i < n) {
        if (nums[i] == val) {
            nums[i] = nums[n - 1];   // pull the last value in, check it next round
            n--;
        } else {
            i++;
        }
    }
    return n;
}
}
int main() {
    struct C { vector<int> a; int v; vector<int> e; };
    vector<C> T = {{{3, 2, 2, 3}, 3, {2, 2}}, {{0, 1, 2, 2, 3, 0, 4, 2}, 2, {0, 0, 1, 3, 4}}, {{}, 1, {}}, {{1, 1}, 1, {}}, {{4, 5}, 1, {4, 5}}};
    auto chk = [](vector<int> x, int k, vector<int> e) { vector<int> f(x.begin(), x.begin() + k); sort(f.begin(), f.end()); return f == e; };
    for (auto& c : T) {
        auto x = c.a; int k = brute::removeElement(x, c.v); assert(chk(x, k, c.e));
        x = c.a; k = optimal::removeElement(x, c.v); assert(chk(x, k, c.e));
        x = c.a; k = swapend::removeElement(x, c.v); assert(chk(x, k, c.e));
    }
    mt19937 rng(8);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10, v = rng() % 4; vector<int> a(n); for (auto& x : a) x = rng() % 4;
        auto x = a, y = a, z = a; int k1 = brute::removeElement(x, v), k2 = optimal::removeElement(y, v), k3 = swapend::removeElement(z, v);
        assert(k1 == k2 && k2 == k3);
        assert(equal(x.begin(), x.begin() + k1, y.begin()));   // order kept
        vector<int> s(x.begin(), x.begin() + k1); sort(s.begin(), s.end()); assert(chk(z, k3, s));
    }
    puts("remove-element ok");
}
