#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int findMaxConsecutiveOnes(vector<int>& nums) {
    int n = nums.size(), best = 0;
    for (int i = 0; i < n; i++) {            // a run starting at i
        int len = 0;
        while (i + len < n && nums[i + len] == 1) len++;
        best = max(best, len);
    }
    return best;
}
}
namespace optimal {
int findMaxConsecutiveOnes(vector<int>& nums) {
    int best = 0, count = 0;                 // count = length of the current run
    for (int x : nums) {
        if (x == 1) {
            count++;
            best = max(best, count);
        } else {
            count = 0;                       // a 0 breaks the run
        }
    }
    return best;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{1, 1, 0, 1, 1, 1}, 3}, {{1, 0, 1, 1, 0, 1}, 2}, {{0, 0}, 0}, {{1}, 1}, {{1, 1, 1, 1}, 4}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::findMaxConsecutiveOnes(x) == e); assert(optimal::findMaxConsecutiveOnes(x) == e); }
    mt19937 rng(12);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 3 ? 1 : 0;
        assert(brute::findMaxConsecutiveOnes(a) == optimal::findMaxConsecutiveOnes(a));
    }
    puts("max-consecutive-ones ok");
}
