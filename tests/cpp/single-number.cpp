#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int singleNumber(vector<int>& nums) {
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++)          // how many times does nums[i] appear?
            if (nums[j] == nums[i]) cnt++;
        if (cnt == 1) return nums[i];
    }
    return -1;                               // never reached
}
}
namespace better {
int singleNumber(vector<int>& nums) {
    unordered_map<int, int> freq;            // works for negatives too
    for (int x : nums) freq[x]++;
    for (auto& [val, cnt] : freq)
        if (cnt == 1) return val;
    return -1;
}
}
namespace optimal {
int singleNumber(vector<int>& nums) {
    int x = 0;
    for (int v : nums) x ^= v;               // pairs cancel: a ^ a = 0
    return x;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{2, 2, 1}, 1}, {{4, 1, 2, 1, 2}, 4}, {{1}, 1}, {{-3, 7, 7}, -3}, {{0, 5, 5}, 0}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::singleNumber(x) == e); assert(better::singleNumber(x) == e); assert(optimal::singleNumber(x) == e); }
    mt19937 rng(13);
    for (int t = 0; t < 2000; t++) {
        int k = rng() % 5; set<int> s; while ((int)s.size() < k + 1) s.insert((int)(rng() % 61) - 30);
        vector<int> v(s.begin(), s.end()); int single = v[0]; vector<int> a = {single};
        for (int i = 1; i <= k; i++) { a.push_back(v[i]); a.push_back(v[i]); }
        shuffle(a.begin(), a.end(), rng);
        assert(brute::singleNumber(a) == single && better::singleNumber(a) == single && optimal::singleNumber(a) == single);
    }
    puts("single-number ok");
}
