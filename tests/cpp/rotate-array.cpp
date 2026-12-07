#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k %= n;
    for (int step = 0; step < k; step++) {   // rotate right by one, k times
        int last = nums[n - 1];
        for (int i = n - 1; i > 0; i--) nums[i] = nums[i - 1];
        nums[0] = last;
    }
}
}
namespace better {
void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k %= n;
    vector<int> temp(nums.end() - k, nums.end());   // last k elements
    for (int i = n - 1; i >= k; i--)                // shift the rest right by k
        nums[i] = nums[i - k];
    for (int i = 0; i < k; i++)                     // put the saved ones in front
        nums[i] = temp[i];
}
}
namespace optimal {
void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k %= n;                                      // k = n is a full circle
    reverse(nums.begin(), nums.end());           // whole array
    reverse(nums.begin(), nums.begin() + k);     // first k
    reverse(nums.begin() + k, nums.end());       // the rest
}
}
namespace leftrot {
void rotateLeft(vector<int>& nums, int d) {
    int n = nums.size();
    d %= n;
    reverse(nums.begin(), nums.begin() + d);     // first d
    reverse(nums.begin() + d, nums.end());       // the rest
    reverse(nums.begin(), nums.end());           // whole array
}
}
int main() {
    struct C { vector<int> a; int k; vector<int> e; };
    vector<C> T = {{{1, 2, 3, 4, 5, 6, 7}, 3, {5, 6, 7, 1, 2, 3, 4}}, {{-1, -100, 3, 99}, 2, {3, 99, -1, -100}}, {{1, 2}, 5, {2, 1}}, {{1}, 0, {1}}, {{1, 2, 3}, 3, {1, 2, 3}}};
    for (auto& c : T) {
        auto x = c.a; brute::rotate(x, c.k); assert(x == c.e);
        x = c.a; better::rotate(x, c.k); assert(x == c.e);
        x = c.a; optimal::rotate(x, c.k); assert(x == c.e);
    }
    vector<int> l = {1, 2, 3, 4, 5, 6, 7}; leftrot::rotateLeft(l, 9); assert((l == vector<int>{3, 4, 5, 6, 7, 1, 2}));
    mt19937 rng(6);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 9 + 1, k = rng() % 20; vector<int> a(n); for (auto& v : a) v = rng() % 10;
        auto x = a, y = a, z = a; brute::rotate(x, k); better::rotate(y, k); optimal::rotate(z, k);
        assert(x == y && y == z);
        leftrot::rotateLeft(z, k); assert(z == a);
    }
    puts("rotate-array ok");
}
