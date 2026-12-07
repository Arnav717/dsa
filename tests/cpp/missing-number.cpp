#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    for (int v = 0; v <= n; v++) {           // every candidate 0..n
        bool found = false;                  // reset for each candidate
        for (int j = 0; j < n; j++)          // scan the WHOLE array
            if (nums[j] == v) { found = true; break; }
        if (!found) return v;
    }
    return -1;                               // never reached
}
}
namespace better {
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    vector<bool> seen(n + 1, false);         // slots 0..n
    for (int x : nums) seen[x] = true;
    for (int v = 0; v <= n; v++)             // include n itself
        if (!seen[v]) return v;
    return -1;
}
}
namespace sum {
int missingNumber(vector<int>& nums) {
    long long n = nums.size();
    long long expected = n * (n + 1) / 2;    // 0 + 1 + ... + n
    long long actual = 0;
    for (int x : nums) actual += x;
    return expected - actual;
}
}
namespace optimal {
int missingNumber(vector<int>& nums) {
    int n = nums.size(), x = 0;
    for (int i = 0; i < n; i++)
        x ^= i ^ nums[i];                    // pair each index with a value
    return x ^ n;                            // n has no index partner
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{3, 0, 1}, 2}, {{0, 1}, 2}, {{9, 6, 4, 2, 3, 5, 7, 0, 1}, 8}, {{1}, 0}, {{0}, 1}, {{4, 2, 0, 1}, 3}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::missingNumber(x) == e); assert(better::missingNumber(x) == e); assert(sum::missingNumber(x) == e); assert(optimal::missingNumber(x) == e); }
    mt19937 rng(11);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1; vector<int> a(n + 1); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng);
        int miss = a.back(); a.pop_back();
        assert(brute::missingNumber(a) == miss && better::missingNumber(a) == miss && sum::missingNumber(a) == miss && optimal::missingNumber(a) == miss);
    }
    puts("missing-number ok");
}
