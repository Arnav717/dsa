#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
void moveZeroes(vector<int>& nums) {
    vector<int> temp;
    for (int x : nums)
        if (x != 0) temp.push_back(x);       // keep non-zeros in order
    for (int i = 0; i < nums.size(); i++)
        nums[i] = i < temp.size() ? temp[i] : 0;   // then fill the rest with 0
}
}
namespace optimal {
void moveZeroes(vector<int>& nums) {
    int j = 0;                               // next slot for a non-zero
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] != 0) {
            swap(nums[i], nums[j]);
            j++;
        }
    }
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{0, 1, 0, 3, 12}, {1, 3, 12, 0, 0}}, {{0}, {0}}, {{1, 2, 3}, {1, 2, 3}}, {{0, 0, 1}, {1, 0, 0}}, {{4, 0, -2, 0, 0, 5}, {4, -2, 5, 0, 0, 0}}};
    for (auto& [a, e] : T) { auto x = a; brute::moveZeroes(x); assert(x == e); x = a; optimal::moveZeroes(x); assert(x == e); }
    mt19937 rng(7);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 3 ? 0 : (int)(rng() % 9) - 4;
        auto x = a, y = a; brute::moveZeroes(x); optimal::moveZeroes(y); assert(x == y);
    }
    puts("move-zeroes ok");
}
